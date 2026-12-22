/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#ifndef CSBL_PLIC_H
#define CSBL_PLIC_H

/// = Core-Local Interrrupt Controller (CLIC) Device Library
/// Quintauris GmbH
/// :toc: left
///
/// Implements access to a CLIC device.

#include "csbl/alloc/csbl_alloc.h"
#include "csbl/interrupt/csbl_hart.h"

/// == Type `csbl_clic_interrupt_input_t`
///
/// Interrupt input
typedef csbl_uword_t csbl_clic_interrupt_input_t;

/// == Type `csbl_clic_interrupt_level_t`
///
/// Interrupt level
typedef csbl_uint32_t csbl_clic_interrupt_level_t;

/// == Type `csbl_clic_interrupt_priority_t`
///
/// Interrupt priority
typedef csbl_uint32_t csbl_clic_interrupt_priority_t;

/// == Enumeration `csbl_clic_mode`
typedef enum csbl_clic_mode
{
    /// * `csbl_clic_mode_user` = `0`
    csbl_clic_mode_user = csbl_clic_registers__int_attr_mode_values_user,
    /// * `csbl_clic_mode_supervisor` = `1`
    csbl_clic_mode_supervisor = csbl_clic_registers__int_attr_mode_values_supervisor,
    /// * `csbl_clic_mode_machine` = `3`
    csbl_clic_mode_machine = csbl_clic_registers__int_attr_mode_values_machine,
} csbl_clic_mode_t;

/// == Enumeration `csbl_clic_trigger`
typedef enum csbl_clic_trigger
{
    /// * `csbl_clic_trigger_positive_level` = `0`
    csbl_clic_trigger_positive_level = csbl_clic_registers__int_attr_trig_values_positive_level,
    /// * `csbl_clic_trigger_positive_edge` = `1`
    csbl_clic_trigger_positive_edge = csbl_clic_registers__int_attr_trig_values_positive_edge,
    /// * `csbl_clic_trigger_negative_level` = `2`
    csbl_clic_trigger_negative_level = csbl_clic_registers__int_attr_trig_values_negative_level,
    /// * `csbl_clic_trigger_negative_edge` = `3`
    csbl_clic_trigger_negative_edge = csbl_clic_registers__int_attr_trig_values_negative_edge,
} csbl_clic_trigger_t;

/// == Type `csbl_clic_hart_context`
///
/// Alias for `interrupt`'s `csbl_interrupt_hart_context`.
typedef csbl_interrupt_hart_context csbl_clic_hart_context;

/// == Type `csbl_clic_trap_handler`
///
/// Alias for `interrupt`'s `csbl_interrupt_trap_handler`.
typedef csbl_interrupt_trap_handler csbl_clic_trap_handler;

/// == Type `csbl_clic_direct_interrupt_handler`
///
/// Function type representing a direct interrupt handler.
///
/// IMPORTANT: Direct interrupt handlers are called directly when the interrupt
/// happens, with register saving and other context-saving chores to be assumed
/// by the handler.
typedef void (*csbl_clic_direct_interrupt_handler)(void);

/// == Macro `CSBL_CLIC_MIN_INTERRUPT_INPUT_ID`
///
/// Minimum interrupt input identification.
#define CSBL_CLIC_MIN_INTERRUPT_INPUT_ID (0)

/// == Macro `CSBL_CLIC_MAX_INTERRUPT_INPUT_ID`
///
/// Maximum interrupt input identification.
#define CSBL_CLIC_MAX_INTERRUPT_INPUT_ID (4096)

/// == Macro `CSBL_CLIC_MIN_INTERRUPT_LEVEL`
///
/// Minimum interrupt level.
#define CSBL_CLIC_MIN_INTERRUPT_LEVEL (0)

/// == Macro `CSBL_CLIC_MAX_INTERRUPT_LEVEL`
///
/// Maximum interrupt level.
#define CSBL_CLIC_MAX_INTERRUPT_LEVEL (255)

/// == Macro `CSBL_CLIC_MIN_INTERRUPT_PRIORITY`
///
/// Minimum interrupt priority.
#define CSBL_CLIC_MIN_INTERRUPT_PRIORITY (0)

/// == Macro `CSBL_CLIC_MAX_INTERRUPT_PRIORITY`
///
/// Maximum interrupt priority.
#define CSBL_CLIC_MAX_INTERRUPT_PRIORITY (255)

