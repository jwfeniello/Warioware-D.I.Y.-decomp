/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OS_GetInitArenaHi main_02094080_usa_angr
#define gOSArenaWork target_021d48d8
#define OS_GetConsoleType target_0209393c
/* NAMES END */
#include "wwdiy/nitro_libs.h"

/* Addresses and sizes the linker puts in. */
extern char gLinkerDtcm[];
extern char gLinkerSystemStackSize[];
extern char gLinkerIrqStackSize[];
extern char gLinkerDtcmDataEnd[];
extern char gLinkerMainMemoryEnd[];
extern char gLinkerSharedAreaEnd[];
extern char gLinkerArm9WorkRamEnd[];

extern OSArenaWork gOSArenaWork;
extern u32 OS_GetConsoleType(void);

#define IRQ_STACK_END ((u32)gLinkerDtcm + 0x3F80)

/* Where each memory area ends when nothing is allocated yet. */
void *OS_GetInitArenaHi(int arena) {
    switch (arena) {
    case 0: /* main memory */
        return (void *)gLinkerMainMemoryEnd;
    case 2: /* extended main memory of development systems */
        if (!gOSArenaWork.useExtendedMemory || (OS_GetConsoleType() & 3) == 1) {
            return NULL;
        } else {
            return (void *)0x02700000;
        }
    case 3: /* ITCM */
        return (void *)0x02000000;
    case 4: /* DTCM: up to the system stack */
    {
        u32 irqStackLo = IRQ_STACK_END - (u32)gLinkerIrqStackSize;
        u32 sysStackLo;
        if (!(s32)gLinkerSystemStackSize) {
            sysStackLo = (u32)gLinkerDtcm;
            if (sysStackLo < (u32)gLinkerDtcmDataEnd) {
                sysStackLo = (u32)gLinkerDtcmDataEnd;
            }
        } else if ((s32)gLinkerSystemStackSize < 0) {
            sysStackLo = (u32)gLinkerDtcmDataEnd - (s32)gLinkerSystemStackSize;
        } else {
            sysStackLo = irqStackLo - (s32)gLinkerSystemStackSize;
        }
        return (void *)sysStackLo;
    }
    case 5: /* shared area */
        return (void *)gLinkerSharedAreaEnd;
    case 6: /* shared work RAM */
        return (void *)gLinkerArm9WorkRamEnd;
    default:
        return NULL;
    }
}
