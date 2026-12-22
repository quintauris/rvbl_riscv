/*
 * Copyright 2026 Quintauris GmbH
 * Licensed under the Apache License, Version 2.0 (the "License").
 * https://www.apache.org/licenses/LICENSE-2.0
 */

#include "csbl/aplic/csbl_aplic.h"
#include "csbl/imsic/csbl_hart.h"
#include "csbl/interrupt/csbl_hart.h"
#include "csbl/machine/csbl_aplic.h"
#include "csbl/machine/csbl_machine.h"
#include "csbl/test/csbl_test.h"
#include "csbl/type/csbl_types.h"

#if 0
static const csbl_imsic_interrupt_source_t kEEID = 5, kIrq = 5;
static volatile csbl_uint32_t count = 0;

void machine_irq_handler(volatile csbl_interrupt_hart_context *context)
{
    csbl_imsic_interrupt_source_t source;

    (void)context;

    csbl_imsic_hart_get_top_interrupt(csbl_imsic_mode_machine, &source);
    source &= 0x7FF;
    csbl_imsic_hart_set_interrupt_pending(csbl_imsic_mode_machine, source, csbl_false);
    ASSERT_EQ(source, kIrq);
    ++count;
}
#endif

int main(void)
{
#if 0
    const csbl_uint32_t PRORIETARY_SINGLECORE_RHX = 0x80000402;
    const csbl_uint32_t ARCV_RHX_1_0 = 0x00020100;
#endif

    csbl_hart_hang_if_not(0);
    csbl_test_initialize();

    // This test works on RT-Europa Cl 2 (Synopsys VDK model) but not on other
    // machines like RT-Europa Cl 1, because those don't have a "test register"
    // at 0x00044000 that causes an external interrupt.
#if 0
    if ((csbl_marchid_read() == PRORIETARY_SINGLECORE_RHX) &&
        (csbl_mimpid_read() == ARCV_RHX_1_0)) {
        const csbl_imsic_hart_delivery_t kDMSI = 0x0;
        const csbl_uword_t LEVEL1 = 6, SM = LEVEL1;
        // 32-bit read this address twice to trigger interrupt kIrq
        volatile const csbl_uint32_t *IRQ_TRIGGERING_DEVICE =
            (volatile const csbl_uint32_t *)0x44000;
        csbl_uint32_t read_a, read_b;
        const csbl_aplic_source_configuration_t source_configuration = {
            .delgated = csbl_false, .source_mode = aplic_sourcecfg_source_mode_values_level1
        };
        const csbl_aplic_target_configuration_msi_t target_configuration = {
            .guest = 0, .hart = 0, .id = kEEID
        };

        ASSERT_EQ(csbl_interrupt_hart_current_initialize_traps(NULL, NULL), csbl_result_success);
        ASSERT_EQ(
            csbl_interrupt_hart_current_set_trap_handler(
                csbl_interrupt_hart_privilege_m,
                CSBL_INTERRUPT(mcause_code_values_Interrupt_MachineExternal),
                machine_irq_handler
            ),
            csbl_result_success
        );

        csbl_mstatus_fs_write(1);
        csbl_mstatush_mdt_clear();
        csbl_mstatus_mie_set();
        csbl_mie_meie_set();

        ASSERT_EQ(
            csbl_imsic_hart_set_delivery(
                csbl_imsic_mode_machine,
                csbl_imsic_delivery_enabled | csbl_imsic_delivery_plic_or_aplic |
                    0x20000000 /* Proprietary Synopsys (0x3 - Enable both MMSI
                                  and DMSI) */
            ),
            csbl_result_success
        );
        ASSERT_EQ(
            csbl_imsic_hart_set_interrupt_enable(
                csbl_imsic_mode_machine, kEEID, csbl_true
            ),
            csbl_result_success
        );

        // APLIC configuration necessary for IMSIC to deliver interrupt kIrq
        csbl_aplic_domaincfg_dm_write(&csbl_aplic_instance_m_domain, aplic_domaincfg_dm_values_msi);
        csbl_aplic_domaincfg_ie_set(&csbl_aplic_instance_m_domain);
        ASSERT_EQ(
            csbl_aplic_set_source_configuration(
                &csbl_aplic_instance_m_domain, kIrq, &source_configuration
            ),
            csbl_result_success
        );
        ASSERT_EQ(
            csbl_aplic_set_interrupt_enable(&csbl_aplic_instance_m_domain, kIrq, csbl_true),
            csbl_result_success
        );
        ASSERT_EQ(
            csbl_aplic_set_target_configuration_msi(
                &csbl_aplic_instance_m_domain, kIrq, &target_configuration
            ),
            csbl_result_success
        );

        ASSERT_EQ(count, 0);

        // Trigger external interrupt
        read_a = *IRQ_TRIGGERING_DEVICE;
        read_b = *IRQ_TRIGGERING_DEVICE;

        ASSERT_EQ(read_a, 0xDEADBEEF)
        ASSERT_EQ(read_b, 0)

        while (count == 0) {
            __asm__ volatile("wfi\n\t");
        }

        ASSERT_EQ(count, 1);
        PASS();
    }
    else
#endif
    {
        SKIP();
    }

    return 0;
}
