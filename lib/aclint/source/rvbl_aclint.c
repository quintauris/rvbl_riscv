/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "rvbl/aclint/rvbl_aclint.h"

#include "rvbl/hardware/rvbl_hardware.h"
#include "rvbl/machine/rvbl_aclint.h"
#include "rvbl/type/rvbl_types.h"

rvbl_result_t rvbl_aclint_set_compare(
    const struct rvbl_aclint_t *const instance,
    const rvbl_aclint_hart_t hart,
    const rvbl_aclint_time_t time
)
{
    if ((hart <= RVBL_ACLINT_MAX_HART_ID) && (hart < instance->hart_count_parameter)) {
        RVBL_INDEXED_REGISTER_FIELD_WRITE(
            aclint, mtimer_compare, instance, mtimecmp, hart, timecmp, time
        );

        return rvbl_result_success;
    } else {
        return rvbl_result_error_bounds;
    }
}

rvbl_result_t rvbl_aclint_get_compare(
    const struct rvbl_aclint_t *const instance,
    const rvbl_aclint_hart_t hart,
    rvbl_aclint_time_t *time
)
{
    if ((hart <= RVBL_ACLINT_MAX_HART_ID) && (hart < instance->hart_count_parameter)) {
        *time = RVBL_INDEXED_REGISTER_READ(aclint, mtimer_compare, instance, mtimecmp, hart).w;

        return rvbl_result_success;
    } else {
        return rvbl_result_error_bounds;
    }
}

rvbl_result_t rvbl_aclint_machine_set_pending(
    const struct rvbl_aclint_t *const instance,
    const rvbl_aclint_hart_t hart,
    const rvbl_bool_t pending
)
{
    if ((hart <= RVBL_ACLINT_MAX_HART_ID) && (hart < instance->hart_count_parameter)) {
        RVBL_INDEXED_REGISTER_FIELD_WRITE(
            aclint, machine_interrupt, instance, msip, hart, sip, pending ? 1 : 0
        );

        return rvbl_result_success;
    } else {
        return rvbl_result_error_bounds;
    }
}

rvbl_result_t rvbl_aclint_supervisor_pending(
    const struct rvbl_aclint_t *const instance,
    const rvbl_aclint_hart_t hart,
    const rvbl_bool_t pending
)
{
    if ((hart <= RVBL_ACLINT_MAX_HART_ID) && (hart < instance->hart_count_parameter)) {
        RVBL_INDEXED_REGISTER_FIELD_WRITE(
            aclint, supervisor_interrupt, instance, setssip, hart, setssip, pending ? 1 : 0
        );

        return rvbl_result_success;
    } else {
        return rvbl_result_error_bounds;
    }
}
