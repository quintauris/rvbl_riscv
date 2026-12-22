/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "csbl/interrupt/csbl_hart.h"

#include "csbl/abi/csbl_abi.h"
#include "csbl/alloc/csbl_alloc.h"
#include "csbl/boot/csbl_extension.h"
#include "csbl/compiler/csbl_compiler.h"
#include "csbl/hardware/csbl_hardware.h"
#include "csbl/type/csbl_types.h"

typedef struct hart_jump_tables
{
    csbl_interrupt_trap_handler *machine_interrupt_jump_table;
    csbl_interrupt_trap_handler *machine_exception_jump_table;

    csbl_interrupt_trap_handler *supervisor_interrupt_jump_table;
    csbl_interrupt_trap_handler *supervisor_exception_jump_table;

    csbl_interrupt_trap_handler *machine_jump_tables[2];
    csbl_interrupt_trap_handler *supervisor_jump_tables[2];
} hart_jump_tables;

extern csbl_uint32_t machine_trap_table;
extern csbl_uint32_t supervisor_trap_table;

static csbl_bool_t supervisor_extension_enabled;
static csbl_pointer_t extra;

static void nop(volatile csbl_interrupt_hart_context *context) { (void)context; }

csbl_interrupt_trap_handler *csbl_interrupt_hart_internal_select_trap_handler(
    const csbl_interrupt_hart_privilege privilege,
    csbl_uword_t interrupt_code,
    csbl_interrupt_hart_context *context
)
{
    const csbl_uint32_t interrupt_mask = 0x80000000, code_mask = 0x0000003F;
    hart_jump_tables *hart = csbl_thread_pointer_register_read();
    csbl_interrupt_trap_handler **jump_tables;
    csbl_interrupt_trap_handler *jump_table;

    switch (privilege) {
    default:
    case csbl_interrupt_hart_privilege_u:
        return NULL;
    case csbl_interrupt_hart_privilege_s:
        if (supervisor_extension_enabled) {
            jump_tables = hart->supervisor_jump_tables;
        } else {
            return NULL;
        }
        break;
    case csbl_interrupt_hart_privilege_m:
        jump_tables = hart->machine_jump_tables;
        break;
    }

    if (interrupt_code & interrupt_mask) {
        jump_table = jump_tables[0];
    } else {
        jump_table = jump_tables[1];
    }

    if (context != NULL) {
        context->extra = extra;
    }

    interrupt_code = interrupt_code & code_mask;

    return &jump_table[interrupt_code];
}

csbl_result_t csbl_interrupt_hart_current_initialize_traps(
    csbl_alloc_allocator *allocator,
    const csbl_uword_t platform_interrupts,
    csbl_interrupt_trap_handler default_handler,
    const csbl_pointer_t extra_
)
{
    const csbl_uint32_t max_exceptions = 64, standard_interrupts = 16;
    hart_jump_tables *hart = csbl_alloc(allocator, sizeof(hart_jump_tables));
    csbl_uint32_t i;

    extra = extra_;
    supervisor_extension_enabled =
        csbl_extension_present(csbl_riscv_hart_privileged_misa_extensions_values_SupervisorMode);
    CSBL_REGISTER_FIELD_WRITE(
        riscv_hart,
        privileged,
        &csbl_riscv_hart_instance_0,
        mtvec,
        base,
        ((csbl_uword_t)&machine_trap_table) >> 2
    );

    if (supervisor_extension_enabled) {
        CSBL_REGISTER_FIELD_WRITE(
            riscv_hart, privileged, &csbl_riscv_hart_instance_0, mideleg, ideleg, 0
        );
        CSBL_REGISTER_FIELD_WRITE(
            riscv_hart, privileged_32, &csbl_riscv_hart_instance_0, medeleg, edeleg, 0
        );

#if defined(CSBL_CONFIGURATION_HAS_MODE_SUPERVISOR)
        CSBL_REGISTER_FIELD_WRITE(
            riscv_hart,
            privileged,
            &csbl_riscv_hart_instance_0,
            stvec,
            base,
            ((csbl_uword_t)&supervisor_trap_table) >> 2
        );
#endif
    }

    if (default_handler == NULL) {
        default_handler = nop;
    }

    hart->machine_interrupt_jump_table = csbl_alloc(
        allocator, (standard_interrupts + platform_interrupts) * sizeof(csbl_interrupt_trap_handler)
    );
    hart->machine_exception_jump_table =
        csbl_alloc(allocator, max_exceptions * sizeof(csbl_interrupt_trap_handler));

    hart->supervisor_interrupt_jump_table = csbl_alloc(
        allocator, (standard_interrupts + platform_interrupts) * sizeof(csbl_interrupt_trap_handler)
    );
    hart->supervisor_exception_jump_table =
        csbl_alloc(allocator, max_exceptions * sizeof(csbl_interrupt_trap_handler));

    hart->machine_jump_tables[0] = hart->machine_interrupt_jump_table;
    hart->machine_jump_tables[1] = hart->machine_exception_jump_table;

    hart->supervisor_jump_tables[0] = hart->supervisor_interrupt_jump_table;
    hart->supervisor_jump_tables[1] = hart->supervisor_exception_jump_table;

    for (i = 0; i < (standard_interrupts + platform_interrupts); ++i) {
        hart->machine_interrupt_jump_table[i] = default_handler;
        hart->supervisor_interrupt_jump_table[i] = default_handler;
    }

    for (i = 0; i < max_exceptions; ++i) {
        hart->machine_exception_jump_table[i] = default_handler;
        hart->supervisor_exception_jump_table[i] = default_handler;
    }

    csbl_thread_pointer_register_write(hart);

    return csbl_result_success;
}

