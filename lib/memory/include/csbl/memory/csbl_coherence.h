/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#ifndef CSBL_COHERENCE_H
#define CSBL_COHERENCE_H

#include "csbl/compiler/csbl_compiler.h"

/// == Function `csbl_memory_coherence_instruction_fence`
/// Instruct the HART to synchronize instruction writes and fetches..
CSBL_INLINE() void csbl_memory_coherence_instruction_fence(void) { __asm__ volatile("fence.i"); }

#endif
