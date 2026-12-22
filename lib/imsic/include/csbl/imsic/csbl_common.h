/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#ifndef CSBL_IMSIC_COMMON_H
#define CSBL_IMSIC_COMMON_H

/// = Incoming Message-Signaled Interrupt Controller (IMSIC) Device Library
/// Quintauris GmbH
/// :toc: left
///
/// Implements access to the IMSIC device.

#include "csbl/type/csbl_types.h"

/// == Type `csbl_imsic_hart_t`
///
/// RISC-V HART identifier.
typedef csbl_uword_t csbl_imsic_hart_t;

/// == Type `csbl_imsic_interrupt_source_t`
///
/// RISC-V interrupt source identifier.
typedef csbl_uword_t csbl_imsic_interrupt_source_t;

/// == Type `csbl_imsic_interrupt_priority_t`
///
/// RISC-V interrupt priority value (same as identifier).
typedef csbl_imsic_interrupt_source_t csbl_imsic_interrupt_priority_t;

/// == Enumeration `csbl_imsic_hart_mode_t`
///
/// Supported privilege modes for RISC-V HARTs.
typedef enum csbl_imsic_hart_mode_t
{
    /// `csbl_imsic_mode_machine` :: Machine mode.
    csbl_imsic_mode_machine,
    /// `csbl_imsic_mode_supervisor` :: Supervisor mode.
    csbl_imsic_mode_supervisor
} csbl_imsic_hart_mode_t;

/// == Constant `CSBL_DEVICE_IMSIC_INVALID_INTERRUPT_SOURCE`
///
/// Invalid interrupt source value.
#define CSBL_DEVICE_IMSIC_INVALID_INTERRUPT_SOURCE ((csbl_imsic_interrupt_source_t)0)

#endif
