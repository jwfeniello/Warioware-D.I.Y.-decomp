/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AcquireDeviceLock main_02007780_usa_AcquireDeviceLock
#define OSi_ThreadInfo target_021d4680
#define GetField70 target_020936a8
#define OS_Sleep target_020936b0
#define LockCartridge target_02092b80
#define TryLockCartridge target_02092bb8
#define OS_IsThreadTerminated target_02093410
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
extern int OSi_ThreadInfo[];
unsigned GetField70(int);
void OS_Sleep(int), LockCartridge(u16);
int TryLockCartridge(u16), OS_IsThreadTerminated(u8 *);
}

extern "C" void AcquireDeviceLock(u8 *state) {
  if (GetField70(OSi_ThreadInfo[1]) <= 19) {
    while (TryLockCartridge((u16) * (int *)(state + 0x10cc)))
      OS_Sleep(5);
  } else
    LockCartridge((u16) * (int *)(state + 0x10cc));
}
