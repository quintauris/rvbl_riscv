/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "csbl/atomic/csbl_atomic.h"
#include "csbl/boot/csbl_extension.h"
#include "csbl/concurrency/csbl_spinlock.h"
#include "csbl/machine/csbl_configuration.h"
#include "csbl/test/csbl_test.h"

csbl_concurrency_spinlock lock = CSBL_CONCURRENCY_SPINLOCK_INITIALIZER;
csbl_concurrency_spinlock log_lock = CSBL_CONCURRENCY_SPINLOCK_INITIALIZER;
const csbl_uword_t iterations = 1024, workers = CSBL_CONFIGURATION_HART_COUNT - 1;
volatile csbl_word_t finished_count = 0, success_count = 0, error_count = 0;
volatile csbl_word_t counter = 0;
volatile csbl_bool_t ready = csbl_false;

int main(void)
{
    if (CSBL_REGISTER_READ(riscv_hart, privileged, &csbl_riscv_hart_instance_0, mhartid).w == 0) {
        csbl_test_initialize();
        ready = csbl_true;
    } else {
        while (!ready) {
        }
    }

    if ((workers >= 1) &&
        csbl_extension_present(csbl_riscv_hart_privileged_misa_extensions_values_Atomic)) {
#if !defined(__IAR_SYSTEMS_ICC__)
        if (CSBL_REGISTER_READ(riscv_hart, privileged, &csbl_riscv_hart_instance_0, mhartid).w ==
            0) {
            csbl_word_t timeout = CSBL_CONFIGURATION_MTIME_FREQUENCY;

            while ((finished_count < ((csbl_word_t)workers)) && (timeout != 0)) {
                --timeout;
            }

            csbl_concurrency_spinlock_acquire(&lock);
            ASSERT_EQ(success_count, workers);
            ASSERT_EQ(error_count, 0);
            ASSERT_EQ(counter, iterations * workers);
            csbl_concurrency_spinlock_release(&lock);
        } else {
            csbl_concurrency_spinlock_acquire(&lock);

            for (csbl_uword_t i = 0; i < iterations; ++i) {
                ++counter;
            }

            csbl_atomic_fetch_add(&success_count, 1);
            csbl_atomic_fetch_add(&finished_count, 1);

            csbl_concurrency_spinlock_release(&lock);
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
