/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#ifndef CSBL_APLIC_H
#define CSBL_APLIC_H

/// = Advanced Platform-Level Interrrupt Controller (APLIC) Device Library
/// Quintauris GmbH
/// :toc: left
///
/// Implements access to an APLIC device.

#include "csbl/machine/csbl_aplic.h"
#include "csbl/type/csbl_types.h"

/// == Type `csbl_aplic_interrupt_source_t`
///
/// Interrupt source (The RISC-V Advanced Interrupt Architecture, chapter 3.1).
typedef csbl_uword_t csbl_aplic_interrupt_source_t;

/// == Type `csbl_aplic_interrupt_priority_t`
///
/// Interrupt priority (The RISC-V Advanced Interrupt Architecture, chapter 3.3).
typedef csbl_uint32_t csbl_aplic_interrupt_priority_t;

/// == Type `csbl_aplic_hart_t`
///
/// RISC-V HART index.
typedef csbl_uword_t csbl_aplic_hart_t;

/// == Type `csbl_aplic_interrupt_domain_t`
///
/// Interrupt domain (The RISC-V Advanced Interrupt Architecture, chapter 4.2).
typedef csbl_uword_t csbl_aplic_interrupt_domain_t;

/// == Type `csbl_aplic_source_mode_t`
///
/// Interrupt domain (The RISC-V Advanced Interrupt Architecture, chapter 4.5.2, table 7).
typedef aplic_sourcecfg_source_mode_values csbl_aplic_source_mode_t;

/// == Type `csbl_aplic_source_configuration_t`
///
/// Interrupt source configuration (The RISC-V Advanced Interrupt Architecture, chapter 4.5.2).
typedef struct csbl_aplic_source_configuration
{
    csbl_bool_t delgated;
    union
    {
        csbl_aplic_interrupt_domain_t domain;
        csbl_aplic_source_mode_t source_mode;
    };
} csbl_aplic_source_configuration_t;

/// == Type `csbl_aplic_target_configuration_direct_t`
///
/// Interrupt target configuration (Direct, The RISC-V Advanced Interrupt Architecture,
/// chapter 4.5.16.1).
typedef struct csbl_aplic_target_configuration_direct
{
    csbl_aplic_hart_t hart;
    csbl_aplic_interrupt_priority_t priority;
} csbl_aplic_target_configuration_direct_t;

/// == Type `csbl_aplic_target_configuration_msi_t`
///
/// Interrupt target configuration (MSI, The RISC-V Advanced Interrupt Architecture,
/// chapter 4.5.16.2).
typedef struct csbl_aplic_target_configuration_msi
{
    csbl_aplic_hart_t hart;
    csbl_aplic_hart_t guest;
    csbl_aplic_interrupt_source_t id;
} csbl_aplic_target_configuration_msi_t;

/// == Macro `CSBL_APLIC_INVALID_INTERRUPT_SOURCE_ID`
///
/// Invalid interrupt source
/// https://github.com/riscv/riscv-aplic-spec/blob/master/riscv-aplic.adoc#4-interrupt-identifiers-ids[identification].
#define CSBL_APLIC_INVALID_INTERRUPT_SOURCE_ID (0)

/// == Macro `CSBL_APLIC_MIN_INTERRUPT_SOURCE_ID`
///
/// Minimum interrupt source identification.
#define CSBL_APLIC_MIN_INTERRUPT_SOURCE_ID (1)

/// == Macro `CSBL_APLIC_MAX_INTERRUPT_SOURCE_ID`
///
/// Maximum interrupt source identification.
#define CSBL_APLIC_MAX_INTERRUPT_SOURCE_ID (1023)

/// == Macro `CSBL_APLIC_MIN_INTERRUPT_SOURCE_ID`
///
/// Minimum interrupt target identification.
#define CSBL_APLIC_MIN_INTERRUPT_TARGET_ID (1)

/// == Macro `CSBL_APLIC_MAX_INTERRUPT_SOURCE_ID`
///
/// Maximum interrupt target identification.
#define CSBL_APLIC_MAX_INTERRUPT_TARGET_ID (1023)

/// == Function `csbl_aplic_set_source_configuration`
///
/// Sets configuration of an interrupt source.
///
/// === Parameters
///
/// `const struct csbl_aplic_t*`:: Device instance identification.
/// `csbl_aplic_interrupt_source_t`:: Interrupt source identification.
/// `const csbl_aplic_source_configuration_t*`:: New interrupt configuration.
///
/// === Return Value
///
/// `csbl_result_success`:: Modification successful.
/// `csbl_result_error_bounds`:: Source value out of bounds.
csbl_result_t csbl_aplic_set_source_configuration(
    const struct csbl_aplic_t *,
    csbl_aplic_interrupt_source_t,
    const csbl_aplic_source_configuration_t *
);

