/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "csbl/imsic/csbl_hart.h"

#include "csbl/imsic/csbl_common.h"
#include "csbl/machine/csbl_machine.h"
#include "csbl/type/csbl_types.h"

#define MAXIMUM_IDENTITIES 2047

enum imsic_csr_id_t
{
    imsic_csr_id_base = 0x70,
    imsic_csr_id_eidelivery = imsic_csr_id_base + 0,
    imsic_csr_id_eithreshold = imsic_csr_id_base + 2,
    imsic_csr_id_eip_base = imsic_csr_id_base + 0x10,
    imsic_csr_id_eie_base = imsic_csr_id_base + 0x50

};

static csbl_result_t read_register(
    const csbl_imsic_hart_mode_t mode, const enum imsic_csr_id_t id, csbl_uint32_t *const value
)
{
    switch (mode) {
    case csbl_imsic_mode_machine:
        csbl_miselect_write(id);
        *value = csbl_mireg_read();
        break;
    case csbl_imsic_mode_supervisor:
        csbl_siselect_write(id);
        *value = csbl_sireg_read();
        break;
    default:
        return csbl_result_error_bounds;
    }

    return csbl_result_success;
}

static csbl_result_t write_register(
    const csbl_imsic_hart_mode_t mode, const enum imsic_csr_id_t id, const csbl_uint32_t value
)
{
    switch (mode) {
    case csbl_imsic_mode_machine:
        csbl_miselect_write(id);
        csbl_mireg_write(value);
        break;
    case csbl_imsic_mode_supervisor:
        csbl_siselect_write(id);
        csbl_sireg_write(value);
        break;
    default:
        return csbl_result_error_bounds;
    }

    return csbl_result_success;
}

static csbl_result_t set_register_bit(
    const csbl_imsic_hart_mode_t mode,
    const enum imsic_csr_id_t id,
    const csbl_uint32_t bit,
    const csbl_bool_t set
)
{
    csbl_uint32_t value;
    csbl_result_t result = read_register(mode, id, &value);

    if (result == csbl_result_success) {
        if (set) {
            value |= (1 << bit);
        } else {
            value &= ~(1 << bit);
        }

        result = write_register(mode, id, value);
    }

    return result;
}

static csbl_result_t get_register_bit(
    const csbl_imsic_hart_mode_t mode,
    const enum imsic_csr_id_t id,
    const csbl_uint32_t bit,
    csbl_bool_t *const set
)
{
    csbl_uint32_t value;
    csbl_result_t result = read_register(mode, id, &value);

    if (result == csbl_result_success) {
        *set = (value & (1 << bit)) ? csbl_true : csbl_false;
    }

    return result;
}

csbl_result_t csbl_imsic_hart_set_delivery(
    const csbl_imsic_hart_mode_t mode, const csbl_imsic_hart_delivery_t delivery
)
{
    return write_register(mode, imsic_csr_id_eidelivery, delivery);
}

csbl_result_t csbl_imsic_hart_get_delivery(
    const csbl_imsic_hart_mode_t mode, csbl_imsic_hart_delivery_t *const delivery
)
{
    return read_register(mode, imsic_csr_id_eidelivery, delivery);
}

csbl_result_t csbl_imsic_hart_set_threshold(
    const csbl_imsic_hart_mode_t mode, const csbl_imsic_interrupt_priority_t priority
)
{
    if (priority <= MAXIMUM_IDENTITIES) {
        return write_register(mode, imsic_csr_id_eithreshold, priority);
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_imsic_hart_get_threshold(
    const csbl_imsic_hart_mode_t mode, csbl_imsic_interrupt_priority_t *const priority
)
{
    return read_register(mode, imsic_csr_id_eithreshold, (csbl_uint32_t *)priority);
}

csbl_result_t csbl_imsic_hart_set_interrupt_pending(
    const csbl_imsic_hart_mode_t mode,
    const csbl_imsic_interrupt_source_t source,
    const csbl_bool_t pending
)
{
    if (source <= MAXIMUM_IDENTITIES) {
        const csbl_uword_t word = source / 32, bit = source % 32;

        return set_register_bit(mode, imsic_csr_id_eip_base + word, bit, pending);
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_imsic_hart_get_interrupt_pending(
    const csbl_imsic_hart_mode_t mode,
    const csbl_imsic_interrupt_source_t source,
    csbl_bool_t *pending
)
{
    if (source <= MAXIMUM_IDENTITIES) {
        const csbl_uword_t word = source / 32, bit = source % 32;

        return get_register_bit(mode, imsic_csr_id_eip_base + word, bit, pending);
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_imsic_hart_set_interrupt_enable(
    const csbl_imsic_hart_mode_t mode,
    const csbl_imsic_interrupt_source_t source,
    const csbl_bool_t enable
)
{
    if (source <= MAXIMUM_IDENTITIES) {
        const csbl_uword_t word = source / 32, bit = source % 32;

        return set_register_bit(mode, imsic_csr_id_eie_base + word, bit, enable);
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_imsic_hart_get_interrupt_enable(
    const csbl_imsic_hart_mode_t mode,
    const csbl_imsic_interrupt_source_t source,
    csbl_bool_t *enable
)
{
    if (source <= MAXIMUM_IDENTITIES) {
        const csbl_uword_t word = source / 32, bit = source % 32;

        return get_register_bit(mode, imsic_csr_id_eie_base + word, bit, enable);
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_imsic_hart_get_top_interrupt(
    const csbl_imsic_hart_mode_t mode, csbl_imsic_interrupt_source_t *const source
)
{
    switch (mode) {
    case csbl_imsic_mode_machine:
        *source = csbl_mtopei_identity_read();
        break;
    case csbl_imsic_mode_supervisor:
        *source = csbl_stopei_identity_read();
        break;
    default:
        return csbl_result_error_bounds;
    }

    return csbl_result_success;
}
