/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "csbl/aclint/csbl_aclint.h"

#include "csbl/hardware/csbl_hardware.h"
#include "csbl/machine/csbl_aclint.h"
#include "csbl/type/csbl_types.h"

csbl_result_t csbl_aclint_set_compare(
    const struct csbl_aclint_t *const instance,
    const csbl_aclint_hart_t hart,
    const csbl_aclint_time_t time
)
{
    if ((hart <= CSBL_ACLINT_MAX_HART_ID) && (hart < instance->hart_count_parameter)) {
        CSBL_INDEXED_REGISTER_FIELD_WRITE(
            aclint, mtimer_compare, instance, mtimecmp, hart, timecmp, time
        );

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_aclint_get_compare(
    const struct csbl_aclint_t *const instance,
    const csbl_aclint_hart_t hart,
    csbl_aclint_time_t *time
)
{
    if ((hart <= CSBL_ACLINT_MAX_HART_ID) && (hart < instance->hart_count_parameter)) {
        *time = CSBL_INDEXED_REGISTER_READ(aclint, mtimer_compare, instance, mtimecmp, hart).w;

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_aclint_machine_set_pending(
    const struct csbl_aclint_t *const instance,
    const csbl_aclint_hart_t hart,
    const csbl_bool_t pending
)
{
    if ((hart <= CSBL_ACLINT_MAX_HART_ID) && (hart < instance->hart_count_parameter)) {
        CSBL_INDEXED_REGISTER_FIELD_WRITE(
            aclint, machine_interrupt, instance, msip, hart, sip, pending ? 1 : 0
        );

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}

csbl_result_t csbl_aclint_supervisor_pending(
    const struct csbl_aclint_t *const instance,
    const csbl_aclint_hart_t hart,
    const csbl_bool_t pending
)
{
    if ((hart <= CSBL_ACLINT_MAX_HART_ID) && (hart < instance->hart_count_parameter)) {
        CSBL_INDEXED_REGISTER_FIELD_WRITE(
            aclint, supervisor_interrupt, instance, setssip, hart, setssip, pending ? 1 : 0
        );

        return csbl_result_success;
    } else {
        return csbl_result_error_bounds;
    }
}
