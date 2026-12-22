/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#ifndef CSBL_HART_H
#define CSBL_HART_H

#include "csbl/alloc/csbl_alloc.h"
#include "csbl/machine/csbl_machine.h"
#include "csbl/type/csbl_types.h"

/// = Common Software Base Layer Interrupt Library
/// Quintauris GmbH
/// :toc: left
///
/// Implements trap-related types and functions. Across this module, the generic
/// term _trap_ is used to refer to both RISC-V synchronous exceptions and
/// asynchrounous interrupts.

/// == Type `csbl_interrupt_hart_context`
///
/// In-memory representation of a RISC-V HART context, including:
///
/// * All RISC-V architecture general-purpose registers (`x1`-`x31`) labeled
///   according to their ABI meanings
/// * Program Counter register (`m`/`sepc`)
/// * Interrupt Cause register (`m`/`scause`)
/// * Interrupt Value register (`m`/`sval`)
typedef struct csbl_interrupt_hart_context
{
    csbl_uword_t return_address;
    csbl_uword_t stack_pointer;
    csbl_uword_t global_pointer;
    csbl_uword_t thread_pointer;
    csbl_uword_t temporaries_top[3];
    csbl_uword_t saved_top[2];
    csbl_uword_t arguments[8];
    csbl_uword_t saved_bottom[10];
    csbl_uword_t temporaries_bottom[4];
    csbl_uword_t program_counter;
    csbl_uword_t cause;
    csbl_uword_t value;
    csbl_pointer_t extra;
} csbl_interrupt_hart_context;

/// == Type `csbl_interrupt_trap_handler`
///
/// Function type representing a trap handler.
///
/// === Parameters
/// `volatile csbl_interrupt_hart_context *`:: HART context recorded at the
/// by the global trap handler.
///
/// IMPORTANT: the HART context is stored in the interrupt handling stack before
/// passing control to `csbl_interrupt_trap_handler`, and restored from there
/// right after `csbl_interrupt_trap_handler` returns. If the HART context
/// is to be saved or modified, it is the `csbl_interrupt_trap_handler`'s
/// responsibility to do so.
typedef void (*csbl_interrupt_trap_handler)(volatile csbl_interrupt_hart_context *);

/// == Enumeration `csbl_interrupt_hart_privilege`
///
/// RISC-V HART execution privilege levels.
typedef enum csbl_interrupt_hart_privilege
{
    /// * `csbl_interrupt_hart_privilege_u` = `0`
    csbl_interrupt_hart_privilege_u = csbl_riscv_hart_privileged_32_mstatus_mpp_values_user,
    /// * `csbl_interrupt_hart_privilege_s` = `1`
    csbl_interrupt_hart_privilege_s = csbl_riscv_hart_privileged_32_mstatus_mpp_values_supervisor,
    /// * `csbl_interrupt_hart_privilege_m` = `3`
    csbl_interrupt_hart_privilege_m = csbl_riscv_hart_privileged_32_mstatus_mpp_values_machine
} csbl_interrupt_hart_privilege;

/// == Function `csbl_interrupt_hart_current_initialize_traps`
///
/// Initializes trap-handling structures and registers.
///
/// === Parameters
/// `csbl_alloc_allocator*`:: Pointer to allocator for internal structures.
/// `csbl_uword_t`:: Number of platform (i.e. non-standard) interrupts to
///. support.
/// `csbl_interrupt_trap_handler`:: Pointer to default trap handler.
/// `csbl_pointer_t`:: Extra data to pass trap handlers via
/// `csbl_interrupt_hart_context::extra`.
///
/// === Return Value
/// `csbl_result_t`:: Always `csbl_result_success`.
csbl_result_t csbl_interrupt_hart_current_initialize_traps(
    csbl_alloc_allocator *, csbl_uword_t, csbl_interrupt_trap_handler, csbl_pointer_t
);

/// == Function `csbl_interrupt_hart_current_enable_traps`
///
/// Enables all Machine- and (if supported) Supervisor-level traps.
///
/// === Return Value
/// `csbl_result_t`:: Always `csbl_result_success`.
csbl_result_t csbl_interrupt_hart_current_enable_traps(void);

/// == Function `csbl_interrupt_hart_current_disable_traps`
///
/// Disables all Machine- and (if supported) Supervisor-level traps.
///
/// === Return Value
/// `csbl_result_t`:: Always `csbl_result_success`.
csbl_result_t csbl_interrupt_hart_current_disable_traps(void);

/// == Function `csbl_interrupt_hart_current_set_trap_handler`
///
/// Installs a trap handler for a given exception/interrupt.
///
/// === Parameters
/// `csbl_interrupt_hart_privilege`:: Execution privilege level at which the
/// trap shall be handled.
/// `csbl_uword_t`:: Trap identification (use anchor:csbl_exception[] or
/// anchor:interrupt[] macros).
/// `csbl_interrupt_trap_handler`:: Trap handler.
///
/// === Return Value
/// `csbl_result_t`::
/// * `csbl_result_success` if operation is successful.
/// * `csbl_result_error_unsupported` if target_privilege value is unsupported.
csbl_result_t csbl_interrupt_hart_current_set_trap_handler(
    csbl_interrupt_hart_privilege, csbl_uword_t, csbl_interrupt_trap_handler
);

/// == Function `csbl_interrupt_hart_current_set_delegation`
///
/// Configure Machine- to Supervisor-level delegation of a given trap.
///
/// === Parameters
/// `csbl_uword_t`:: Trap identification (use <<csbl_exception>> or
/// <<csbl_interrupt>> macros).
/// `csbl_bool_t`:: Whether to delegate to Supervisor level.
///
/// === Return Value
/// `csbl_result_t`::
/// * `csbl_result_success` if operation is successful.
/// * `csbl_result_error_unsupported` if supervisor mode is unsupported.
csbl_result_t csbl_interrupt_hart_current_set_delegation(csbl_uword_t, csbl_bool_t);

/// == Macro `CSBL_EXCEPTION`
///
/// [[csbl_exception]] Formats a `csbl_uword_t` to hold an exception code.
#define CSBL_EXCEPTION(x) ((csbl_uword_t)x)

/// == Macro `CSBL_INTERRUPT`
///
/// [[csbl_interrupt]] Formats a `csbl_uword_t` to hold an interrupt code.
#define CSBL_INTERRUPT(x) (((csbl_uword_t)1 << (XLEN - 1)) | (csbl_uword_t)(x))

#endif
