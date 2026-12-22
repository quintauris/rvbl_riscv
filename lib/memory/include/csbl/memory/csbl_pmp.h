/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#ifndef CSBL_PMP_H
#define CSBL_PMP_H

#include "csbl/type/csbl_types.h"

/// == Enumeration `csbl_memory_pmp_region_access`
///
/// RISC-V PMP valid access control policies.
typedef enum csbl_memory_pmp_region_access
{
    /// * `csbl_memory_pmp_access_rwx` = `7`
    csbl_memory_pmp_access_rwx = 7,
    /// * `csbl_memory_pmp_access_rw` = `3`
    csbl_memory_pmp_access_rw = 3,
    /// * `csbl_memory_pmp_access_r` = `1`
    csbl_memory_pmp_access_r = 1,
    /// * `csbl_memory_pmp_access_rx` = `5`
    csbl_memory_pmp_access_rx = 5,
    /// * `csbl_memory_pmp_access_x` = `4`
    csbl_memory_pmp_access_x = 4,
    /// * `csbl_memory_pmp_access_none` = `0`
    csbl_memory_pmp_access_none = 0
} csbl_memory_pmp_region_access;

/// == Type `csbl_memory_pmp_region`
///
/// Memory region descriptor:
typedef struct csbl_memory_pmp_region
{
    /// `csbl_uword_t base`:: Memory region base address.
    csbl_uword_t base;
    /// `csbl_uword_t size`:: Memory region size, in bytes.
    csbl_uword_t size;
    /// `csbl_memory_pmp_region_access access`:: Memory region access policy.
    csbl_memory_pmp_region_access access;

    /// `csbl_bool_t locked`:: Whether memory control registers are locked.
    csbl_bool_t locked;
} csbl_memory_pmp_region;

/// == Type `csbl_memory_pmp_region_configuration_register`
///
/// RISC-V `pmpcfg` memory region configuration type.
typedef csbl_uint8_t csbl_memory_pmp_region_configuration_register;

/// == Type `csbl_memory_pmp_region_address_register`
///
/// RISC-V `pmpaddr` memory region address (and possibly size) type.
typedef csbl_uword_t csbl_memory_pmp_region_address_register;

/// == Function `csbl_memory_pmp_generate`
///
/// Generates RISC-V PMP register sets from a given memory region configuration
/// list.
///
/// === Parameters
/// `const csbl_memory_pmp_region*`:: Pointer to sequence of memory regions (
/// sorted from lower to higher addresses).
/// `csbl_uword_t`:: Number of memory regions.
/// `csbl_memory_pmp_region_configuration_register*`:: Pointer to array where
/// resulting `pmpcfgX` registers will be stored.
/// `csbl_memory_pmp_region_address_register*`:: Pointer to array where
/// resulting `pmpaddrX` registers will be stored.
/// `csbl_uword_t`:: Number of registers in each of the previous two parameters.
///
/// === Return value
/// `csbl_result_t`::
/// * `csbl_result_success` if operation is successful.
/// * `csbl_result_error_unsupported` if supervisor mode is unsupported.
csbl_result_t csbl_memory_pmp_generate(
    const csbl_memory_pmp_region *,
    csbl_uword_t,
    csbl_memory_pmp_region_configuration_register *,
    csbl_memory_pmp_region_address_register *,
    csbl_uword_t
);

#endif
