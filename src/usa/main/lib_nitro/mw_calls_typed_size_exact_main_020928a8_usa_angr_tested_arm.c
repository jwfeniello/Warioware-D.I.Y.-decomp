/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OS_SetIrqStackChecker main_020928a8_usa_angr
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern char gLinkerDtcm[];
extern char gLinkerIrqStackSize[];

#define IRQ_STACK_END ((u32)gLinkerDtcm + 0x3F80)

/* Writes the marks at both ends of the interrupt stack by which an overflow
 * can be seen. */
void OS_SetIrqStackChecker(void) {
    *(u32 *)((u32)gLinkerDtcm + 0x3F7C) = 0xFDDB597D;
    *(u32 *)(IRQ_STACK_END - (u32)gLinkerIrqStackSize) = 0x7BF9DD5B;
}
