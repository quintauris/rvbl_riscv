/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "csbl/test/csbl_test.h"

int main(void)
{
    csbl_hart_hang_if_not(0);
    csbl_test_initialize();

    // See lib/device/imsic/tests for a joint IMSIC+APLIC test
    SKIP();

    return 0;
}
