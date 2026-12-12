/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructMicrogameScene_021e8474 ov021_021e8474_usa_ghidra
#define DestroyArray target_020b6020
#define DestructImageBufferC target_02008c44
#define DestructWidget_02012898 target_02012898
#define FreeHeapLocked target_0200274c
#define DestructImageBuffer target_01ff81fc
#define DestroySoundHandle target_02005b70
#define DestructMicrogameRuntimeSceneBase target_021deef0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;
extern s32 DestroySoundHandle();
extern s32 DestructWidget_02012898();
extern s32 DestructMicrogameRuntimeSceneBase();
extern u8 target_021ed894[];
extern u8 target_021ede50[];
extern u8 target_021edeb0[];
extern u8 target_021edfb0[];
extern void * DestructImageBuffer();
extern void * DestructImageBufferC();
extern void FreeHeapLocked();
extern void DestroyArray();

undefined * DestructMicrogameScene_021e8474(undefined *arg0)

{
  *(undefined4 *)arg0 = ((u32)target_021ede50);
  *(undefined4 *)(arg0 + 0x461b0) = ((u32)target_021edfb0);
  *(undefined4 *)(arg0 + 0x38) = ((u32)target_021edeb0);
  if (*(int *)(arg0 + 0x422ec) != 0) {
    FreeHeapLocked(*(int *)(arg0 + 0x422ec));
    *(undefined4 *)(arg0 + 0x422ec) = 0;
  }
  if (*(int *)(arg0 + 0x422f0) != 0) {
    FreeHeapLocked(*(int *)(arg0 + 0x422f0));
    *(undefined4 *)(arg0 + 0x422f0) = 0;
  }
  if (*(int *)(arg0 + 0x422fc) != 0) {
    FreeHeapLocked(*(int *)(arg0 + 0x422fc));
    *(undefined4 *)(arg0 + 0x422fc) = 0;
  }
  if (*(int *)(arg0 + 0x42300) != 0) {
    FreeHeapLocked(*(int *)(arg0 + 0x42300));
    *(undefined4 *)(arg0 + 0x42300) = 0;
  }
  if (*(int *)(arg0 + 0x4230c) != 0) {
    FreeHeapLocked(*(int *)(arg0 + 0x4230c));
    *(undefined4 *)(arg0 + 0x4230c) = 0;
  }
  if (*(int *)(arg0 + 0x42310) != 0) {
    FreeHeapLocked(*(int *)(arg0 + 0x42310));
    *(undefined4 *)(arg0 + 0x42310) = 0;
  }
  if (*(int *)(arg0 + 0x4231c) != 0) {
    FreeHeapLocked(*(int *)(arg0 + 0x4231c));
    *(undefined4 *)(arg0 + 0x4231c) = 0;
  }
  if (*(int *)(arg0 + 0x42320) != 0) {
    FreeHeapLocked(*(int *)(arg0 + 0x42320));
    *(undefined4 *)(arg0 + 0x42320) = 0;
  }
  DestructWidget_02012898((int)(arg0 + 0x4602c));
  DestroyArray((int)(arg0 + 0x450d8),10,0x170,DestructWidget_02012898);
  DestructWidget_02012898((int)(arg0 + 0x44f68));
  DestroyArray((int)(arg0 + 0x44c88),2,0x170,DestructWidget_02012898);
  DestructWidget_02012898((int)(arg0 + 0x44b18));
  DestroyArray((int)(arg0 + 0x44108),7,0x170,DestructWidget_02012898);
  DestroyArray((int)(arg0 + 0x43b48),4,0x170,DestructWidget_02012898);
  DestroyArray((int)(arg0 + 0x43588),4,0x170,DestructWidget_02012898);
  DestroyArray((int)(arg0 + 0x43138),3,0x170,DestructWidget_02012898);
  DestroyArray((int)(arg0 + 0x42898),6,0x170,DestructWidget_02012898);
  DestroySoundHandle((int)(arg0 + 0x42890));
  DestroyArray((int)(arg0 + 0x42854),3,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x427dc),6,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x42764),6,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x42714),4,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x4269c),6,0x14,DestructImageBufferC);
  DestructImageBufferC(arg0 + 0x42688);
  DestructImageBufferC(arg0 + 0x42674);
  DestroyArray((int)(arg0 + 0x42624),4,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x425d4),4,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x42584),4,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x42534),4,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x424bc),6,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x42444),6,0x14,DestructImageBufferC);
  DestructImageBufferC(arg0 + 0x42430);
  DestroyArray((int)(arg0 + 0x423f4),3,0x14,DestructImageBufferC);
  DestructImageBuffer(arg0 + 0x423cc);
  DestructImageBuffer(arg0 + 0x423a4);
  DestroyArray((int)(arg0 + 0x4232c),3,0x28,DestructImageBuffer);
  DestructMicrogameRuntimeSceneBase(arg0,((u32)target_021ed894));
  return arg0;
}

