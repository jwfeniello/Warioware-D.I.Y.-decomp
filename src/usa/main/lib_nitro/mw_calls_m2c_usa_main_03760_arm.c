/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OSi_IrqDma0 main_020925b4_usa_m2c
#define OSi_IrqDma1 main_020925c4_usa_m2c
#define OSi_IrqDma2 main_020925d4_usa_m2c
#define OSi_IrqDma3 main_020925e4_usa_m2c
#define OSi_IrqTimer0 main_020925f4_usa_m2c
#define OSi_IrqTimer1 main_02092604_usa_m2c
#define OSi_IrqTimer2 main_02092614_usa_m2c
#define OSi_IrqTimer3 main_02092624_usa_m2c
#define OS_LockByWord main_020929f4_usa_m2c
#define OS_UnlockByWord main_02092a78_usa_m2c
#define OS_TryLockByWord main_02092af4_usa_m2c
#define OS_UnlockCartridge main_02092b04_usa_m2c
#define OS_TryLockCartridge main_02092b30_usa_m2c
#define OS_LockCard main_02092b80_usa_m2c
#define OS_UnlockCard main_02092b9c_usa_m2c
#define OS_TryLockCard main_02092bb8_usa_m2c
#define OSi_IrqCallback target_0209252c
#define OSi_DoUnlockByWord target_02092a04
#define OSi_DoTryLockByWord target_02092a88
#define OSi_AllocateCardBus target_02092bd4
#define OSi_DoLockByWord target_020929a8
#define OSi_AllocateCartridgeBus target_02092b50
#define OSi_FreeCartridgeBus target_02092b68
#define OSi_FreeCardBus target_02092bec
/* NAMES END */
#include "wwdiy/nitro_libs.h"

/* The build links calls inside this file by address, so they need a name of
 * their own. */
#define OS_LockByWord_call target_020929f4
#define OS_UnlockByWord_call target_02092a78
#define OS_TryLockByWord_call target_02092af4

/* Locks between the two CPUs, in shared memory. */
#define CARD_LOCK ((void *)0x027FFFE0)      /* slot 1, the DS card */
#define CARTRIDGE_LOCK ((void *)0x027FFFE8) /* slot 2, the Game Boy Advance slot */

extern void OSi_IrqCallback(int index);
extern int OSi_DoLockByWord(int lockId, void *lock, void (*control)(void), BOOL disableFiq);
extern int OSi_DoUnlockByWord(int lockId, void *lock, void (*control)(void), BOOL disableFiq);
extern int OSi_DoTryLockByWord(int lockId, void *lock, void (*control)(void), BOOL disableFiq);
extern void OSi_AllocateCartridgeBus(void);
extern void OSi_FreeCartridgeBus(void);
extern void OSi_AllocateCardBus(void);
extern void OSi_FreeCardBus(void);

int OS_LockByWord_call(u16 lockId, void *lock, void (*control)(void));
int OS_UnlockByWord_call(int lockId, void *lock, void (*control)(void));
int OS_TryLockByWord_call(u16 lockId, void *lock, void (*control)(void));

/* Interrupt handlers of the four DMA channels and the four timers: the first
 * eight entries of one callback table. */

void OSi_IrqDma0(void) {
    OSi_IrqCallback(0);
}

void OSi_IrqDma1(void) {
    OSi_IrqCallback(1);
}

void OSi_IrqDma2(void) {
    OSi_IrqCallback(2);
}

void OSi_IrqDma3(void) {
    OSi_IrqCallback(3);
}

void OSi_IrqTimer0(void) {
    OSi_IrqCallback(4);
}

void OSi_IrqTimer1(void) {
    OSi_IrqCallback(5);
}

void OSi_IrqTimer2(void) {
    OSi_IrqCallback(6);
}

void OSi_IrqTimer3(void) {
    OSi_IrqCallback(7);
}

/* Take, free or try to take a lock word for `lockId`. `control` runs with the
 * lock held, to give the memory bus to this CPU or back. */

int OS_LockByWord(u16 lockId, void *lock, void (*control)(void)) {
    return OSi_DoLockByWord(lockId, lock, control, FALSE);
}

int OS_UnlockByWord(int lockId, void *lock, void (*control)(void)) {
    return OSi_DoUnlockByWord(lockId, lock, control, FALSE);
}

int OS_TryLockByWord(u16 lockId, void *lock, void (*control)(void)) {
    return OSi_DoTryLockByWord(lockId, lock, control, FALSE);
}

/* Slot 2; these also keep the fast interrupts off. */

int OS_UnlockCartridge(int lockId) {
    return OSi_DoUnlockByWord(lockId, CARTRIDGE_LOCK, OSi_FreeCartridgeBus, TRUE);
}

int OS_TryLockCartridge(u16 lockId) {
    return OSi_DoTryLockByWord(lockId, CARTRIDGE_LOCK, OSi_AllocateCartridgeBus, TRUE);
}

/* Slot 1. */

int OS_LockCard(u16 lockId) {
    return OS_LockByWord_call(lockId, CARD_LOCK, OSi_AllocateCardBus);
}

int OS_UnlockCard(int lockId) {
    return OS_UnlockByWord_call(lockId, CARD_LOCK, OSi_FreeCardBus);
}

int OS_TryLockCard(u16 lockId) {
    return OS_TryLockByWord_call(lockId, CARD_LOCK, OSi_AllocateCardBus);
}
