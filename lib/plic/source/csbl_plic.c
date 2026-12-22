/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "csbl/plic/csbl_plic.h"

#include "csbl/hardware/csbl_hardware.h"

typedef csbl_plic_interrupt_priority_t priority_t;

csbl_result_t csbl_plic_set_interrupt_priority(
    const struct csbl_plic_t *const instance,
    const csbl_plic_interrupt_source_t source,
    const csbl_plic_interrupt_priority_t new_priority
)
{
    if ((source >= CSBL_PLIC_MIN_INTERRUPT_SOURCE_ID) &&
        (source <= CSBL_PLIC_MAX_INTERRUPT_SOURCE_ID) &&
        (new_priority <= instance->maximum_priority_parameter)) {
        CSBL_INDEXED_REGISTER_WRITE(plic, registers, instance, priority, source, new_priority);

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_plic_get_interrupt_priority(
    const struct csbl_plic_t *const instance,
    const csbl_plic_interrupt_source_t source,
    csbl_plic_interrupt_priority_t *const target_priority
)
{
    if ((source >= CSBL_PLIC_MIN_INTERRUPT_SOURCE_ID) &&
        (source <= CSBL_PLIC_MAX_INTERRUPT_SOURCE_ID) && (target_priority != NULL)) {
        *target_priority = CSBL_INDEXED_REGISTER_READ(plic, registers, instance, priority, source);

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_plic_set_interrupt_pending(
    const struct csbl_plic_t *const instance, const csbl_plic_interrupt_source_t source
)
{
    if ((source >= CSBL_PLIC_MIN_INTERRUPT_SOURCE_ID) &&
        (source <= CSBL_PLIC_MAX_INTERRUPT_SOURCE_ID)) {
        const csbl_uword_t word = source / 32, bit = source % 32, mask = (1 << bit);

        CSBL_INDEXED_REGISTER_WRITE(
            plic,
            registers,
            instance,
            pending,
            word,
            (CSBL_INDEXED_REGISTER_READ(plic, registers, instance, pending, word) | mask)
        );

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_plic_get_interrupt_pending(
    const struct csbl_plic_t *const instance,
    const csbl_plic_interrupt_source_t source,
    csbl_bool_t *const target_pending
)
{
    if ((source >= CSBL_PLIC_MIN_INTERRUPT_SOURCE_ID) &&
        (source <= CSBL_PLIC_MAX_INTERRUPT_SOURCE_ID) && (target_pending != NULL)) {
        const csbl_uword_t word = source / 32, bit = source % 32, mask = (1 << bit);

        *target_pending =
            (CSBL_INDEXED_REGISTER_READ(plic, registers, instance, pending, word) & mask)
                ? csbl_true
                : csbl_false;

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_plic_set_interrupt_enable(
    const struct csbl_plic_t *const instance,
    const csbl_plic_interrupt_source_t source,
    const csbl_plic_interrupt_context_t context,
    const csbl_bool_t new_enable
)
{
    if ((source >= CSBL_PLIC_MIN_INTERRUPT_SOURCE_ID) &&
        (source <= CSBL_PLIC_MAX_INTERRUPT_SOURCE_ID) && (context <= CSBL_PLIC_MAX_CONTEXT_ID) &&
        (context <= instance->maximum_context_parameter)) {
        const csbl_uword_t word = source / 32, bit = source % 32;
        const csbl_uint32_t mask = ((csbl_uint32_t)1) << bit;
        const csbl_uint32_t value =
            CSBL_INDEXED_REGISTER_READ(plic, registers, instance, enable, word);

        if (new_enable) {
            CSBL_INDEXED_REGISTER_WRITE(plic, registers, instance, enable, word, value | mask);
        } else {
            CSBL_INDEXED_REGISTER_WRITE(plic, registers, instance, enable, word, value & ~mask);
        }

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_plic_get_interrupt_enable(
    const struct csbl_plic_t *const instance,
    const csbl_plic_interrupt_source_t source,
    const csbl_plic_interrupt_context_t context,
    csbl_bool_t *const target_enable
)
{
    if ((source >= CSBL_PLIC_MIN_INTERRUPT_SOURCE_ID) &&
        (source <= CSBL_PLIC_MAX_INTERRUPT_SOURCE_ID) && (context <= CSBL_PLIC_MAX_CONTEXT_ID) &&
        (context <= instance->maximum_context_parameter) && (target_enable != NULL)) {
        const csbl_uword_t word = source / 32, bit = source % 32;
        const csbl_uword_t target = context * 32 + word;
        const csbl_uint32_t mask = ((csbl_uint32_t)1) << bit;

        *target_enable =
            (CSBL_INDEXED_REGISTER_READ(plic, registers, instance, enable, target) & mask)
                ? csbl_true
                : csbl_false;

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_plic_set_context_threshold(
    const struct csbl_plic_t *const instance,
    const csbl_plic_interrupt_context_t context,
    const csbl_plic_interrupt_priority_t new_threshold
)
{
    if ((context <= CSBL_PLIC_MAX_CONTEXT_ID) && (context <= instance->maximum_context_parameter) &&
        (new_threshold <= instance->maximum_priority_parameter)) {
        CSBL_INDEXED_REGISTER_WRITE(plic, registers, instance, enable, context, new_threshold);

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_plic_get_context_threshold(
    const struct csbl_plic_t *const instance,
    const csbl_plic_interrupt_context_t context,
    csbl_plic_interrupt_priority_t *const target_threshold
)
{
    if ((context <= CSBL_PLIC_MAX_CONTEXT_ID) && (context <= instance->maximum_context_parameter) &&
        (target_threshold != NULL)) {
        *target_threshold =
            CSBL_INDEXED_REGISTER_READ(plic, registers, instance, threshold, context);

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_plic_claim_interrupt(
    const struct csbl_plic_t *const instance,
    const csbl_plic_interrupt_context_t context,
    csbl_plic_interrupt_source_t *const claimed_source
)
{
    if ((context <= CSBL_PLIC_MAX_CONTEXT_ID) && (context <= instance->maximum_context_parameter) &&
        (claimed_source != NULL)) {
        *claimed_source =
            CSBL_INDEXED_REGISTER_READ(plic, registers, instance, claim_complete, context);

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_plic_complete_interrupt(
    const struct csbl_plic_t *const instance,
    const csbl_plic_interrupt_context_t context,
    const csbl_plic_interrupt_source_t source
)
{
    if ((source >= CSBL_PLIC_MIN_INTERRUPT_SOURCE_ID) &&
        (source <= CSBL_PLIC_MAX_INTERRUPT_SOURCE_ID) && (context <= CSBL_PLIC_MAX_CONTEXT_ID) &&
        (context <= instance->maximum_context_parameter)) {
        CSBL_INDEXED_REGISTER_WRITE(plic, registers, instance, claim_complete, context, source);

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_uword_t csbl_plic_get_maximum_context(const struct csbl_plic_t *const instance)
{
    return instance->maximum_context_parameter;
}
