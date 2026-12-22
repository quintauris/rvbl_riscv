/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "csbl/concurrency/csbl_spinlock.h"
#include "csbl/atomic/csbl_atomic.h"
#include "csbl/type/csbl_types.h"

#define SPINLOCK_FREE ((csbl_concurrency_spinlock)0)
#define SPINLOCK_BUSY ((csbl_concurrency_spinlock)1)

void csbl_concurrency_spinlock_acquire(csbl_concurrency_spinlock *const spinlock)
{
    while (!csbl_atomic_compare_and_set(spinlock, SPINLOCK_FREE, SPINLOCK_BUSY)) {
    }
}

csbl_bool_t csbl_concurrency_spinlock_try_acquire(
    csbl_concurrency_spinlock *const spinlock, csbl_uword_t attempts
)
{
    while ((attempts > 0) && !csbl_atomic_compare_and_set(spinlock, SPINLOCK_FREE, SPINLOCK_BUSY)) {
        --attempts;
    }

    return (attempts > 0) ? csbl_true : csbl_false;
}

void csbl_concurrency_spinlock_release(csbl_concurrency_spinlock *const spinlock)
{
    csbl_atomic_compare_and_set(spinlock, SPINLOCK_BUSY, SPINLOCK_FREE);
}
