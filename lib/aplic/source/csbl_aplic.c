/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "csbl/aplic/csbl_aplic.h"

#include "csbl/compiler/csbl_compiler.h"
#include "csbl/machine/csbl_aplic.h"
#include "csbl/machine/csbl_configuration.h"
#include "csbl/type/csbl_types.h"

csbl_result_t csbl_aplic_set_source_configuration(
    const struct csbl_aplic_t *const device,
    const csbl_aplic_interrupt_source_t source,
    const csbl_aplic_source_configuration_t *const configuration
)
{
    if ((source >= CSBL_APLIC_MIN_INTERRUPT_SOURCE_ID) &&
        (source <= CSBL_APLIC_MAX_INTERRUPT_SOURCE_ID)) {
        if (configuration->delgated) {
            csbl_aplic_sourcecfg_delegate_set(device, source);
            csbl_aplic_sourcecfg_child_index_write(device, source, configuration->domain);
        } else {
            csbl_aplic_sourcecfg_delegate_clear(device, source);
            csbl_aplic_sourcecfg_source_mode_write(device, source, configuration->source_mode);
        }

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_aplic_get_source_configuration(
    const struct csbl_aplic_t *const device,
    const csbl_aplic_interrupt_source_t source,
    csbl_aplic_source_configuration_t *const configuration
)
{
    if ((source >= CSBL_APLIC_MIN_INTERRUPT_SOURCE_ID) &&
        (source <= CSBL_APLIC_MAX_INTERRUPT_SOURCE_ID)) {
        configuration->delgated = csbl_aplic_sourcecfg_delegate_read(device, source);

        if (configuration->delgated) {
            configuration->domain = csbl_aplic_sourcecfg_child_index_read(device, source);
        } else {
            configuration->source_mode = csbl_aplic_sourcecfg_source_mode_read(device, source);
        }

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_aplic_set_interrupt_pending(
    const struct csbl_aplic_t *const device, const csbl_aplic_interrupt_source_t source
)
{
    if ((source >= CSBL_APLIC_MIN_INTERRUPT_SOURCE_ID) &&
        (source <= CSBL_APLIC_MAX_INTERRUPT_SOURCE_ID)) {
        csbl_aplic_setipnum_write(device, source);

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_aplic_clear_interrupt_pending(
    const struct csbl_aplic_t *const device, const csbl_aplic_interrupt_source_t source
)
{
    if ((source >= CSBL_APLIC_MIN_INTERRUPT_SOURCE_ID) &&
        (source <= CSBL_APLIC_MAX_INTERRUPT_SOURCE_ID)) {
        csbl_aplic_clripnum_write(device, source);

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_aplic_get_interrupt_pending(
    const struct csbl_aplic_t *const device,
    const csbl_aplic_interrupt_source_t source,
    csbl_bool_t *const pending
)
{
    if ((source >= CSBL_APLIC_MIN_INTERRUPT_SOURCE_ID) &&
        (source <= CSBL_APLIC_MAX_INTERRUPT_SOURCE_ID)) {
        const csbl_uint32_t word = csbl_aplic_setip_read(device, source / XLEN);
        const csbl_uint32_t mask = 1U << (source % XLEN);

        *pending = (word & mask) ? csbl_true : csbl_false;

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_aplic_get_interrupt_pending_rectified(
    const struct csbl_aplic_t *const device,
    const csbl_aplic_interrupt_source_t source,
    csbl_bool_t *const pending
)
{
    if ((source >= CSBL_APLIC_MIN_INTERRUPT_SOURCE_ID) &&
        (source <= CSBL_APLIC_MAX_INTERRUPT_SOURCE_ID)) {
        const csbl_uint32_t word = csbl_aplic_in_clrip_read(device, source / XLEN);
        const csbl_uint32_t mask = 1U << (source % XLEN);

        *pending = (word & mask) ? csbl_true : csbl_false;

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_aplic_set_interrupt_enable(
    const struct csbl_aplic_t *const device,
    const csbl_aplic_interrupt_source_t source,
    const csbl_bool_t enable
)
{
    if ((source >= CSBL_APLIC_MIN_INTERRUPT_SOURCE_ID) &&
        (source <= CSBL_APLIC_MAX_INTERRUPT_SOURCE_ID)) {
        const csbl_uint32_t word = source / XLEN;
        const csbl_uint32_t mask = 1 << (source % XLEN);

        if (enable) {
            csbl_aplic_setie_write(device, word, mask);
        } else {
            csbl_aplic_clrie_write(device, word, mask);
        }

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_aplic_get_interrupt_enable(
    const struct csbl_aplic_t *const device,
    const csbl_aplic_interrupt_source_t source,
    csbl_bool_t *const enable
)
{
    if ((source >= CSBL_APLIC_MIN_INTERRUPT_SOURCE_ID) &&
        (source <= CSBL_APLIC_MAX_INTERRUPT_SOURCE_ID)) {
        const csbl_uint32_t word = csbl_aplic_setie_read(device, source / XLEN);
        const csbl_uint32_t mask = 1U << (source % XLEN);

        *enable = (word & mask) ? csbl_true : csbl_false;

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_aplic_generate(
    const struct csbl_aplic_t *device, csbl_aplic_hart_t hart, csbl_aplic_interrupt_source_t source
)
{
    if ((source >= CSBL_APLIC_MIN_INTERRUPT_SOURCE_ID) &&
        (source <= CSBL_APLIC_MAX_INTERRUPT_SOURCE_ID) && (hart < CSBL_CONFIGURATION_HART_COUNT)) {
        if (!csbl_aplic_genmsi_busy(device)) {
            csbl_aplic_genmsi_write(device, source | (hart << 18));

            return csbl_result_success;
        } else {
            return csbl_result_error_busy;
        }
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_aplic_set_target_configuration_direct(
    const struct csbl_aplic_t *device,
    csbl_aplic_interrupt_source_t source,
    const csbl_aplic_target_configuration_direct_t *configuration
)
{
    if ((source >= CSBL_APLIC_MIN_INTERRUPT_SOURCE_ID) &&
        (source <= CSBL_APLIC_MAX_INTERRUPT_SOURCE_ID)) {
        switch (csbl_aplic_domaincfg_dm_read(device)) {
        case aplic_domaincfg_dm_values_direct:
            csbl_aplic_target_hart_index_write(device, source, configuration->hart);
            csbl_aplic_target_iprio_write(device, source, configuration->priority);
            return csbl_result_success;
        default:
            return csbl_result_error_state;
        }
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_aplic_get_target_configuration_direct(
    const struct csbl_aplic_t *device,
    csbl_aplic_interrupt_source_t source,
    csbl_aplic_target_configuration_direct_t *configuration
)
{
    if ((source >= CSBL_APLIC_MIN_INTERRUPT_SOURCE_ID) &&
        (source <= CSBL_APLIC_MAX_INTERRUPT_SOURCE_ID)) {
        switch (csbl_aplic_domaincfg_dm_read(device)) {
        case aplic_domaincfg_dm_values_direct:
            configuration->hart = csbl_aplic_target_hart_index_read(device, source);
            configuration->priority = csbl_aplic_target_iprio_read(device, source);
            return csbl_result_success;
        default:
            return csbl_result_error_state;
        }
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_aplic_set_target_configuration_msi(
    const struct csbl_aplic_t *device,
    csbl_aplic_interrupt_source_t source,
    const csbl_aplic_target_configuration_msi_t *configuration
)
{
    if ((source >= CSBL_APLIC_MIN_INTERRUPT_SOURCE_ID) &&
        (source <= CSBL_APLIC_MAX_INTERRUPT_SOURCE_ID)) {
        switch (csbl_aplic_domaincfg_dm_read(device)) {
        case aplic_domaincfg_dm_values_msi:
            csbl_aplic_target_hart_index_write(device, source, configuration->hart);
            csbl_aplic_target_guest_index_write(device, source, configuration->guest);
            csbl_aplic_target_eeid_write(device, source, configuration->id);
            return csbl_result_success;
        default:
            return csbl_result_error_state;
        }
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_aplic_get_target_configuration_msi(
    const struct csbl_aplic_t *device,
    csbl_aplic_interrupt_source_t source,
    csbl_aplic_target_configuration_msi_t *configuration
)
{
    if ((source >= CSBL_APLIC_MIN_INTERRUPT_SOURCE_ID) &&
        (source <= CSBL_APLIC_MAX_INTERRUPT_SOURCE_ID)) {
        switch (csbl_aplic_domaincfg_dm_read(device)) {
        case aplic_domaincfg_dm_values_msi:
            configuration->hart = csbl_aplic_target_hart_index_read(device, source);
            configuration->guest = csbl_aplic_target_guest_index_read(device, source);
            configuration->id = csbl_aplic_target_eeid_read(device, source);
            return csbl_result_success;
        default:
            return csbl_result_error_state;
        }
    } else {
        return csbl_result_error_bounds;
    }
}
