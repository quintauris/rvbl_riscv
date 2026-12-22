/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#ifndef CSBL_SEMIHOST_H
#define CSBL_SEMIHOST_H

#include "csbl/type/csbl_types.h"

/// = RISC-V Semihost Library
/// Quintauris GmbH
/// :toc: left
///
/// Implements semihost-related types and functions.

/// == Function `csbl_semihost_initialize`
///
/// Initializes the semihosting environment.
void csbl_semihost_initialize(void);

/// == Function `csbl_semihost_assume`
///
/// Initializes the semihosting environment without any run-time checks.
void csbl_semihost_assume(void);

/// == Type `csbl_semihost_exit_code`
///
/// Valid exit codes for semihost EXIT operation.
typedef enum csbl_semihost_exit_code
{
    csbl_semihost_exit_code_success = 0,
    csbl_semihost_exit_code_error = 1,
    csbl_semihost_exit_code_skip = 2,
    csbl_semihost_exit_code_user = 3
} csbl_semihost_exit_code;

/// == Type `csbl_semihost_file_handle`
///
/// Handle type for semihosting OPEN operation.
typedef csbl_uword_t csbl_semihost_file_handle;

/// == Type `csbl_semihost_file_mode`
///
/// Valid file open modes for semihosting OPEN operation.
typedef enum csbl_semihost_file_mode
{
    csbl_semihost_file_mode_read_binary = 1,
    csbl_semihost_file_mode_write_plus = 6
} csbl_semihost_file_mode;

/// == Function `csbl_semihost_output_stream_open`
///
/// Opens a file through the semihosting interface.
///
/// === Parameters
/// `const char*`:: File to open (use `":tt"` for stdin/stdout).
/// `csbl_semihost_file_mode`:: File open mode.
///
/// === Return value
/// `csbl_semihost_file_handle`:: Resulting open file handle.
csbl_semihost_file_handle csbl_semihost_output_stream_open(const char *, csbl_semihost_file_mode);

/// == Function `csbl_semihost_output_stream_write`
///
/// Writes to an open file through the semihosting interface.
///
/// === Parameters
/// `csbl_semihost_file_handle`:: Target open file handle.
/// `const csbl_uint8_t*`:: Data to write.
/// `csbl_uword_t`:: Number of bytes in previous parameter.
void csbl_semihost_output_stream_write(
    csbl_semihost_file_handle, const csbl_uint8_t *, csbl_uword_t
);

/// == Function `csbl_semihost_output_stream_write`
///
/// Closes an open file through the semihosting interface.
///
/// === Parameters
/// `csbl_semihost_file_handle`:: Target open file handle.
void csbl_semihost_output_stream_close(csbl_semihost_file_handle);

/// == Function `csbl_semihost_exit`
///
/// Performs a semihosting exit operation.
///
/// === Parameters
/// `csbl_semihost_exit_code`:: Exit code to pass to the semihosting.
void csbl_semihost_exit(csbl_semihost_exit_code);

#endif
