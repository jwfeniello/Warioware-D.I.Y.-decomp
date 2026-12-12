/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestroyEditorSubResources main_02033344_usa_ghidra
#define DestroySoundHandle target_02005b70
#define ConstructResource target_0200794c
#define DestroyArray target_020b6020
#define FreeImageBufferB target_02012b0c
#define DestructWidgetParts_0203237c target_0203237c
#define FreeHeapLocked target_0200274c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;
extern M2C_UNK ** ConstructResource();
extern M2C_UNK ** FreeImageBufferB();
extern s32 DestroySoundHandle();
extern s32 DestructWidgetParts_0203237c();
extern u32 target_020c0ea0;
extern void FreeHeapLocked();
extern void DestroyArray();

undefined * DestroyEditorSubResources(undefined *arg0)

{
  *(undefined4 *)arg0 = ((u32)&target_020c0ea0);
  if (*(int *)(arg0 + 0x1178) != 0) {
    FreeHeapLocked(*(int *)(arg0 + 0x1178));
    *(undefined4 *)(arg0 + 0x1178) = 0;
  }
  FreeImageBufferB(arg0 + 0x10ec);
  DestroySoundHandle((int)(arg0 + 0x10d0));
  DestroySoundHandle((int)(arg0 + 0x10c8));
  DestroySoundHandle((int)(arg0 + 0x10c0));
  DestroySoundHandle((int)(arg0 + 0x10b8));
  DestroyArray((int)(arg0 + 0x1098),4,8,DestroySoundHandle);
  ConstructResource(arg0 + 0x108c);
  ConstructResource(arg0 + 0x1080);
  DestroyArray((int)(arg0 + 0x18),0xf,0x118,DestructWidgetParts_0203237c);
  return arg0;
}

