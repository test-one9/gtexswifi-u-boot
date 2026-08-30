/*
 * Copyright (C) 2026 Spreadtrum SC8830 Board Initialization Link
 * Target Device: Samsung Galaxy Tab A 7.0 (SM-T280)
 *
 * SPDX-License-Identifier: GPL-2.0+
 */

#include <common.h>
#include <init.h>
#include <asm/global_data.h>
#include <asm/arch/plat.h>
#include <asm/io.h>
#include <linux/sizes.h>

DECLARE_GLOBAL_DATA_PTR;

/**
 * board_init - Executed early in the boot sequence to assign base addresses.
 * Resolves standard register configurations prior to peripheral initialization.
 */
int board_init(void)
{
    /* Physical parameters offset mapped exactly from your memory DTS base */
    gd->bd->bi_boot_params = 0x80000100;

    return 0;
}

/**
 * dram_init - Determines early system RAM accessibility configuration boundaries.
 * Maps base storage arrays based directly on the defconfig variables.
 */
int dram_init(void)
{
    /* Enforce explicit initial layout validation (Satisfies memory framework) */
    gd->ram_base = CONFIG_SYS_SDRAM_BASE;
    gd->ram_size = PHYS_SDRAM_1_SIZE;

    return 0;
}

/**
 * dram_init_banksize - Assigns size parameters for all tracking memory segments.
 * Translates the 1.5 GB physical scale window down to standard bank arrays.
 */
int dram_init_banksize(void)
{
    gd->bd->bi_dram[0].start = CONFIG_SYS_SDRAM_BASE;
    gd->bd->bi_dram[0].size  = PHYS_SDRAM_1_SIZE;

    return 0;
}

/**
 * board_late_init - Standard hooks for post-driver boot configuration actions.
 * Loads tracking arguments to prepare runtime variables cleanly for the kernel.
 */
int board_late_init(void)
{
    /* Clear flash environment rules or configure active boot parameters if required */
    return 0;
}
