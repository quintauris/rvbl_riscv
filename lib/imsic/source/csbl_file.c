/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "csbl/imsic/csbl_file.h"

#include "csbl/imsic/csbl_common.h"
#include "csbl/machine/csbl_configuration.h"
#include "csbl/machine/csbl_imsic.h"
#include "csbl/type/csbl_types.h"

struct interrupt_file
{
    csbl_int32_t seteipnum_le;
    csbl_int32_t seteipnum_be;
};

csbl_result_t csbl_imsic_file_set_interrupt_pending(
    const struct csbl_imsic_t *device,
    const csbl_imsic_hart_t hart,
    const csbl_imsic_hart_mode_t mode,
    const csbl_imsic_interrupt_source_t source
)
{
    if (hart < CSBL_CONFIGURATION_HART_COUNT) {
        switch (mode) {
        case csbl_imsic_mode_machine:
            csbl_imsic_mseteipnum_le_write(device, hart, source);
            break;
        case csbl_imsic_mode_supervisor:
            csbl_imsic_sseteipnum_le_write(device, hart, source);
            break;
        default:
            return csbl_result_error_bounds;
        }

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}
