/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#ifndef CSBL_SPINLOCK_H
#define CSBL_SPINLOCK_H

/// = Common Software Base Layer Concurrency Library
/// Quintauris GmbH
/// :toc: left
///
/// Implements basic concurrency concepts.

#include "csbl/type/csbl_types.h"

/// == Type `csbl_concurrency_spinlock`
/// Spinlock controlling access to a critical region.
typedef volatile csbl_uword_t csbl_concurrency_spinlock;

/// == Constant `CSBL_CONCURRENCY_SPINLOCK_INITIALIZER`
/// Safe initializer value for Spinlock-typed variables.
#define CSBL_CONCURRENCY_SPINLOCK_INITIALIZER ((csbl_concurrency_spinlock)0)

/// == Function `csbl_concurrency_spinlock_acquire`
///
/// Unconditionally blocks (spins) until the lock is acquired.
///
/// === Parameters
/// `csbl_concurrency_spinlock*`:: Address of spinlock to acquire.
void csbl_concurrency_spinlock_acquire(csbl_concurrency_spinlock *);

/// == Function `csbl_concurrency_spinlock_try_acquire`
///
/// Conditionally blocks (spins) until the lock is acquired.
///
/// === Parameters
/// `csbl_concurrency_spinlock*`:: Address of spinlock to acquire.
/// `csbl_uword_t`:: Number of attempts to acquire the lock before giving up.
///
/// === Return value
/// `csbl_bool_t`:: Whether the lock has been successfully acquired.
csbl_bool_t csbl_concurrency_spinlock_try_acquire(csbl_concurrency_spinlock *, csbl_uword_t);

/// == Function `csbl_concurrency_spinlock_release`
///
/// Releases a lock, potentially unblocking another thread blocked on it.
///
/// === Parameters
/// `csbl_concurrency_spinlock*`:: Address of spinlock to release.
void csbl_concurrency_spinlock_release(csbl_concurrency_spinlock *);

#endif
