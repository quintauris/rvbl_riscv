/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "csbl/clic/csbl_clic.h"
#include "csbl/hardware/csbl_hardware.h"
#include "csbl/machine/csbl_configuration.h"
#include "csbl/type/csbl_types.h"

csbl_result_t csbl_clic_set_interrupt_priority(
    const struct csbl_clic_t *instance,
    const csbl_clic_interrupt_input_t input,
    const csbl_clic_interrupt_level_t level,
    const csbl_clic_interrupt_priority_t priority
)
{
    if ((input >= CSBL_CLIC_MIN_INTERRUPT_INPUT_ID) &&
        (input <= (instance->interrupt_inputs_parameter - 1)) &&
        (level >= CSBL_CLIC_MIN_INTERRUPT_LEVEL) && (level <= CSBL_CLIC_MAX_INTERRUPT_LEVEL) &&
        (priority >= CSBL_CLIC_MIN_INTERRUPT_PRIORITY) &&
        (priority <= CSBL_CLIC_MAX_INTERRUPT_PRIORITY)) {
        const csbl_uint32_t clicintbits =
            CSBL_REGISTER_FIELD_READ(clic, registers, instance, info, clicintctlbits);
        const csbl_uint32_t level_bits =
            CSBL_REGISTER_FIELD_READ(clic, registers, instance, cfg, nlbits);
        ;
        const csbl_uint32_t mask = (level << (8 - level_bits)) | (priority << clicintbits);

        // CSBL_REGISTER_FIELD_WRITE(clic, registers, instance, intctl, input, mask);
        CSBL_INDEXED_REGISTER_FIELD_WRITE(clic, registers, instance, _int, input, ctl, mask);

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_clic_get_interrupt_priority(
    const struct csbl_clic_t *instance,
    const csbl_clic_interrupt_input_t input,
    csbl_clic_interrupt_level_t *level,
    csbl_clic_interrupt_priority_t *priority
)
{
    if ((input >= CSBL_CLIC_MIN_INTERRUPT_INPUT_ID) &&
        (input <= (instance->interrupt_inputs_parameter - 1))) {
        const csbl_uint32_t clicintbits =
            CSBL_REGISTER_FIELD_READ(clic, registers, instance, info, clicintctlbits);
        const csbl_uint32_t level_bits =
            CSBL_REGISTER_FIELD_READ(clic, registers, instance, cfg, nlbits);
        ;
        const csbl_uint32_t priority_bits = clicintbits - level_bits;
        csbl_uint32_t value =
            CSBL_INDEXED_REGISTER_FIELD_READ(clic, registers, instance, _int, input, ctl);

        if (level_bits > 0) {
            value >>= 8 - clicintbits;

            if (priority_bits > 0) {
                *level = value >> priority_bits;
                *priority = value & ((1 << priority_bits) - 1);
            } else {
                *level = value;
            }
        }

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_clic_set_interrupt_pending(
    const struct csbl_clic_t *instance,
    const csbl_clic_interrupt_input_t input,
    const csbl_bool_t pending
)
{
    if ((input >= CSBL_CLIC_MIN_INTERRUPT_INPUT_ID) &&
        (input <= (instance->interrupt_inputs_parameter - 1))) {
        CSBL_INDEXED_REGISTER_FIELD_WRITE(clic, registers, instance, _int, input, ip, pending);

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_clic_get_interrupt_pending(
    const struct csbl_clic_t *instance,
    const csbl_clic_interrupt_input_t input,
    csbl_bool_t *pending
)
{
    if ((input >= CSBL_CLIC_MIN_INTERRUPT_INPUT_ID) &&
        (input <= (instance->interrupt_inputs_parameter - 1))) {
        *pending = CSBL_INDEXED_REGISTER_FIELD_READ(clic, registers, instance, _int, input, ip)
                       ? csbl_true
                       : csbl_false;

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_clic_set_interrupt_enable(
    const struct csbl_clic_t *instance, const csbl_clic_interrupt_input_t input, csbl_bool_t enable
)
{
    if ((input >= CSBL_CLIC_MIN_INTERRUPT_INPUT_ID) &&
        (input <= (instance->interrupt_inputs_parameter - 1))) {
        CSBL_INDEXED_REGISTER_FIELD_WRITE(clic, registers, instance, _int, input, ie, enable);

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_clic_get_interrupt_enable(
    const struct csbl_clic_t *instance,
    const csbl_clic_interrupt_input_t input,
    csbl_bool_t *enabled
)
{
    if ((input >= CSBL_CLIC_MIN_INTERRUPT_INPUT_ID) &&
        (input <= (instance->interrupt_inputs_parameter - 1))) {
        *enabled = CSBL_INDEXED_REGISTER_FIELD_READ(clic, registers, instance, _int, input, ie)
                       ? csbl_true
                       : csbl_false;

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_clic_set_interrupt_attributes(
    const struct csbl_clic_t *instance,
    const csbl_clic_interrupt_input_t input,
    const csbl_bool_t shv,
    const csbl_clic_trigger_t trigger,
    const csbl_clic_mode_t mode
)
{
    if ((input >= CSBL_CLIC_MIN_INTERRUPT_INPUT_ID) &&
        (input <= (instance->interrupt_inputs_parameter - 1))) {
        CSBL_INDEXED_REGISTER_FIELD_WRITE(clic, registers, instance, _int, input, attr_shv, shv);
        CSBL_INDEXED_REGISTER_FIELD_WRITE(
            clic,
            registers,
            instance,
            _int,
            input,
            attr_trig,
            (enum csbl_clic_registers__int_attr_trig_t)trigger
        );
        CSBL_INDEXED_REGISTER_FIELD_WRITE(
            clic,
            registers,
            instance,
            _int,
            input,
            attr_mode,
            (enum csbl_clic_registers__int_attr_mode_t)mode
        );

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}

extern void csbl_test_log(const char *format, ...);

csbl_result_t csbl_clic_get_interrupt_attributes(
    const struct csbl_clic_t *instance,
    const csbl_clic_interrupt_input_t input,
    csbl_bool_t *shv,
    csbl_clic_trigger_t *trigger,
    csbl_clic_mode_t *mode
)
{
    if ((input >= CSBL_CLIC_MIN_INTERRUPT_INPUT_ID) &&
        (input <= (instance->interrupt_inputs_parameter - 1))) {

        *shv = CSBL_INDEXED_REGISTER_FIELD_READ(clic, registers, instance, _int, input, attr_shv)
                   ? csbl_true
                   : csbl_false;
        *trigger = (csbl_clic_trigger_t)CSBL_INDEXED_REGISTER_FIELD_READ(
            clic, registers, instance, _int, input, attr_trig
        );
        *mode = (csbl_clic_mode_t)CSBL_INDEXED_REGISTER_FIELD_READ(
            clic, registers, instance, _int, input, attr_mode
        );

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}

#define RISCV_RESERVED_EXCEPTIONS 16
#define RISCV_RESERVED_INTERRUPTS 16

static csbl_clic_direct_interrupt_handler *machine_trap_vector_table = NULL;
static csbl_clic_trap_handler **interrupt_handler_tables = NULL;
static csbl_uword_t total_traps = RISCV_RESERVED_EXCEPTIONS + RISCV_RESERVED_INTERRUPTS;

extern void clic_machine_trap_wrapper(void);
static void nop(volatile csbl_clic_hart_context *c) { (void)c; }

csbl_result_t csbl_clic_allocate(csbl_alloc_allocator *allocator, csbl_uword_t platform_interrupts)
{
    csbl_uword_t i;

    total_traps = RISCV_RESERVED_EXCEPTIONS + RISCV_RESERVED_INTERRUPTS + platform_interrupts;
    machine_trap_vector_table =
        csbl_alloc_aligned(allocator, total_traps * sizeof(csbl_pointer_t), 64);

    if (machine_trap_vector_table == NULL) {
        return csbl_result_error_out_of_memory;
    }

    for (i = 0; i < total_traps; ++i) {
        machine_trap_vector_table[i] = clic_machine_trap_wrapper;
    }

    interrupt_handler_tables =
        csbl_alloc(allocator, sizeof(csbl_pointer_t) * CSBL_CONFIGURATION_HART_COUNT);

    if (interrupt_handler_tables == NULL) {
        return csbl_result_error_out_of_memory;
    }

    return csbl_result_success;
}

csbl_result_t csbl_clic_initialize(csbl_alloc_allocator *allocator, csbl_clic_trap_handler handler)
{
    const csbl_uint32_t hart_id =
        CSBL_REGISTER_READ(riscv_hart, privileged, &csbl_riscv_hart_instance_0, mhartid);
    csbl_uint32_t i;

    interrupt_handler_tables[hart_id] = csbl_alloc(allocator, total_traps * sizeof(csbl_pointer_t));

    if (interrupt_handler_tables[hart_id] == NULL) {
        return csbl_result_error_out_of_memory;
    }

    if (handler == NULL) {
        handler = nop;
    }

    for (i = 0; i < total_traps; ++i) {
        interrupt_handler_tables[hart_id][i] = handler;
    }

    CSBL_REGISTER_WRITE(
        clic,
        control_status_registers,
        &csbl_clic_instance_default,
        mtvt,
        (csbl_uword_t)machine_trap_vector_table
    );

    return csbl_result_success;
}

csbl_clic_trap_handler *csbl_clic_internal_select_trap_handler(
    const csbl_clic_mode_t privilege, csbl_uword_t interrupt_code, csbl_clic_hart_context *context
)
{
    const csbl_uint32_t hart_id =
        CSBL_REGISTER_READ(riscv_hart, privileged, &csbl_riscv_hart_instance_0, mhartid);

    (void)privilege;
    (void)context;
    return &interrupt_handler_tables[hart_id][interrupt_code & 0xFFFF];
}

csbl_result_t csbl_clic_set_interrupt_handler(
    const struct csbl_clic_t *instance,
    const csbl_clic_interrupt_input_t input,
    const csbl_clic_trap_handler handler
)
{
    const csbl_uint32_t hart_id =
        CSBL_REGISTER_READ(riscv_hart, privileged, &csbl_riscv_hart_instance_0, mhartid);

    if ((input >= CSBL_CLIC_MIN_INTERRUPT_INPUT_ID) &&
        (input <= (instance->interrupt_inputs_parameter - 1)) && (input <= total_traps)) {
        interrupt_handler_tables[hart_id][RISCV_RESERVED_EXCEPTIONS + input] = handler;

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_clic_set_interrupt_handler_direct(
    const struct csbl_clic_t *instance,
    const csbl_clic_interrupt_input_t input,
    const csbl_clic_direct_interrupt_handler handler
)
{
    if ((input >= CSBL_CLIC_MIN_INTERRUPT_INPUT_ID) &&
        (input <= (instance->interrupt_inputs_parameter - 1)) && (input <= total_traps)) {
        machine_trap_vector_table[RISCV_RESERVED_EXCEPTIONS + input] = handler;

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}
