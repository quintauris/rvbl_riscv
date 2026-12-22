/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#ifndef CSBL_IMSIC_FILE_H
#define CSBL_IMSIC_FILE_H

#include "csbl/machine/csbl_imsic.h"
#include "csbl_common.h"

/// == Function `csbl_imsic_file_set_interrupt_pending`
///
/// Sets Pending bit for Interrupt in extraneous HART.
///
/// === Parameters
///
/// `const struct csbl_imsic_t*`:: IMSIC device to use when triggering interrupt.
/// `csbl_imsic_hart_t`:: Target HART identifier.
/// `csbl_imsic_hart_mode_t`:: Target HART mode.
/// `csbl_imsic_interrupt_source_t`:: Target HART interupt identifier.
///
/// === Return Value
///
/// `csbl_result_success`:: Triggering successful.
/// `csbl_result_error_bounds`:: Hart or mode out of bounds.
csbl_result_t csbl_imsic_file_set_interrupt_pending(
    const struct csbl_imsic_t *,
    csbl_imsic_hart_t,
    csbl_imsic_hart_mode_t,
    csbl_imsic_interrupt_source_t
);

#endif
