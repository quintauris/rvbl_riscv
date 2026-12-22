/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

/// = ABI Library
/// Quintauris GmbH
///
/// Provides common semantics around RISC-V x0-x31 register set.

#ifndef CSBL_ABI_H
#define CSBL_ABI_H

#include "csbl/type/csbl_types.h"

/// == Function `csbl_thread_pointer_register_read`
/// Returns the current value of the `tp` (`x4`) register.
///
/// === Return value
/// `csbl_pointer_t`:: Current value of the `tp` (`x4`) register.
csbl_pointer_t csbl_thread_pointer_register_read(void);

/// == Function `csbl_thread_pointer_register_write`
/// Sets the current value of the `tp` (`x4`) register.
///
/// === Parameters
/// `csbl_pointer_t` `value`:: New value of the `tp` (`x4`) register.
void csbl_thread_pointer_register_write(csbl_pointer_t value);

/// == Function `csbl_stack_pointer_register_read`
/// Returns the current value of the `sp` (`x2`) register.
///
/// === Return value
/// `csbl_pointer_t`:: Current value of the `sp` (`x2`) register.
csbl_pointer_t csbl_stack_pointer_register_read(void);

/// == Function `csbl_stack_pointer_register_write`
/// Sets the current value of the `sp` (`x2`) register.
///
/// === Parameters
/// `csbl_pointer_t` `value`:: New value of the `sp` (`x2`) register.
void csbl_stack_pointer_register_write(csbl_pointer_t value);

/// == Function `csbl_global_pointer_register_read`
/// Returns the current value of the `gp` (`x3`) register.
///
/// === Return value
/// `csbl_pointer_t`:: Current value of the `gp` (`x3`) register.
csbl_pointer_t csbl_global_pointer_register_read(void);

/// == Function `csbl_global_pointer_register_write`
/// Sets the current value of the `gp` (`x3`) register.
///
/// === Parameters
/// `csbl_pointer_t` `value`:: New value of the `gp` (`x3`) register.
void csbl_global_pointer_register_write(csbl_pointer_t value);

/// == Function `csbl_system_call_0`
/// Performs an indexed environment call (`ecall` instruction) with zero
/// parameters.
///
/// === Parameters
/// `csbl_uword_t` `index`:: Environment call index.
///
/// === Return value
/// `csbl_uword_t`:: Result of the environment call.
csbl_uword_t csbl_system_call_0(csbl_uword_t index);

/// == Function `csbl_system_call_1`
/// Performs an indexed environment call (`ecall` instruction) with one
/// parameters.
///
/// === Parameters
/// `csbl_uword_t` `index`:: Environment call index.
/// `csbl_uword_t`:: First environment call parameter.
///
/// === Return value
/// `csbl_uword_t`:: Result of the environment call.
csbl_uword_t csbl_system_call_1(csbl_uword_t index, csbl_uword_t);

/// == Function `csbl_system_call_2`
/// Performs an indexed environment call (`ecall` instruction) with two
/// parameters.
///
/// === Parameters
/// `csbl_uword_t` `index`:: Environment call index.
/// `csbl_uword_t`:: First environment call parameter.
/// `csbl_uword_t`:: Second environment call parameter.
///
/// === Return value
/// `csbl_uword_t`:: Result of the environment call.
csbl_uword_t csbl_system_call_2(csbl_uword_t index, csbl_uword_t, csbl_uword_t);

/// == Function `csbl_system_call_3`
/// Performs an indexed environment call (`ecall` instruction) with threee
/// parameters.
///
/// === Parameters
/// `csbl_uword_t` `index`:: Environment call index.
/// `csbl_uword_t`:: First environment call parameter.
/// `csbl_uword_t`:: Second environment call parameter.
/// `csbl_uword_t`:: Thirs environment call parameter.
///
/// === Return value
/// `csbl_uword_t`:: Result of the environment call.
csbl_uword_t csbl_system_call_3(csbl_uword_t index, csbl_uword_t, csbl_uword_t, csbl_uword_t);

#endif
