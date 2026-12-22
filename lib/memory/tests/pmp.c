/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "csbl/memory/csbl_pmp.h"
#include "csbl/test/csbl_test.h"

static const csbl_memory_pmp_region regions[] = {
    /* (0) Empty region between 0x00000000 and 0x80000000 */
    /* (1) 4-byte region starting at 0x80000000 */
    {.base = 0x80000000, .size = 4, .access = csbl_memory_pmp_access_rx, .locked = csbl_false},
    /* (2) 32-byte region starting at 0x80000004 */
    {.base = 0x80000004, .size = 32, .access = csbl_memory_pmp_access_rwx, .locked = csbl_true},
    /* (3) 60-byte region starting at 0x80000024 */
    {.base = 0x80000024, .size = 60, .access = csbl_memory_pmp_access_x, .locked = csbl_true},
    /* (4) Empty region between 0x80000060 and 0x90000000 */
    /* (5) 128MB region starting at 0x90000000 */
    {.base = 0x90000000,
     .size = 134217728 /* 128M */,
     .access = csbl_memory_pmp_access_rw,
     .locked = csbl_false}
};

typedef enum csbl_memory_pmp_configuration_address
{
    csbl_memory_pmp_configuration_address_null = 0x00,
    csbl_memory_pmp_configuration_address_tor = 0x08,
    csbl_memory_pmp_configuration_address_na4 = 0x10,
    csbl_memory_pmp_configuration_address_napot = 0x18
} csbl_memory_pmp_configuration_address;

typedef enum csbl_memory_pmp_configuration_locking
{
    csbl_memory_pmp_configuration_locking_unlocked = 0x00,
    csbl_memory_pmp_configuration_locking_locked = 0x80
} csbl_memory_pmp_configuration_locking;

int main(void)
{
    csbl_memory_pmp_region_configuration_register configurations[8];
    csbl_memory_pmp_region_address_register addresses[8];

    csbl_hart_hang_if_not(0);
    csbl_test_initialize();

    ASSERT_EQ(
        csbl_result_success, csbl_memory_pmp_generate(regions, 4, configurations, addresses, 8)
    );

    /* (0) Empty region between 0x00000000 and 0x80000000 */
    ASSERT_EQ(
        configurations[0],
        csbl_memory_pmp_access_none | csbl_memory_pmp_configuration_address_null |
            csbl_memory_pmp_configuration_locking_unlocked
    );
    ASSERT_EQ(addresses[0], (regions[0].base >> 2));

    /* (1) 4-byte region starting at 0x80000000 */
    ASSERT_EQ(
        configurations[1],
        csbl_memory_pmp_access_rx | csbl_memory_pmp_configuration_address_na4 |
            csbl_memory_pmp_configuration_locking_unlocked
    );
    ASSERT_EQ(addresses[1], (regions[0].base >> 2));

    /* (2) 32-byte region starting at 0x80000004 */
    ASSERT_EQ(
        configurations[2],
        csbl_memory_pmp_access_rwx | csbl_memory_pmp_configuration_address_napot |
            csbl_memory_pmp_configuration_locking_locked
    );
    ASSERT_EQ(addresses[2], (regions[1].base >> 2) | 0x3 /* 32-byte NAPOT range */);

    /* (3) 60-byte region starting at 0x80000024 */
    ASSERT_EQ(
        configurations[3],
        csbl_memory_pmp_access_x | csbl_memory_pmp_configuration_address_tor |
            csbl_memory_pmp_configuration_locking_locked
    );
    ASSERT_EQ(addresses[3], ((regions[2].base + regions[2].size) >> 2));

    /* (4) Empty region between 0x80000060 and 0x90000000 */
    ASSERT_EQ(
        configurations[4],
        csbl_memory_pmp_access_none | csbl_memory_pmp_configuration_address_null |
            csbl_memory_pmp_configuration_locking_unlocked
    );
    ASSERT_EQ(addresses[4], (regions[3].base >> 2));

    /* (5) 128MB region starting at 0x90000000 */
    ASSERT_EQ(
        configurations[5],
        csbl_memory_pmp_access_rw | csbl_memory_pmp_configuration_address_napot |
            csbl_memory_pmp_configuration_locking_unlocked
    );
    ASSERT_EQ(addresses[5], (regions[3].base >> 2) | 0xFFFFFF);

    PASS();

    return 0;
}
