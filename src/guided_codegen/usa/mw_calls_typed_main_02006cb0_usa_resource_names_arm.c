/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitCartridgeDevice main_02006cb0_usa_resource_names
#define RetryCardOperation target_020076b4
#define AllocLowestFreeLockId target_02092c0c
#define ReadCardHeaderMemoryInfo target_02003110
#define AcquireDeviceLock target_02007780
#define UnlockCartridge target_02092b9c
#define ClearQuad_02093bcc target_02093bcc
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern int RetryCardOperation();
extern int AllocLowestFreeLockId();
extern int ReadCardHeaderMemoryInfo();
extern void AcquireDeviceLock();
extern void UnlockCartridge();
extern void ClearQuad_02093bcc();

void InitCartridgeDevice(int *a1)
{
  int v2;
  int v3;
  v2 = AllocLowestFreeLockId((int) a1);
  a1[1075] = v2;
  if (v2 != (-3))
  {
    AcquireDeviceLock(a1);
    v3 = ReadCardHeaderMemoryInfo();
    if(v3==0) *((u8 *)a1+0x10d0)=0; else *((u8 *)a1+0x10d0)=1;
    UnlockCartridge((unsigned short) a1[1075]);
    ClearQuad_02093bcc(a1 + 1077);
    RetryCardOperation(a1);
  }
}
