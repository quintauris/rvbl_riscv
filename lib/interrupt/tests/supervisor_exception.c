/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "csbl/abi/csbl_abi.h"
#include "csbl/boot/csbl_extension.h"
#include "csbl/interrupt/csbl_hart.h"
#include "csbl/machine/csbl_machine.h"
#include "csbl/test/csbl_test.h"
#include "csbl/type/csbl_types.h"

typedef enum csbl_riscv_hart_privileged_32_mstatus_mpp_t privilege;

#ifndef _RT_EUROPA_MG_H_
static csbl_uint32_t supervisor_count = 0;
static privilege expected_privilege = csbl_riscv_hart_privileged_32_mstatus_mpp_values_machine;
#endif

#ifndef _RT_EUROPA_MG_H_
static void machine_environment_call_handler(volatile csbl_interrupt_hart_context *context)
{
    const privilege parameter = (privilege)context->arguments[0];
    ASSERT_EQ(
        CSBL_REGISTER_FIELD_READ(
            riscv_hart, privileged_32, &csbl_riscv_hart_instance_0, mstatus, mpp
        ),
        expected_privilege
    );

    context->program_counter += (XLEN / 8);
    CSBL_REGISTER_FIELD_WRITE(
        riscv_hart, privileged_32, &csbl_riscv_hart_instance_0, mstatus, mpp, parameter
    )
}

static void supervisor_store_fault_handler(volatile csbl_interrupt_hart_context *context)
{
    context->program_counter += (XLEN / 8);
    ++supervisor_count;
}

static void unsupported_exception_handler(volatile csbl_interrupt_hart_context *context)
{
    (void)context;
    FAIL();
}
#endif

int main(void)
{
    csbl_hart_hang_if_not(0);
    csbl_test_initialize();
    ASSERT_EQ(csbl_alloc_initialize(&csbl_test_allocator), csbl_result_success);

    // RT-Europa Mg can't seem to be able to return from a supervisor trap, as in,
    // it can't execute an SRET instruction properly. Thus, this test is disabled.
    //
    // See https://quintauris.atlassian.net/browse/RTE-67.
#ifndef _RT_EUROPA_MG_H_
    if (csbl_extension_present(csbl_riscv_hart_privileged_misa_extensions_values_SupervisorMode)) {
        ASSERT_EQ(
            csbl_interrupt_hart_current_initialize_traps(
                &csbl_test_allocator, 0, unsupported_exception_handler, NULL
            ),
            csbl_result_success
        );
        ASSERT_EQ(
            csbl_interrupt_hart_current_set_trap_handler(
                csbl_interrupt_hart_privilege_m,
                CSBL_EXCEPTION(
                    csbl_riscv_hart_privileged_mcause_code_values_Exception_EnvironmentCallFromMMode
                ),
                machine_environment_call_handler
            ),
            csbl_result_success
        );
        ASSERT_EQ(
            csbl_interrupt_hart_current_set_trap_handler(
                csbl_interrupt_hart_privilege_m,
                CSBL_EXCEPTION(
                    csbl_riscv_hart_privileged_mcause_code_values_Exception_EnvironmentCallFromSMode
                ),
                machine_environment_call_handler
            ),
            csbl_result_success
        );
        ASSERT_EQ(
            csbl_interrupt_hart_current_set_trap_handler(
                csbl_interrupt_hart_privilege_m,
                CSBL_EXCEPTION(
                    csbl_riscv_hart_privileged_mcause_code_values_Exception_EnvironmentCallFromUMode
                ),
                machine_environment_call_handler
            ),
            csbl_result_success
        );
        ASSERT_EQ(
            csbl_interrupt_hart_current_set_trap_handler(
                csbl_interrupt_hart_privilege_s,
                CSBL_EXCEPTION(
                    csbl_riscv_hart_privileged_mcause_code_values_Exception_StoreAccessFault
                ),
                supervisor_store_fault_handler
            ),
            csbl_result_success
        );
        ASSERT_EQ(
            csbl_interrupt_hart_current_set_trap_handler(
                csbl_interrupt_hart_privilege_s,
                CSBL_EXCEPTION(
                    csbl_riscv_hart_privileged_mcause_code_values_Exception_StoreAddressMisaligned
                ),
                supervisor_store_fault_handler
            ),
            csbl_result_success
        );

        ASSERT_EQ(
            csbl_interrupt_hart_current_set_delegation(
                CSBL_EXCEPTION(
                    csbl_riscv_hart_privileged_mcause_code_values_Exception_StoreAccessFault
                ),
                csbl_true
            ),
            csbl_result_success
        );
        ASSERT_EQ(
            csbl_interrupt_hart_current_set_delegation(
                CSBL_EXCEPTION(
                    csbl_riscv_hart_privileged_mcause_code_values_Exception_StoreAddressMisaligned
                ),
                csbl_true
            ),
            csbl_result_success
        );

        ASSERT_EQ(csbl_interrupt_hart_current_enable_traps(), csbl_result_success);

        expected_privilege = csbl_riscv_hart_privileged_32_mstatus_mpp_values_machine;
        csbl_system_call_1(csbl_riscv_hart_privileged_32_mstatus_mpp_values_user, 0);

        ASSERT_EQ(supervisor_count, 0);
        csbl_test_cause_store_fault();
        ASSERT_EQ(supervisor_count, 1);

        expected_privilege = csbl_riscv_hart_privileged_32_mstatus_mpp_values_user;
        csbl_system_call_1(csbl_riscv_hart_privileged_32_mstatus_mpp_values_supervisor, 0);

        expected_privilege = csbl_riscv_hart_privileged_32_mstatus_mpp_values_supervisor;
        csbl_system_call_1(csbl_riscv_hart_privileged_32_mstatus_mpp_values_machine, 0);

        ASSERT_EQ(csbl_interrupt_hart_current_disable_traps(), csbl_result_success);
        PASS();
    } else
#endif
    {
        SKIP();
    }

    return 0;
}