csbl_result_t csbl_interrupt_hart_current_enable_traps(void)
{
    CSBL_REGISTER_FIELD_SET(riscv_hart, privileged_32, &csbl_riscv_hart_instance_0, mstatus, mie);

    if (supervisor_extension_enabled) {
        CSBL_REGISTER_FIELD_SET(
            riscv_hart, privileged_32, &csbl_riscv_hart_instance_0, mstatus, sie
        );
    }

    return csbl_result_success;
}

csbl_result_t csbl_interrupt_hart_current_disable_traps(void)
{
    CSBL_REGISTER_FIELD_CLEAR(riscv_hart, privileged_32, &csbl_riscv_hart_instance_0, mstatus, mie);

    if (supervisor_extension_enabled) {
        CSBL_REGISTER_FIELD_CLEAR(
            riscv_hart, privileged_32, &csbl_riscv_hart_instance_0, mstatus, sie
        );
    }

    return csbl_result_success;
}

csbl_result_t csbl_interrupt_hart_current_set_trap_handler(
    const csbl_interrupt_hart_privilege privilege,
    csbl_uword_t interrupt_code,
    const csbl_interrupt_trap_handler handler
)
{
    csbl_interrupt_trap_handler *target =
        csbl_interrupt_hart_internal_select_trap_handler(privilege, interrupt_code, NULL);

    if (target == NULL) {
        return csbl_result_error_unsupported;
    } else {
        *target = handler;
        return csbl_result_success;
    }
}

csbl_result_t
csbl_interrupt_hart_current_set_delegation(csbl_uword_t interrupt_code, const csbl_bool_t delegate)
{
    if (supervisor_extension_enabled) {
        const csbl_uint32_t mask = 0x80000000;

        if (interrupt_code & mask) {
            csbl_riscv_hart_privileged_mideleg_t delegation =
                CSBL_REGISTER_READ(riscv_hart, privileged, &csbl_riscv_hart_instance_0, mideleg);

            interrupt_code &= ~mask;

            if (delegate) {
                delegation.w |= (1 << interrupt_code);
            } else {
                delegation.w &= ~(1 << interrupt_code);
            }

            CSBL_REGISTER_WRITE(
                riscv_hart, privileged, &csbl_riscv_hart_instance_0, mideleg, delegation
            );
        } else {
            csbl_riscv_hart_privileged_32_medeleg_t delegation =
                CSBL_REGISTER_READ(riscv_hart, privileged_32, &csbl_riscv_hart_instance_0, medeleg);

            if (delegate) {
                delegation.w |= (1 << interrupt_code);
            } else {
                delegation.w &= ~(1 << interrupt_code);
            }

            CSBL_REGISTER_WRITE(
                riscv_hart, privileged_32, &csbl_riscv_hart_instance_0, medeleg, delegation
            );
        }

        return csbl_result_success;
    } else {
        return csbl_result_error_unsupported;
    }
}