/// == Function `csbl_clic_set_interrupt_priority`
///
/// Sets priority of an interrupt input.
///
/// === Parameters
///
/// `const struct csbl_clic_t*`:: Device instance identification.
/// `csbl_clic_interrupt_input_t`:: Interrupt identification.
/// `csbl_clic_interrupt_level_t`:: New interrupt level.
/// `csbl_clic_interrupt_priority_t`:: New interrupt priority.
///
/// === Return Value
///
/// `csbl_result_success`:: Modification successful.
/// `csbl_result_error_bounds`:: Input, level or priority values out of bounds.
csbl_result_t csbl_clic_set_interrupt_priority(
    const struct csbl_clic_t *,
    csbl_clic_interrupt_input_t,
    csbl_clic_interrupt_level_t,
    csbl_clic_interrupt_priority_t
);

/// == Function `csbl_clic_get_interrupt_priority`
///
/// Gets priority of an interrupt input.
///
/// === Parameters
///
/// `const struct csbl_clic_t*`:: Device instance identification.
/// `csbl_clic_interrupt_input_t`:: Interrupt identification.
/// `csbl_clic_interrupt_level_t*`:: Interrupt level destination.
/// `csbl_clic_interrupt_priority_t*`:: Interrupt priority destination.
///
/// === Return Value
///
/// `csbl_result_success`:: Access successful.
/// `csbl_result_error_bounds`:: Input out of bounds, or level/priority pointers
/// NULL.
csbl_result_t csbl_clic_get_interrupt_priority(
    const struct csbl_clic_t *,
    csbl_clic_interrupt_input_t,
    csbl_clic_interrupt_level_t *,
    csbl_clic_interrupt_priority_t *
);

/// == Function `csbl_clic_set_interrupt_pending`
///
/// Sets whether an interrupt input is pending.
///
/// === Parameters
///
/// `const struct csbl_clic_t*`:: Device instance identification.
/// `csbl_clic_interrupt_input_t`:: Interrupt identification.
/// `csbl_bool_t`:: Pending status to set.
///
/// === Return Value
///
/// `csbl_result_success`:: Access successful.
/// `csbl_result_error_bounds`:: Input out of bounds.
csbl_result_t csbl_clic_set_interrupt_pending(
    const struct csbl_clic_t *, csbl_clic_interrupt_input_t, csbl_bool_t
);

/// == Function `csbl_clic_get_interrupt_pending`
///
/// Gets whether an interrupt input is pending.
///
/// === Parameters
///
/// `const struct csbl_clic_t*`:: Device instance identification.
/// `csbl_clic_interrupt_input_t`:: Interrupt identification.
/// `csbl_bool_t*`:: Pending status destination.
///
/// === Return Value
///
/// `csbl_result_success`:: Access successful.
/// `csbl_result_error_bounds`:: Input out of bounds or status pointer NULL.
csbl_result_t csbl_clic_get_interrupt_pending(
    const struct csbl_clic_t *, csbl_clic_interrupt_input_t, csbl_bool_t *
);

/// == Function `csbl_clic_set_interrupt_enable`
///
/// Enables or disables an interrupt input.
///
/// === Parameters
///
/// `const struct csbl_clic_t*`:: Device instance identification.
/// `csbl_clic_interrupt_input_t`:: Interrupt identification.
/// `csbl_bool_t`:: Whether interrupt is enabled.
///
/// === Return Value
///
/// `csbl_result_success`:: Modification successful.
/// `csbl_result_error_bounds`:: Input or context out of bounds.
csbl_result_t csbl_clic_set_interrupt_enable(
    const struct csbl_clic_t *, csbl_clic_interrupt_input_t, csbl_bool_t
);

/// == Function `csbl_clic_get_interrupt_enable`
///
/// Gets whether an interrupt input is enabled or disabled.
///
/// === Parameters
///
/// `const struct csbl_clic_t*`:: Device instance identification.
/// `csbl_clic_interrupt_input_t`:: Interrupt identification.
/// `csbl_bool_t*`:: Enable status destination.
///
/// === Return Value
///
/// `csbl_result_success`:: Access successful.
/// `csbl_result_error_bounds`:: Input or context out of bounds, or status
/// pointer NULL.
csbl_result_t csbl_clic_get_interrupt_enable(
    const struct csbl_clic_t *, csbl_clic_interrupt_input_t, csbl_bool_t *
);

