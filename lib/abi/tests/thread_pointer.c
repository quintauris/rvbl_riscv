/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "csbl/abi/csbl_abi.h"
#include "csbl/test/csbl_test.h"

int main(void)
{
    csbl_hart_hang_if_not(0);
    csbl_test_initialize();

    csbl_thread_pointer_register_write(NULL);
    ASSERT_EQ(csbl_thread_pointer_register_read(), NULL);

    csbl_thread_pointer_register_write((csbl_pointer_t)0xDEADFACE);
    ASSERT_EQ(csbl_thread_pointer_register_read(), (csbl_pointer_t)0xDEADFACE);

    csbl_thread_pointer_register_write((csbl_pointer_t)0xFFFFFFFF);
    ASSERT_EQ(csbl_thread_pointer_register_read(), (csbl_pointer_t)0xFFFFFFFF);

    PASS();

    return 0;
}