/// == Function `csbl_aplic_get_source_configuration`
///
/// Gets configuration of an interrupt source.
///
/// === Parameters
///
/// `const struct csbl_aplic_t*`:: Device instance identification.
/// `csbl_aplic_interrupt_source_t`:: Interrupt source identification.
/// `csbl_aplic_source_configuration_t*`:: Current nterrupt priority.
///
/// === Return Value
///
/// `csbl_result_success`:: Modification successful.
/// `csbl_result_error_bounds`:: Source value out of bounds.
csbl_result_t csbl_aplic_get_source_configuration(
    const struct csbl_aplic_t *, csbl_aplic_interrupt_source_t, csbl_aplic_source_configuration_t *
);

/// == Function `csbl_aplic_set_interrupt_pending`
///
/// Sets an interrupt source to pending.
///
/// === Parameters
///
/// `const struct csbl_aplic_t*`:: Device instance identification.
/// `csbl_aplic_interrupt_source_t`:: Interrupt source identification.
///
/// === Return Value
///
/// `csbl_result_success`:: Access successful.
/// `csbl_result_error_bounds`:: Source out of bounds.
csbl_result_t
csbl_aplic_set_interrupt_pending(const struct csbl_aplic_t *, csbl_aplic_interrupt_source_t);

/// == Function `csbl_aplic_get_interrupt_pending`
///
/// Gets whether an interrupt source is pending.
///
/// === Parameters
///
/// `const struct csbl_aplic_t*`:: Device instance identification.
/// `csbl_aplic_interrupt_source_t`:: Interrupt source identification.
/// `csbl_bool_t*`:: Pending status destination.
///
/// === Return Value
///
/// `csbl_result_success`:: Access successful.
/// `csbl_result_error_bounds`:: Source out of bounds or status pointer NULL.
csbl_result_t csbl_aplic_get_interrupt_pending(
    const struct csbl_aplic_t *, csbl_aplic_interrupt_source_t, csbl_bool_t *
);

/// == Function `csbl_aplic_clear_interrupt_pending_rectified`
///
/// Sets an interrupt source to not pending.
///
/// === Parameters
///
/// `const struct csbl_aplic_t*`:: Device instance identification.
/// `csbl_aplic_interrupt_source_t`:: Interrupt source identification.
///
/// === Return Value
///
/// `csbl_result_success`:: Access successful.
/// `csbl_result_error_bounds`:: Source out of bounds.
csbl_result_t
csbl_aplic_clear_interrupt_pending(const struct csbl_aplic_t *, csbl_aplic_interrupt_source_t);

/// == Function `csbl_aplic_get_interrupt_pending_rectified`
///
/// Gets whether an interrupt source is pending.
///
/// === Parameters
///
/// `const struct csbl_aplic_t*`:: Device instance identification.
/// `csbl_aplic_interrupt_source_t`:: Interrupt source identification.
/// `csbl_bool_t*`:: Pending status destination.
///
/// === Return Value
///
/// `csbl_result_success`:: Access successful.
/// `csbl_result_error_bounds`:: Source out of bounds or status pointer NULL.
csbl_result_t csbl_aplic_get_interrupt_pending_rectified(
    const struct csbl_aplic_t *, csbl_aplic_interrupt_source_t, csbl_bool_t *
);

/// == Function `csbl_aplic_set_interrupt_enable`
///
/// Enables or disables an interrupt source.
///
/// === Parameters
///
/// `const struct csbl_aplic_t*`:: Device instance identification.
/// `csbl_aplic_interrupt_source_t`:: Interrupt source identification.
/// `csbl_bool_t`:: Whether interrupt is enabled.
///
/// === Return Value
///
/// `csbl_result_success`:: Modification successful.
/// `csbl_result_error_bounds`:: Source or context out of bounds.
csbl_result_t csbl_aplic_set_interrupt_enable(
    const struct csbl_aplic_t *, csbl_aplic_interrupt_source_t, csbl_bool_t
);