/// == Function `csbl_clic_set_interrupt_attributes`
///
/// Sets interrupt SHV, trigger and privilege attributes.
///
/// === Parameters
///
/// `const struct csbl_clic_t*`:: Device instance identification.
/// `csbl_clic_interrupt_input_t`:: Interrupt identification.
/// `csbl_bool_t`:: Whether to enable Selective Hardware Vectorization (SHV).
/// `csbl_clic_trigger_t`:: Interrupt trigger mode.
/// `csbl_clic_mode_t`:: Interrupt privilege mode.
///
/// === Return Value
///
/// `csbl_result_success`:: Modification successful.
/// `csbl_result_error_bounds`:: Interrupt identification out of bounds.
csbl_result_t csbl_clic_set_interrupt_attributes(
    const struct csbl_clic_t *,
    csbl_clic_interrupt_input_t,
    csbl_bool_t,
    csbl_clic_trigger_t,
    csbl_clic_mode_t
);

/// == Function `csbl_clic_get_interrupt_attributes`
///
/// Gets interrupt SHV, trigger and privilege attributes.
///
/// === Parameters
///
/// `const struct csbl_clic_t*`:: Device instance identification.
/// `csbl_clic_interrupt_input_t`:: Interrupt identification.
/// `csbl_bool_t*`:: Selective Hardware Vectorization (SHV) enable destination.
/// `csbl_clic_trigger_t*`:: Interrupt trigger mode destination.
/// `csbl_clic_mode_t*`:: Interrupt privilege mode destination.
///
/// === Return Value
///
/// `csbl_result_success`:: Modification successful.
/// `csbl_result_error_bounds`:: Interrupt identification out of bounds.
csbl_result_t csbl_clic_get_interrupt_attributes(
    const struct csbl_clic_t *,
    csbl_clic_interrupt_input_t,
    csbl_bool_t *,
    csbl_clic_trigger_t *,
    csbl_clic_mode_t *
);

/// == Function `csbl_clic_allocate`
///
/// Allocates interrupt-handling structures.
///
/// === Parameters
///
/// `csbl_alloc_allocator*`:: Pointer to allocator for internal structures.
/// `csbl_uword_t`:: Number of platform (i.e. non-standard) interrupts to
/// support.
///
/// === Return Value
///
/// `csbl_result_t`:: Always `csbl_result_success`.
csbl_result_t csbl_clic_allocate(csbl_alloc_allocator *, csbl_uword_t);

/// == Function `csbl_clic_initialize`
///
/// Initializes interrupt-handling per-HART structures and registers.
///
/// === Parameters
///
/// `csbl_alloc_allocator*`:: Pointer to allocator for internal structures.
/// `csbl_clic_trap_handler`:: Pointer to default interrupt handler.
///
/// === Return Value
///
/// `csbl_result_t`:: Always `csbl_result_success`.
csbl_result_t csbl_clic_initialize(csbl_alloc_allocator *, csbl_clic_trap_handler);

/// == Function `csbl_clic_set_interrupt_handler`
///
/// Assigns an interrupt handler to an interrupt.
///
/// === Parameters
/// `const struct csbl_clic_t*`:: Device instance identification.
/// `csbl_clic_interrupt_input_t`:: Interrupt identification (note first 16
/// interrupt numbers are reserved).
/// `csbl_clic_trap_handler`:: Pointer to custom interrupt handler.
///
/// === Return Value
///
/// `csbl_result_success`:: Modification successful.
/// `csbl_result_error_bounds`:: Interrupt identification out of bounds.
csbl_result_t csbl_clic_set_interrupt_handler(
    const struct csbl_clic_t *, csbl_clic_interrupt_input_t, csbl_clic_trap_handler
);

/// == Function `csbl_clic_set_interrupt_handler`
///
/// Assigns a direct interrupt handler to an interrupt.
///
/// === Parameters
/// `const struct csbl_clic_t*`:: Device instance identification.
/// `csbl_clic_interrupt_input_t`:: Interrupt identification (note first 16
/// interrupt numbers are reserved).
/// `csbl_clic_direct_interrupt_handler`:: Pointer to custom interrupt handler.
///
/// === Return Value
///
/// `csbl_result_success`:: Modification successful.
/// `csbl_result_error_bounds`:: Interrupt identification out of bounds.
csbl_result_t csbl_clic_set_interrupt_handler_direct(
    const struct csbl_clic_t *instance,
    const csbl_clic_interrupt_input_t input,
    const csbl_clic_direct_interrupt_handler handler
);

#endif
