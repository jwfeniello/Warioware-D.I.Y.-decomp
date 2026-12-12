/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestroyResourceObject main_02033400_usa_ghidra_stack
#define DestroySoundHandle target_02005b70
#define ConstructResource target_0200794c
#define DestroyArray target_020b6020
#define FreeImageBufferB target_02012b0c
#define DestructWidgetParts_0203237c target_0203237c
#define FreeHeapLocked target_0200274c
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;
extern M2C_UNK ** ConstructResource();
extern M2C_UNK ** FreeImageBufferB();
extern s32 DestroySoundHandle();
extern s32 DestructWidgetParts_0203237c();
extern u8 target_020c0ea0[];
extern void FreeHeapLocked();
extern void OperatorDelete_02002878();
extern void DestroyArray();

undefined * DestroyResourceObject(undefined *arg0)

{
  *(undefined4 *)arg0 = ((u32)target_020c0ea0);
  if (*(int *)(arg0 + 0x1178) != 0) {
    FreeHeapLocked();
    *(undefined4 *)(arg0 + 0x1178) = 0;
  }
  FreeImageBufferB(arg0 + 0x10ec);
  DestroySoundHandle(arg0 + 0x10d0);
  DestroySoundHandle(arg0 + 0x10c8);
  DestroySoundHandle(arg0 + 0x10c0);
  DestroySoundHandle(arg0 + 0x10b8);
  DestroyArray(arg0 + 0x1098,4,8,DestroySoundHandle);
  ConstructResource(arg0 + 0x108c);
  ConstructResource(arg0 + 0x1080);
  DestroyArray(arg0 + 0x18,0xf,0x118,DestructWidgetParts_0203237c);
  OperatorDelete_02002878(arg0);
  return arg0;
}

