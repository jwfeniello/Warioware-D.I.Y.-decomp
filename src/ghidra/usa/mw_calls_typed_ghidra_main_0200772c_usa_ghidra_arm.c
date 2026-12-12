/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AcquireFileLockWait main_0200772c_usa_ghidra
#define OS_IsThreadTerminated target_02093410
#define OS_Sleep target_020936b0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef int bool;
typedef unsigned char undefined;
extern s32 OS_IsThreadTerminated();
extern s32 OS_Sleep();

void AcquireFileLockWait(undefined *arg0)

{
  int iVar1;
  
  while ((arg0[0x10d1] != '\0' ||
         ((*(int *)(arg0 + 0x78) != 0 && (iVar1 = OS_IsThreadTerminated((int)(arg0 + 0xc)), iVar1 == 0)))))
  {
    OS_Sleep(5);
  }
  arg0[0x10d1] = 1;
  return;
}

