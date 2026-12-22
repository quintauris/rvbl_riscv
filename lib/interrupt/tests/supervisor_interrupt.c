/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "csbl/abi/csbl_abi.h"
#include "csbl/boot/csbl_extension.h"
#include "csbl/interrupt/csbl_hart.h"
#include "csbl/test/csbl_test.h"

typedef enum csbl_riscv_hart_privileged_32_mstatus_mpp_t privilege;

static privilege expected_privilege = csbl_riscv_hart_privileged_32_mstatus_mpp_values_machine;

void interrupt_handler(volatile csbl_interrupt_hart_context *context)
{
    csbl_uint32_t *count = (csbl_uint32_t *)context->extra;

    csbl_test_supervisor_interrupt_control.cleanup_interrupt();
    ++(*count);
}

typedef enum call_index
{
    call_index_switch_mode = 0,
} call_index;

void environment_call_handler(volatile csbl_interrupt_hart_context *context)
{
    const call_index index = (call_index)context->arguments[0];
    ASSERT_EQ(
        CSBL_REGISTER_FIELD_READ(
            riscv_hart, privileged_32, &csbl_riscv_hart_instance_0, mstatus, mpp
        ),
        expected_privilege
    );

    switch (index) {
    case call_index_switch_mode:
        CSBL_REGISTER_FIELD_WRITE(
            riscv_hart,
            privileged_32,
            &csbl_riscv_hart_instance_0,
            mstatus,
            mpp,
            (privilege)context->arguments[1]
        )
        context->program_counter += (XLEN / 8);
        break;
    }
}

void default_handler(volatile csbl_interrupt_hart_context *context)
{
    csbl_test_log("context mcause 0x%X", context->cause);
    FAIL();
}

int main(void)
{
    volatile csbl_uint32_t count = 0;

    csbl_hart_hang_if_not(0);
    csbl_test_initialize();
    ASSERT_EQ(csbl_alloc_initialize(&csbl_test_allocator), csbl_result_success);

    if (csbl_extension_present(csbl_riscv_hart_privileged_misa_extensions_values_SupervisorMode) &&
        csbl_test_supervisor_interrupt_control.can_trigger_interrupt) {
        ASSERT_EQ(
            csbl_interrupt_hart_current_initialize_traps(
                &csbl_test_allocator, 0, default_handler, (csbl_pointer_t)&count
            ),
            csbl_result_success
        );

        ASSERT_EQ(
            csbl_interrupt_hart_current_set_trap_handler(
                csbl_interrupt_hart_privilege_m,
                CSBL_EXCEPTION(
                    csbl_riscv_hart_privileged_mcause_code_values_Exception_EnvironmentCallFromMMode
                ),
                environment_call_handler
            ),
            csbl_result_success
        );
        ASSERT_EQ(
            csbl_interrupt_hart_current_set_trap_handler(
                csbl_interrupt_hart_privilege_m,
                CSBL_EXCEPTION(
                    csbl_riscv_hart_privileged_mcause_code_values_Exception_EnvironmentCallFromSMode
                ),
                environment_call_handler
            ),
            csbl_result_success
        );
        ASSERT_EQ(
            csbl_interrupt_hart_current_set_trap_handler(
                csbl_interrupt_hart_privilege_m,
                CSBL_EXCEPTION(
                    csbl_riscv_hart_privileged_mcause_code_values_Exception_EnvironmentCallFromUMode
                ),
                environment_call_handler
            ),
            csbl_result_success
        );
        ASSERT_EQ(
            csbl_interrupt_hart_current_set_trap_handler(
                csbl_interrupt_hart_privilege_s,
                CSBL_INTERRUPT(csbl_test_supervisor_interrupt_control.interrupt_code),
                interrupt_handler
            ),
            csbl_result_success
        );

        ASSERT_EQ(
            csbl_interrupt_hart_current_set_delegation(
                CSBL_INTERRUPT(csbl_test_supervisor_interrupt_control.interrupt_code), csbl_true
            ),
            csbl_result_success
        );
        csbl_test_supervisor_interrupt_control.prepare_interrupt();
        expected_privilege = csbl_riscv_hart_privileged_32_mstatus_mpp_values_machine;

        ASSERT_EQ(csbl_interrupt_hart_current_enable_traps(), csbl_result_success);
        csbl_system_call_1(
            call_index_switch_mode, csbl_riscv_hart_privileged_32_mstatus_mpp_values_supervisor
        );
        expected_privilege = csbl_riscv_hart_privileged_32_mstatus_mpp_values_supervisor;

        ASSERT_EQ(count, 0);

        csbl_test_supervisor_interrupt_control.trigger_interrupt();

        while (count == 0) {
            __asm__ volatile("wfi\n\t");
        }

        ASSERT_EQ(count, 1);

        expected_privilege = csbl_riscv_hart_privileged_32_mstatus_mpp_values_supervisor;
        csbl_system_call_1(
            call_index_switch_mode, csbl_riscv_hart_privileged_32_mstatus_mpp_values_machine
        );
        ASSERT_EQ(csbl_interrupt_hart_current_disable_traps(), csbl_result_success);

        PASS();
    } else {
        SKIP();
    }

    return 0;
}
