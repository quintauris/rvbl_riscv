/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#ifndef CSBL_ACLINT_H
#define CSBL_ACLINT_H

/// = Advanced Core-Local Interrruptor (ACLINT) Device Library
/// Quintauris GmbH
/// :toc: left
///
/// Implements access to the ACLINT device.

#include "csbl/machine/csbl_aclint.h"
#include "csbl/type/csbl_types.h"

/// == Type `csbl_aclint_hart_t`
///
/// HART identification type.
typedef csbl_uword_t csbl_aclint_hart_t;

/// == Type `csbl_aclint_time_t`
///
/// APLIC timer type.
typedef csbl_uint64_t csbl_aclint_time_t;

/// == Macro `CSBL_ACLINT_MAX_HART_ID`
///
/// Maximum supported
/// https://github.com/riscvarchive/riscv-aclint/blob/main/riscv-aclint.adoc#table_aclint_mtimer_time_register_list[HART
/// identification].
#define CSBL_ACLINT_MAX_HART_ID (4094)

/// == Function `csbl_aclint_set_compare`
///
/// Set HART time comparator value.
///
/// === Parameters
///
/// `struct csbl_aclint_t*`:: Device instance identification.
/// `csbl_aclint_hart_t`:: HART identification.
/// `csbl_aclint_time_t`:: New time comparator value.
///
/// === Return Value
///
/// `csbl_result_success`:: Modification successful.
/// `csbl_result_error_bounds`:: HART value out of bounds.
csbl_result_t
csbl_aclint_set_compare(const struct csbl_aclint_t *, csbl_aclint_hart_t, csbl_aclint_time_t);

/// == Function `csbl_aclint_get_compare`
///
/// Get HART time comparator value.
///
/// === Parameters
///
/// `struct csbl_aclint_t*`:: Device instance identification.
/// `csbl_aclint_hart_t`:: HART identification.
/// `csbl_aclint_time_t*`:: Time comparator value target.
///
/// === Return Value
///
/// `csbl_result_success`:: Access successful.
/// `csbl_result_error_bounds`:: HART value out of bounds.
csbl_result_t
csbl_aclint_get_compare(const struct csbl_aclint_t *, csbl_aclint_hart_t, csbl_aclint_time_t *);

/// == Function `csbl_aclint_machine_set_pending`
///
/// Set HART Machine Software Interrupt Pending (MSIP).
///
/// === Parameters
///
/// `struct csbl_aclint_t*`:: Device instance identification.
/// `csbl_aclint_hart_t`:: HART identification.
/// `csbl_bool_t`:: New pending value.
///
/// === Return Value
///
/// `csbl_result_success`:: Modification successful.
/// `csbl_result_error_bounds`:: HART value out of bounds.
csbl_result_t
csbl_aclint_machine_set_pending(const struct csbl_aclint_t *, csbl_aclint_hart_t, csbl_bool_t);

/// == Function `csbl_aclint_supervisor_set_pending`
///
/// Set HART Supervisor Software Interrupt Pending (SSIP).
///
/// === Parameters
///
/// `struct csbl_aclint_t*`:: Device instance identification.
/// `csbl_aclint_hart_t`:: HART identification.
/// `csbl_bool_t`:: New pending value.
///
/// === Return Value
///
/// `csbl_result_success`:: Modification successful.
/// `csbl_result_error_bounds`:: HART value out of bounds.
csbl_result_t
csbl_aclint_supervisor_set_pending(const struct csbl_aclint_t *, csbl_aclint_hart_t, csbl_bool_t);

#endif
