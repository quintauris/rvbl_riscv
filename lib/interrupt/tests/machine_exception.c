/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "csbl/abi/csbl_abi.h"
#include "csbl/interrupt/csbl_hart.h"
#include "csbl/machine/csbl_machine.h"
#include "csbl/test/csbl_test.h"
#include "csbl/type/csbl_types.h"

void machine_ecall_handler(volatile csbl_interrupt_hart_context *context)
{
    csbl_uint32_t *count = (csbl_uint32_t *)context->extra;

    context->program_counter += (XLEN / 8);
    ++(*count);
}

int main(void)
{
    csbl_uint32_t count = 0;

    csbl_hart_hang_if_not(0);
    csbl_test_initialize();
    ASSERT_EQ(csbl_alloc_initialize(&csbl_test_allocator), csbl_result_success);
    ASSERT_EQ(
        csbl_interrupt_hart_current_initialize_traps(&csbl_test_allocator, 0, NULL, &count),
        csbl_result_success
    );
    ASSERT_EQ(
        csbl_interrupt_hart_current_set_trap_handler(
            csbl_interrupt_hart_privilege_m,
            CSBL_EXCEPTION(
                csbl_riscv_hart_privileged_mcause_code_values_Exception_EnvironmentCallFromMMode
            ),
            machine_ecall_handler
        ),
        csbl_result_success
    );

    count = 0;
    ASSERT_EQ(csbl_interrupt_hart_current_enable_traps(), csbl_result_success);
    ASSERT_EQ(count, 0);
    csbl_system_call_0(0);
    ASSERT_EQ(count, 1);
    ASSERT_EQ(csbl_interrupt_hart_current_disable_traps(), csbl_result_success);

    PASS();

    return 0;
}
