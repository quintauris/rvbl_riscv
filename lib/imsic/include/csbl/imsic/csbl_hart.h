/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#ifndef CSBL_IMSIC_HART_H
#define CSBL_IMSIC_HART_H

#include "csbl_common.h"

/// == Enumeration `csbl_imsic_hart_delivery_t`
///
/// Supported IMSIC delivery modes for RISC-V HARTs.
typedef enum csbl_imsic_hart_delivery_t
{
    /// `csbl_imsic_delivery_disabled` :: Interrupt delivery disabled.
    csbl_imsic_delivery_disabled = 0,
    /// `csbl_imsic_delivery_enabled` :: Interrupt delivery enabled.
    csbl_imsic_delivery_enabled = 1,
    /// `csbl_imsic_delivery_plic_or_aplic` :: Interrupt delivery through PLIC or APLIC.
    csbl_imsic_delivery_plic_or_aplic = 0x40000000,
} csbl_imsic_hart_delivery_t;

/// == Function `csbl_imsic_hart_set_delivery`
///
/// Sets HART interrupt delivery mode.
///
/// === Parameters
///
/// `csbl_imsic_hart_mode_t`:: Privilege mode of interrupt delivery mode.
/// `csbl_imsic_hart_delivery_t`:: New HART interrupt delivery mode.
///
/// === Return Value
///
/// `csbl_result_success`:: Modification successful.
/// `csbl_result_error_bounds`:: Mode or privilege out of bounds.
csbl_result_t csbl_imsic_hart_set_delivery(csbl_imsic_hart_mode_t, csbl_imsic_hart_delivery_t);

/// == Function `csbl_imsic_hart_get_delivery`
///
/// Gets HART interrupt delivery mode.
///
/// === Parameters
///
/// `csbl_imsic_hart_mode_t`:: Privilege mode of interrupt delivery mode.
/// `csbl_imsic_hart_delivery_t*`:: Current HART interrupt delivery mode.
///
/// === Return Value
///
/// `csbl_result_success`:: Access successful.
/// `csbl_result_error_bounds`:: Mode or privilege out of bounds.
csbl_result_t csbl_imsic_hart_get_delivery(csbl_imsic_hart_mode_t, csbl_imsic_hart_delivery_t *);

/// == Function `csbl_imsic_hart_set_threshold`
///
/// Sets HART interrupt delivery threshold.
///
/// === Parameters
///
/// `csbl_imsic_hart_mode_t`:: Privilege mode of interrupt threshold.
/// `csbl_imsic_interrupt_priority_t`:: New HART interrupt threshold.
///
/// === Return Value
///
/// `csbl_result_success`:: Modification successful.
/// `csbl_result_error_bounds`:: Mode out of bounds.
csbl_result_t
    csbl_imsic_hart_set_threshold(csbl_imsic_hart_mode_t, csbl_imsic_interrupt_priority_t);

/// == Function `csbl_imsic_hart_get_threshold`
///
/// Gets HART interrupt delivery threshold.
///
/// === Parameters
///
/// `csbl_imsic_hart_mode_t`:: Privilege mode of interrupt threshold.
/// `csbl_imsic_interrupt_priority_t*`:: Current HART interrupt threshold.
///
/// === Return Value
///
/// `csbl_result_success`:: Access successful.
/// `csbl_result_error_bounds`:: Mode out of bounds.
csbl_result_t
csbl_imsic_hart_get_threshold(csbl_imsic_hart_mode_t, csbl_imsic_interrupt_priority_t *);

/// == Function `csbl_imsic_hart_set_interrupt_pending`
///
/// Sets HART pending bit for interrupt.
///
/// === Parameters
///
/// `csbl_imsic_hart_mode_t`:: Privilege mode of interrupt.
/// `csbl_imsic_interrupt_source_t`:: Interrupt source.
/// `csbl_bool_t`:: Whether to set or clear Interrupt Pending bit.
///
/// === Return Value
///
/// `csbl_result_success`:: Modification successful.
/// `csbl_result_error_bounds`:: Mode or interrupt source out of bounds.
csbl_result_t csbl_imsic_hart_set_interrupt_pending(
    csbl_imsic_hart_mode_t, csbl_imsic_interrupt_source_t, csbl_bool_t
);

/// == Function `csbl_imsic_hart_get_interrupt_pending`
///
/// Gets HART pending bit for interrupt.
///
/// === Parameters
///
/// `csbl_imsic_hart_mode_t`:: Privilege mode of interrupt.
/// `csbl_imsic_interrupt_source_t`:: Interrupt source.
/// `csbl_bool_t*`:: Current Interrupt Pending status.
///
/// === Return Value
///
/// `csbl_result_success`:: Access successful.
/// `csbl_result_error_bounds`:: Mode or interrupt source out of bounds.
csbl_result_t csbl_imsic_hart_get_interrupt_pending(
    csbl_imsic_hart_mode_t, csbl_imsic_interrupt_source_t, csbl_bool_t *
);

/// == Function `csbl_imsic_hart_set_interrupt_enable`
///
/// Sets HART enable bit for interrupt.
///
/// === Parameters
///
/// `csbl_imsic_hart_mode_t`:: Privilege mode of interrupt.
/// `csbl_imsic_interrupt_source_t`:: Interrupt source.
/// `csbl_bool_t`:: Whether to set or clear Interrupt Enable bit.
///
/// === Return Value
///
/// `csbl_result_success`:: Modification successful.
/// `csbl_result_error_bounds`:: Mode or interrupt source out of bounds.
csbl_result_t csbl_imsic_hart_set_interrupt_enable(
    csbl_imsic_hart_mode_t, csbl_imsic_interrupt_source_t, csbl_bool_t
);

/// == Function `csbl_imsic_hart_get_interrupt_enable`
///
/// Sets HART enable bit for interrupt.
///
/// === Parameters
///
/// `csbl_imsic_hart_mode_t`:: Privilege mode of interrupt.
/// `csbl_imsic_interrupt_source_t`:: Interrupt source.
/// `csbl_bool_t*`:: Current Interrupt Enable status.
///
/// === Return Value
///
/// `csbl_result_success`:: Access successful.
/// `csbl_result_error_bounds`:: Mode or interrupt source out of bounds.
csbl_result_t csbl_imsic_hart_get_interrupt_enable(
    csbl_imsic_hart_mode_t, csbl_imsic_interrupt_source_t, csbl_bool_t *
);

/// == Function `csbl_imsic_hart_get_top_interrupt`
///
/// Obtains Top Pending Interrupt with highest Priority.
///
/// === Parameters
///
/// `csbl_imsic_hart_mode_t`:: Privilege mode of interrupt.
/// `csbl_imsic_interrupt_source_t`:: Interrupt source.
///
/// === Return Value
///
/// `csbl_result_success`:: Access successful.
/// `csbl_result_error_bounds`:: Mode out of bounds.
csbl_result_t
csbl_imsic_hart_get_top_interrupt(csbl_imsic_hart_mode_t, csbl_imsic_interrupt_source_t *);

#endif
