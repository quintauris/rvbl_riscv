/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "csbl/abi/csbl_abi.h"
#include "csbl/hardware/csbl_hardware.h"
#include "csbl/machine/csbl_machine.h"
#include "csbl/test/csbl_test.h"
#include "csbl/type/csbl_types.h"

__attribute__((naked)) void global_interrupt_handler(void)
{
    __asm__ volatile("csrw mscratch, a0\n\t"
                     "csrr a0, mepc\n\t"
                     "addi a0, a0, 4\n\t"
                     "csrw mepc, a0\n\t"
                     "csrr a0, mscratch\n\t"
                     "add a0, a0, a1\n\t"
                     "add a0, a0, a2\n\t"
                     "add a0, a0, a3\n\t"
                     "mret\n\t");
}

int main(void)
{
    csbl_hart_hang_if_not(0);
    csbl_test_initialize();
    CSBL_REGISTER_FIELD_WRITE(
        riscv_hart,
        privileged,
        &csbl_riscv_hart_instance_0,
        mtvec,
        mode,
        csbl_riscv_hart_privileged_mtvec_mode_values_Direct
    );
    CSBL_REGISTER_FIELD_WRITE(
        riscv_hart,
        privileged,
        &csbl_riscv_hart_instance_0,
        mtvec,
        base,
        ((csbl_uword_t)&global_interrupt_handler) >> 2
    );
    ASSERT_EQ(csbl_system_call_3(23, 1, 2, 3), 29);
    PASS();

    return 0;
}
