/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "csbl/machine/csbl_configuration.h"
#include "csbl/memory/csbl_cache.h"
#include "csbl/test/csbl_test.h"
#include "csbl/type/csbl_types.h"

int main(void)
{
    csbl_hart_hang_if_not(0);
    csbl_test_initialize();

    if (CSBL_CONFIGURATION_CACHE_INSTRUCTIONS_SUPPORTED) {
#if !defined(__IAR_SYSTEMS_ICC__)
        csbl_uword_t dummy = 0;

        csbl_memory_cache_clean(&dummy);
        csbl_memory_cache_flush(&dummy);
        csbl_memory_cache_invalidate(&dummy);
        csbl_memory_cache_zero(&dummy);
        csbl_memory_cache_prefetch_instruction((void *)main);
        csbl_memory_cache_prefetch_read(&dummy);
        csbl_memory_cache_prefetch_write(&dummy);
        PASS();
#else
        SKIP();
#endif
    } else {
        SKIP();
    }

    return 0;
}
