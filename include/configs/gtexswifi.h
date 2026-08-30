#ifndef __GTEXSWIFI_H
#define __GTEXSWIFI_H

/* RAM Configuration mapping 1.5 GB Total Workspace Capability */
#define CONFIG_SYS_SDRAM_BASE       0x80000000
#define PHYS_SDRAM_1                0x80000000
#define PHYS_SDRAM_1_SIZE           0x60000000  /* 1536 MB total memory allocation */

/* Watchdog register arrays extracted from your system config log */
#define CONFIG_HW_WATCHDOG
#define CONFIG_SPRD_WATCHDOG_SYS

#endif /* __GTEXSWIFI_H */
