/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "csbl/hardware/csbl_hardware.h"
#include "csbl/interrupt/csbl_hart.h"
#include "csbl/machine/csbl_machine.h"
#include "csbl/plic/csbl_plic.h"
#include "csbl/test/csbl_test.h"

static volatile csbl_uint32_t count = 0;
static csbl_plic_interrupt_source_t source = 1;

void machine_software_interrupt_handler(volatile csbl_interrupt_hart_context *context)
{
    (void)context;
    csbl_plic_interrupt_source_t claimed = 0;
    ++count;
    csbl_plic_claim_interrupt(&csbl_plic_instance_default, 0, &claimed);
    ASSERT_EQ(claimed, source);
    csbl_plic_complete_interrupt(&csbl_plic_instance_default, 0, claimed);
}

int main(void)
{
    csbl_plic_interrupt_priority_t priority = 0;
    csbl_bool_t enabled;

    csbl_hart_hang_if_not(0);
    csbl_test_initialize();
    ASSERT_EQ(csbl_alloc_initialize(&csbl_test_allocator), csbl_result_success);

    source = CSBL_PLIC_MIN_INTERRUPT_SOURCE_ID;

    ASSERT_EQ(CSBL_REGISTER_READ(plic, registers, &csbl_plic_instance_default, reserved), 0);

    ASSERT_EQ(
        csbl_interrupt_hart_current_initialize_traps(&csbl_test_allocator, 0, NULL, NULL),
        csbl_result_success
    );
    ASSERT_EQ(
        csbl_interrupt_hart_current_set_trap_handler(
            csbl_interrupt_hart_privilege_m,
            CSBL_INTERRUPT(csbl_riscv_hart_privileged_mcause_code_values_Interrupt_MachineExternal),
            machine_software_interrupt_handler
        ),
        csbl_result_success
    );

    CSBL_REGISTER_FIELD_SET(riscv_hart, privileged, &csbl_riscv_hart_instance_0, mie, meie);
    ASSERT_EQ(csbl_interrupt_hart_current_enable_traps(), csbl_result_success);
    ASSERT_EQ(count, 0);

    ASSERT_EQ(
        csbl_plic_get_interrupt_priority(&csbl_plic_instance_default, source, &priority),
        csbl_result_success
    );
    ASSERT_EQ(
        csbl_plic_set_interrupt_priority(&csbl_plic_instance_default, source, 1),
        csbl_result_success
    );
    ASSERT_EQ(
        csbl_plic_get_interrupt_priority(&csbl_plic_instance_default, source, &priority),
        csbl_result_success
    );
    ASSERT_EQ(priority, 1);
    priority = 0;

    ASSERT_EQ(
        csbl_plic_get_interrupt_enable(&csbl_plic_instance_default, source, 0, &enabled),
        csbl_result_success
    );
    ASSERT_EQ(
        csbl_plic_set_interrupt_enable(&csbl_plic_instance_default, source, 0, csbl_true),
        csbl_result_success
    );
    ASSERT_EQ(
        csbl_plic_get_interrupt_enable(&csbl_plic_instance_default, source, 0, &enabled),
        csbl_result_success
    );
    ASSERT_EQ(enabled, csbl_true);
    enabled = csbl_false;

    ASSERT_EQ(count, 0);
    ASSERT_EQ(
        csbl_plic_get_interrupt_pending(&csbl_plic_instance_default, source, &enabled),
        csbl_result_success
    );
    ASSERT_EQ(enabled, csbl_false);

    if (csbl_plic_instance_default.interrupt_pending_writable_parameter) {
        ASSERT_EQ(
            csbl_plic_set_interrupt_pending(&csbl_plic_instance_default, source),
            csbl_result_success
        );

        while (count == 0) {
            __asm__ volatile("wfi\n\t");
        }

        ASSERT_EQ(
            csbl_plic_get_interrupt_pending(&csbl_plic_instance_default, source, &enabled),
            csbl_result_success
        );
        ASSERT_EQ(
            enabled, csbl_false
        ); // handler above has claimed/completed it, so interrupt shall no longer be pending
        ASSERT_EQ(count, 1);
    }

    ASSERT_EQ(csbl_interrupt_hart_current_disable_traps(), csbl_result_success);
    CSBL_REGISTER_FIELD_CLEAR(riscv_hart, privileged, &csbl_riscv_hart_instance_0, mie, meie);

    PASS();

    return 0;
}
