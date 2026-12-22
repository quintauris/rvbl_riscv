/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "csbl/memory/csbl_coherence.h"
#include "csbl/test/csbl_test.h"

int main(void)
{
    csbl_hart_hang_if_not(0);
    csbl_test_initialize();
    csbl_memory_coherence_instruction_fence();
    PASS();
    return 0;
}
