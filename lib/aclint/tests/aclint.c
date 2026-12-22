/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "csbl/aclint/csbl_aclint.h"
#include "csbl/interrupt/csbl_hart.h"
#include "csbl/machine/csbl_configuration.h"
#include "csbl/machine/csbl_machine.h"
#include "csbl/test/csbl_test.h"
#include "csbl/type/csbl_types.h"

static volatile csbl_uint32_t count = 0;

void machine_timer_handler(volatile csbl_interrupt_hart_context *context)
{
    (void)context;

    ++count;
    csbl_aclint_set_compare(
        &csbl_aclint_instance_aclint_default,
        0,
        CSBL_REGISTER_READ(aclint, mtimer_time, &csbl_aclint_instance_aclint_default, mtime).w +
            CSBL_CONFIGURATION_MTIME_FREQUENCY
    );
}

int main(void)
{
    csbl_hart_hang_if_not(0);
    csbl_test_initialize();
    ASSERT_EQ(csbl_alloc_initialize(&csbl_test_allocator), csbl_result_success);

    ASSERT_EQ(
        csbl_interrupt_hart_current_initialize_traps(&csbl_test_allocator, 0, NULL, NULL),
        csbl_result_success
    );
    ASSERT_EQ(
        csbl_interrupt_hart_current_set_trap_handler(
            csbl_interrupt_hart_privilege_m,
            CSBL_INTERRUPT(csbl_riscv_hart_privileged_mcause_code_values_Interrupt_MachineTimer),
            machine_timer_handler
        ),
        csbl_result_success
    );

    csbl_aclint_set_compare(&csbl_aclint_instance_aclint_default, 0, 0);
    csbl_aclint_set_compare(
        &csbl_aclint_instance_aclint_default,
        0,
        CSBL_REGISTER_READ(aclint, mtimer_time, &csbl_aclint_instance_aclint_default, mtime).w +
            CSBL_CONFIGURATION_MTIME_FREQUENCY
    );
    count = 0;
    CSBL_REGISTER_FIELD_SET(riscv_hart, privileged, &csbl_riscv_hart_instance_0, mie, mtie);
    ASSERT_EQ(csbl_interrupt_hart_current_enable_traps(), csbl_result_success);
    ASSERT_EQ(count, 0);

    while (count == 0) {
        __asm__ volatile("add zero, zero, zero\n\t");
    }

    ASSERT_EQ(count, 1);
    ASSERT_EQ(csbl_interrupt_hart_current_disable_traps(), csbl_result_success);
    CSBL_REGISTER_FIELD_CLEAR(riscv_hart, privileged, &csbl_riscv_hart_instance_0, mie, mtie);

    PASS();

    return 0;
}