/// == Function `csbl_aplic_get_interrupt_enable`
///
/// Gets whether an interrupt source is enabled or disabled.
///
/// === Parameters
///
/// `const struct csbl_aplic_t*`:: Device instance identification.
/// `csbl_aplic_interrupt_source_t`:: Interrupt source identification.
/// `csbl_bool_t*`:: Enable status destination.
///
/// === Return Value
///
/// `csbl_result_success`:: Access successful.
/// `csbl_result_error_bounds`:: Source or context out of bounds, or status
/// pointer NULL.
csbl_result_t csbl_aplic_get_interrupt_enable(
    const struct csbl_aplic_t *, csbl_aplic_interrupt_source_t, csbl_bool_t *
);

/// == Function `csbl_aplic_generate`
///
/// Generates a Message-Signaled Interrupt (MSI).
///
/// === Parameters
///
/// `const struct csbl_aplic_t*`:: Device instance identification.
/// `csbl_aplic_hart_t`:: Target HART.
/// `csbl_aplic_interrupt_source_t`:: Interrupt source identification.
///
/// === Return Value
///
/// `csbl_result_success`:: Access successful.
/// `csbl_result_error_bounds`:: Source out of bounds.
/// `csbl_result_error_busy`:: `genmsi` registery `busy` bit is set.
csbl_result_t
csbl_aplic_generate(const struct csbl_aplic_t *, csbl_aplic_hart_t, csbl_aplic_interrupt_source_t);

/// == Function `csbl_aplic_set_target_configuration_direct`
///
/// Sets configuration of an interrupt target, direct mode.
///
/// === Parameters
///
/// `const struct csbl_aplic_t*`:: Device instance identification.
/// `csbl_aplic_interrupt_source_t`:: Interrupt source identification.
/// `const csbl_aplic_source_configuration_direct_t*`:: New interrupt configuration.
///
/// === Return Value
///
/// `csbl_result_success`:: Modification successful.
/// `csbl_result_error_bounds`:: Source value out of bounds.
/// `csbl_result_error_state`:: `dm` field of `domaincfg` is not "direct".
csbl_result_t csbl_aplic_set_target_configuration_direct(
    const struct csbl_aplic_t *,
    csbl_aplic_interrupt_source_t,
    const csbl_aplic_target_configuration_direct_t *
);

/// == Function `csbl_aplic_set_target_configuration_direct`
///
/// Gets configuration of an interrupt target, direct mode.
///
/// === Parameters
///
/// `const struct csbl_aplic_t*`:: Device instance identification.
/// `csbl_aplic_interrupt_source_t`:: Interrupt source identification.
/// `csbl_aplic_source_configuration_direct_t*`:: Current interrupt configuration.
///
/// === Return Value
///
/// `csbl_result_success`:: Modification successful.
/// `csbl_result_error_bounds`:: Source value out of bounds.
/// `csbl_result_error_state`:: `dm` field of `domaincfg` is not "direct".
csbl_result_t csbl_aplic_get_target_configuration_direct(
    const struct csbl_aplic_t *,
    csbl_aplic_interrupt_source_t,
    csbl_aplic_target_configuration_direct_t *
);

/// == Function `csbl_aplic_set_target_configuration_msi`
///
/// Sets configuration of an interrupt target, MSI mode.
///
/// === Parameters
///
/// `const struct csbl_aplic_t*`:: Device instance identification.
/// `csbl_aplic_interrupt_source_t`:: Interrupt source identification.
/// `const csbl_aplic_source_configuration_msi_t*`:: New interrupt configuration.
///
/// === Return Value
///
/// `csbl_result_success`:: Modification successful.
/// `csbl_result_error_bounds`:: Source value out of bounds.
/// `csbl_result_error_state`:: `dm` field of `domaincfg` is not "MSI".
csbl_result_t csbl_aplic_set_target_configuration_msi(
    const struct csbl_aplic_t *,
    csbl_aplic_interrupt_source_t,
    const csbl_aplic_target_configuration_msi_t *
);

/// == Function `csbl_aplic_set_target_configuration_msi`
///
/// Gets configuration of an interrupt target, MSI mode.
///
/// === Parameters
///
/// `const struct csbl_aplic_t*`:: Device instance identification.
/// `csbl_aplic_interrupt_source_t`:: Interrupt source identification.
/// `csbl_aplic_source_configuration_msi_t*`:: Current interrupt configuration.
///
/// === Return Value
///
/// `csbl_result_success`:: Modification successful.
/// `csbl_result_error_bounds`:: Source value out of bounds.
/// `csbl_result_error_state`:: `dm` field of `domaincfg` is not "MSI".
csbl_result_t csbl_aplic_get_target_configuration_msi(
    const struct csbl_aplic_t *,
    csbl_aplic_interrupt_source_t,
    csbl_aplic_target_configuration_msi_t *
);

#endif
