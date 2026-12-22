/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "csbl/abi/csbl_abi.h"
#include "csbl/alloc/csbl_alloc_bump.h"
#include "csbl/clic/csbl_clic.h"
#include "csbl/interrupt/csbl_hart.h"
#include "csbl/machine/csbl_machine.h"
#include "csbl/test/csbl_test.h"
#include "csbl/type/csbl_types.h"

static const csbl_clic_interrupt_input_t interrupt_number = 16;
static volatile csbl_uword_t counter = 0;

static __attribute__((aligned(4))) csbl_uint8_t heap[4096];
static csbl_alloc_area area = {heap, sizeof(heap)};
static csbl_alloc_allocator allocator = {&csbl_alloc_bump_allocator, 1, &area};

static void unexpected_interrupt_handler(volatile csbl_clic_hart_context *context)
{
    (void)context;
    FAIL();
}

static void interrupt_handler(volatile csbl_clic_hart_context *context)
{
    (void)context;
    counter = 1;
}

static __attribute__((naked)) void direct_interrupt_handler(void)
{
    __asm__ volatile("addi gp, zero, 1");
    __asm__ volatile("mret");
}

int main(void)
{
    const struct csbl_clic_t *device = &csbl_clic_instance_default;
    csbl_bool_t enable = csbl_false, vectored = csbl_false;
    csbl_clic_trigger_t trigger = csbl_clic_trigger_negative_edge;
    csbl_clic_mode_t mode = csbl_clic_mode_user;

    csbl_hart_hang_if_not(0);
    csbl_test_initialize();

    counter = 0;

    csbl_test_log("start");

    ASSERT(
        (CSBL_REGISTER_FIELD_READ(clic, registers, device, cfg, nlbits) +
         CSBL_REGISTER_FIELD_READ(clic, registers, device, cfg, nmbits)) > 0
    );
    ASSERT(CSBL_REGISTER_FIELD_READ(clic, registers, device, info, num_interrupt) > 0);

    ASSERT_EQ(csbl_clic_allocate(&allocator, 32), csbl_result_success);
    ASSERT_EQ(csbl_clic_initialize(&allocator, unexpected_interrupt_handler), csbl_result_success);
    ASSERT_EQ(
        csbl_clic_set_interrupt_handler(device, interrupt_number, interrupt_handler),
        csbl_result_success
    );

    ASSERT_EQ(
        csbl_clic_get_interrupt_enable(device, interrupt_number, &enable), csbl_result_success
    );
    ASSERT(!enable);
    ASSERT_EQ(
        csbl_clic_set_interrupt_enable(device, interrupt_number, csbl_true), csbl_result_success
    );
    ASSERT_EQ(
        csbl_clic_get_interrupt_enable(device, interrupt_number, &enable), csbl_result_success
    );
    ASSERT(enable);

    csbl_test_log("1");
    csbl_test_log("1a");

    ASSERT_EQ(
        csbl_clic_get_interrupt_attributes(device, interrupt_number, &vectored, &trigger, &mode),
        csbl_result_success
    );

    csbl_test_log("2");

    ASSERT_EQ(csbl_interrupt_hart_current_enable_traps(), csbl_result_success);
    ASSERT_EQ(counter, 0);

    csbl_test_log("3");

    ASSERT_EQ(
        csbl_clic_set_interrupt_pending(device, interrupt_number, csbl_true), csbl_result_success
    );

    csbl_test_log("a");

    while (counter == 0) {
        __asm__ volatile("wfi\n\t");
    }

    ASSERT_EQ(counter, 1);

    ASSERT_EQ(
        csbl_clic_set_interrupt_handler_direct(device, interrupt_number, direct_interrupt_handler),
        csbl_result_success
    );

    csbl_global_pointer_register_write(0);
    ASSERT_EQ(
        csbl_clic_set_interrupt_pending(device, interrupt_number, csbl_true), csbl_result_success
    );

    csbl_test_log("b");

    while (counter == 0) {
        __asm__ volatile("wfi\n\t");
    }

    csbl_test_log("c");

    ASSERT_EQ(csbl_global_pointer_register_read(), (void *)1);

    ASSERT_EQ(csbl_interrupt_hart_current_disable_traps(), csbl_result_success);

    PASS();

    return 0;
}
