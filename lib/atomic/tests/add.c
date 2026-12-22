/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "csbl/atomic/csbl_atomic.h"
#include "csbl/boot/csbl_extension.h"
#include "csbl/machine/csbl_configuration.h"
#include "csbl/machine/csbl_machine.h"
#include "csbl/test/csbl_test.h"

const csbl_uword_t iterations = 256;
volatile csbl_word_t completion_count = 0;
volatile csbl_word_t counter = 0;
volatile csbl_bool_t ready = csbl_false;
extern void hang(void);

int main(void)
{
    if (CSBL_REGISTER_READ(riscv_hart, privileged, &csbl_riscv_hart_instance_0, mhartid).w == 0) {
        csbl_test_initialize();
        ready = csbl_true;
    } else {
        while (!ready) {
        }
    }

    if ((CSBL_CONFIGURATION_HART_COUNT > 1) &&
        csbl_extension_present(csbl_riscv_hart_privileged_misa_extensions_values_Atomic)) {
#if !defined(__IAR_SYSTEMS_ICC__)
        if (CSBL_REGISTER_READ(riscv_hart, privileged, &csbl_riscv_hart_instance_0, mhartid).w ==
            0) {
            while (completion_count < (((csbl_word_t)CSBL_CONFIGURATION_HART_COUNT) - 1)) {
            }

            ASSERT_EQ(counter, iterations * (CSBL_CONFIGURATION_HART_COUNT - 1));
        } else {
            for (csbl_uword_t i = 0; i < iterations; ++i) {
                csbl_atomic_fetch_add(&counter, 1);
            }
            csbl_atomic_fetch_add(&completion_count, 1);
            csbl_hang();
        }
        PASS();
#else
        SKIP();
#endif
    } else {
        SKIP();
    }

    return 0;
}
