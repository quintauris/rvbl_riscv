/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#ifndef CSBL_ATOMIC_H
#define CSBL_ATOMIC_H

/// = Common Software Base Layer Atomics Library
/// Quintauris GmbH
/// :toc: left
///
/// Implements RISC-V Atomic operations (LR/SC, addition, bitwise, max/min).

#include "csbl/type/csbl_types.h"

/// == Function `csbl_atomic_load_reserved`
/// Atomically loads value from given address, putting a reservation on it.
///
/// === Parameters
/// `csbl_uword_t*`:: Address to load/reserve from.
///
/// === Return value
/// `csbl_uword_t`:: Current value on given address.
CSBL_INLINE() csbl_uword_t csbl_atomic_load_reserved(volatile csbl_uword_t *const address)
{
    csbl_uword_t result;

    __asm__ volatile("lr.w %0, 0(%1)\n\t" : "=r"(result) : "r"(address) :);

    return result;
}

/// == Function `csbl_atomic_store_conditional`
/// Atomically stores value in given address, if reservation from a previous load
/// is kept.
///
/// === Parameters
/// `csbl_uword_t*`:: Address to store value into.
/// `csbl_uword_t`:: Value sto store into.
///
/// === Return value
/// `csbl_bool_t`:: Whether store operation has been successful.
CSBL_INLINE() csbl_bool_t
csbl_atomic_store_conditional(volatile csbl_uword_t *const address, const csbl_uword_t value)
{
    csbl_uword_t result;

    __asm__ volatile("sc.w %0, %1, 0(%2)\n\t" : "=r"(result) : "r"(value), "r"(address) :);

    return (result == 0) ? csbl_true : csbl_false;
}

/// == Function `csbl_atomic_compare_and_swap`
/// Atomically compares value in given address, then sets a new value if equals.
///
/// === Parameters
/// `csbl_uword_t*`:: Address to compare/store value.
/// `csbl_uword_t`:: Expected value (to compare).
/// `csbl_uword_t`:: Desired value (to store).
///
/// === Return value
/// `csbl_bool_t`:: Whether compare/store operation has been successful.
csbl_bool_t csbl_atomic_compare_and_set(
    volatile csbl_uword_t *const address, const csbl_uword_t expected, const csbl_uword_t desired
);

#define CSBL_ATOMIC_OPERATION(type, name, opcode)                                                  \
    CSBL_INLINE() type csbl_atomic_##name(volatile type *const address, const type value)          \
    {                                                                                              \
        type result;                                                                               \
                                                                                                   \
        __asm__ volatile(#opcode " %0, %1, (%2)\n\t" : "=r"(result) : "r"(value), "r"(address) :); \
                                                                                                   \
        return result;                                                                             \
    }

/// == Function `csbl_atomic_fetch_add`
/// Atomically reads/operates/stores value in given address.
///
/// === Parameters
/// `csbl_uword_t*`:: Address of first input value and destination.
/// `csbl_uword_t`:: Second input value.
///
/// === Return value
/// `csbl_word_t`:: Value before operation.
CSBL_ATOMIC_OPERATION(csbl_word_t, fetch_add, amoadd.w)

/// == Function `csbl_atomic_fetch_and`
/// Atomically reads/operates/stores value in given address.
///
/// === Parameters
/// `csbl_uword_t*`:: Address of first input value and destination.
/// `csbl_uword_t`:: Second input value.
///
/// === Return value
/// `csbl_word_t`:: Value before operation.
CSBL_ATOMIC_OPERATION(csbl_uword_t, fetch_and, amoand.w)

/// == Function `csbl_atomic_fetch_or`
/// Atomically reads/operates/stores value in given address.
///
/// === Parameters
/// `csbl_uword_t*`:: Address of first input value and destination.
/// `csbl_uword_t`:: Second input value.
///
/// === Return value
/// `csbl_word_t`:: Value before operation.
CSBL_ATOMIC_OPERATION(csbl_uword_t, fetch_or, amoor.w)

/// == Function `csbl_atomic_fetch_xor`
/// Atomically reads/operates/stores value in given address.
///
/// === Parameters
/// `csbl_uword_t*`:: Address of first input value and destination.
/// `csbl_uword_t`:: Second input value.
///
/// === Return value
/// `csbl_word_t`:: Value before operation.
CSBL_ATOMIC_OPERATION(csbl_uword_t, fetch_xor, amoxor.w)

/// == Function `csbl_atomic_fetch_min`
/// Atomically reads/operates/stores value in given address.
///
/// === Parameters
/// `csbl_uword_t*`:: Address of first input value and destination.
/// `csbl_uword_t`:: Second input value.
///
/// === Return value
/// `csbl_word_t`:: Value before operation.
CSBL_ATOMIC_OPERATION(csbl_word_t, fetch_min, amomin.w)

/// == Function `csbl_atomic_fetch_max`
/// Atomically reads/operates/stores value in given address.
///
/// === Parameters
/// `csbl_uword_t*`:: Address of first input value and destination.
/// `csbl_uword_t`:: Second input value.
///
/// === Return value
/// `csbl_word_t`:: Value before operation.
CSBL_ATOMIC_OPERATION(csbl_word_t, fetch_max, amomax.w)

/// == Function `csbl_atomic_fetch_min_unsigned`
/// Atomically reads/operates/stores value in given address.
///
/// === Parameters
/// `csbl_uword_t*`:: Address of first input value and destination.
/// `csbl_uword_t`:: Second input value.
///
/// === Return value
/// `csbl_word_t`:: Value before operation.
CSBL_ATOMIC_OPERATION(csbl_uword_t, fetch_min_unsigned, amominu.w)

/// == Function `csbl_atomic_fetch_max_unsigned`
/// Atomically reads/operates/stores value in given address.
///
/// === Parameters
/// `csbl_uword_t*`:: Address of first input value and destination.
/// `csbl_uword_t`:: Second input value.
///
/// === Return value
/// `csbl_word_t`:: Value before operation.
CSBL_ATOMIC_OPERATION(csbl_uword_t, fetch_max_unsigned, amominu.w)

#endif
