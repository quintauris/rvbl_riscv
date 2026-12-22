/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "csbl/memory/csbl_pmp.h"

#define PMP_REGION_COUNT 64

typedef enum csbl_memory_pmp_configuration_address
{
    csbl_memory_pmp_configuration_address_null = 0x00,
    csbl_memory_pmp_configuration_address_tor = 0x08,
    csbl_memory_pmp_configuration_address_na4 = 0x10,
    csbl_memory_pmp_configuration_address_napot = 0x18
} csbl_memory_pmp_configuration_address;

static csbl_bool_t
contiguous_regions(const csbl_memory_pmp_region *const a, const csbl_memory_pmp_region *const b)
{
    return ((a->base + a->size) == b->base) ? csbl_true : csbl_false;
}

static csbl_bool_t power_of_two(const csbl_uword_t x)
{
    return ((x & (x - 1)) == 0) ? csbl_true : csbl_false;
}

csbl_result_t csbl_memory_pmp_generate(
    const csbl_memory_pmp_region *const ranges,
    const csbl_uword_t region_count,
    csbl_memory_pmp_region_configuration_register *const configurations,
    csbl_memory_pmp_region_address_register *const addresses,
    const csbl_uword_t register_count
)
{
    if ((region_count < PMP_REGION_COUNT) && (register_count >= region_count) &&
        ((register_count % 4) == 0)) {
        const csbl_memory_pmp_region top = {
            .base = 0x0, .size = 0, .access = csbl_memory_pmp_access_none, .locked = csbl_true
        };
        const csbl_memory_pmp_region *current = ranges, *previous = &top;
        csbl_uword_t i = 0;

        for (i = 0; (((csbl_uword_t)(current - ranges)) < region_count) && (i < register_count);
             ++i, previous = current, ++current) {
            csbl_memory_pmp_region_configuration_register configuration = 0;
            csbl_memory_pmp_region_address_register address = 0;

            if (!contiguous_regions(previous, current)) {
                configurations[i] = 0;
                addresses[i] = current->base >> 2;
                ++i;
            }

            if (i < register_count) {
                configuration |= (csbl_uword_t)current->access;

                if (power_of_two(current->size)) {
                    csbl_uword_t mask = 0x0FFFFFFF, size = 0x80000000;

                    if (current->size == 4) {
                        configuration |= ((csbl_uword_t)csbl_memory_pmp_configuration_address_na4);
                        mask = 0;
                    } else {
                        configuration |=
                            ((csbl_uword_t)csbl_memory_pmp_configuration_address_napot);

                        while (size != current->size) {
                            size >>= 1;
                            mask >>= 1;
                        }
                    }

                    address = ((current->base) >> 2) | mask;
                } else {
                    configuration |= ((csbl_uword_t)csbl_memory_pmp_configuration_address_tor);
                    address = ((current->base + current->size) >> 2);
                }

                if (current->locked) {
                    configuration |= (1 << 7);
                }

                configurations[i] = configuration;
                addresses[i] = address;
            }
        }

        while (i < register_count) {
            configurations[i] = 0;
            addresses[i] = 0;
            ++i;
        }

        return (current == (ranges + region_count)) ? csbl_result_success
                                                    : csbl_result_error_bounds;
    } else {
        return csbl_result_error_bounds;
    }
}
