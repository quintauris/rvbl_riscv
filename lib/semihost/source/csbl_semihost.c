/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "csbl/semihost/csbl_semihost.h"
#include "csbl/c/string.h"
#include "csbl/type/csbl_types.h"

typedef enum csbl_semihost_operation
{
    csbl_semihost_operation_open = 0x01,
    csbl_semihost_operation_close = 0x02,
    csbl_semihost_operation_writec = 0x03,
    csbl_semihost_operation_write = 0x05,
    csbl_semihost_operation_read = 0x06,
    csbl_semihost_operation_flen = 0x0C,
    csbl_semihost_operation_clock = 0x10,
    csbl_semihost_operation_exit = 0x18,
    csbl_semihost_operation_exit_extended = 0x20
} csbl_semihost_operation;

extern csbl_uword_t csbl_semihost_interface(csbl_semihost_operation, const csbl_uword_t *);
static csbl_bool_t semihost_supported = csbl_false;
static csbl_bool_t semihost_exit_extended_supported = csbl_false;
static csbl_bool_t semihost_file_access_supported = csbl_false;

void csbl_semihost_initialize(void)
{
    const char *features_path = ":semihosting-features";
    csbl_uword_t parameters[3], clock;
    csbl_semihost_file_handle handle = -1;
    size_t size = 0;
    csbl_uint8_t bytes[8];

    clock = csbl_semihost_interface(csbl_semihost_operation_clock, 0);

    if (clock == 0) {
        return;
    }

    semihost_supported = csbl_true;

    parameters[0] = (csbl_uword_t)features_path;
    parameters[1] = csbl_semihost_file_mode_read_binary;
    parameters[2] = strlen(features_path);
    handle = csbl_semihost_interface(csbl_semihost_operation_open, parameters);

    if (((csbl_word_t)handle) == -1) {
        return;
    }

    semihost_file_access_supported = csbl_true;

    parameters[0] = handle;
    size = csbl_semihost_interface(csbl_semihost_operation_flen, parameters);

    if ((size == 0xFFFFFFFF) || (size < 4)) {
        return;
    }

    parameters[0] = handle;
    parameters[1] = (csbl_uword_t)bytes;
    parameters[2] = sizeof(bytes);
    size = sizeof(bytes) - csbl_semihost_interface(csbl_semihost_operation_read, parameters);

    if (size < 4) {
        return;
    }

    if ((bytes[0] != 0x53) || (bytes[1] != 0x48) || (bytes[2] != 0x46) || (bytes[3] != 0x42)) {
        return;
    }

    if ((size >= 5) && (bytes[4] & 1)) {
        semihost_exit_extended_supported = csbl_true;
    }
}

void csbl_semihost_assume(void)
{
    semihost_supported = csbl_true;
    semihost_exit_extended_supported = csbl_false;
    semihost_file_access_supported = csbl_false;
}

void csbl_semihost_exit(const csbl_semihost_exit_code code)
{
    const csbl_uword_t codes[] = {0x20026, code};

    if (semihost_supported) {
        if (semihost_exit_extended_supported) {
            csbl_semihost_interface(csbl_semihost_operation_exit_extended, codes);
        } else {
            csbl_semihost_interface(csbl_semihost_operation_exit, (const csbl_uword_t *)code);
        }
    }
}

csbl_semihost_file_handle
csbl_semihost_output_stream_open(const char *path, const csbl_semihost_file_mode mode)
{
    csbl_uword_t parameters[] = {(csbl_uword_t)path, mode, strlen(path)};

    if (semihost_supported) {
        if (semihost_file_access_supported) {
            return csbl_semihost_interface(csbl_semihost_operation_open, parameters);
        } else {
            return 0;
        }
    } else {
        return -1;
    }
}

void csbl_semihost_output_stream_write(
    const csbl_semihost_file_handle handle, const csbl_uint8_t *bytes, const csbl_uword_t count
)
{
    const csbl_uword_t parameters[] = {handle, (csbl_uword_t)bytes, count};

    if (semihost_supported) {
        if (semihost_file_access_supported) {
            csbl_semihost_interface(csbl_semihost_operation_write, parameters);
        } else {
            csbl_uword_t i;

            for (i = 0; i < count; ++i) {
                csbl_semihost_interface(
                    csbl_semihost_operation_writec, (const csbl_uword_t *)(bytes + i)
                );
            }
        }
    }
}

void csbl_semihost_output_stream_close(const csbl_semihost_file_handle handle)
{
    if (semihost_supported) {
        if (semihost_file_access_supported) {
            csbl_semihost_interface(csbl_semihost_operation_close, (const csbl_uword_t *)handle);
        }
    }
}
