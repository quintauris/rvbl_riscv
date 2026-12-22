/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

/// = Common Software Base Layer Memory library
/// Quintauris GmbH
/// :toc: left
///
/// Implements memory management functions.

#ifndef CSBL_CACHE_H
#define CSBL_CACHE_H

#include "csbl/compiler/csbl_compiler.h"
#include "csbl/type/csbl_types.h"

/// == Function `csbl_memory_cache_clean`
/// Performs a clean operation on a cache block.
///
/// === Parameters
/// `csbl_pointer_t*`:: Effective address of cache block to operate on.
CSBL_INLINE() void csbl_memory_cache_clean(const csbl_pointer_t address)
{
    __asm__ volatile("cbo.clean (%0)" : : "r"(address));
}

/// == Function `csbl_memory_cache_flush`
/// Performs a flush operation on a cache block.
///
/// === Parameters
/// `csbl_pointer_t*`:: Effective address of cache block to operate on.
CSBL_INLINE() void csbl_memory_cache_flush(const csbl_pointer_t address)
{
    __asm__ volatile("cbo.flush (%0)" : : "r"(address));
}

/// == Function `csbl_memory_cache_clean`
/// Performs an invalidate operation on a cache block.
///
/// === Parameters
/// `csbl_pointer_t*`:: Effective address of cache block to operate on.
CSBL_INLINE() void csbl_memory_cache_invalidate(const csbl_pointer_t address)
{
    __asm__ volatile("cbo.inval (%0)" : : "r"(address));
}

/// == Function `csbl_memory_cache_clean`
/// Performs a zero operation on a cache block.
///
/// === Parameters
/// `csbl_pointer_t*`:: Effective address of cache block to operate on.
CSBL_INLINE() void csbl_memory_cache_zero(const csbl_pointer_t address)
{
    __asm__ volatile("cbo.zero (%0)" : : "r"(address));
}

/// == Function `csbl_memory_cache_prefetch_instruction`
/// Hints the hardware of an upcoming instruction fetch.
///
/// === Parameters
/// `csbl_pointer_t*`:: Address to hint for prefetching.
CSBL_INLINE() void csbl_memory_cache_prefetch_instruction(const csbl_pointer_t address)
{
    __asm__ volatile("prefetch.i 0(%0)" : : "r"(address));
}

/// == Function `csbl_memory_cache_prefetch_read`
/// Hints the hardware of an upcoming data read.
///
/// === Parameters
/// `csbl_pointer_t*`:: Address to hint for prefetching.
CSBL_INLINE() void csbl_memory_cache_prefetch_read(const csbl_pointer_t address)
{
    __asm__ volatile("prefetch.r 0(%0)" : : "r"(address));
}

/// == Function `csbl_memory_cache_prefetch_write`
/// Hints the hardware of an upcoming data write.
///
/// === Parameters
/// `csbl_pointer_t*`:: Address to hint for prefetching.
CSBL_INLINE() void csbl_memory_cache_prefetch_write(const csbl_pointer_t address)
{
    __asm__ volatile("prefetch.w 0(%0)" : : "r"(address));
}

#endif
