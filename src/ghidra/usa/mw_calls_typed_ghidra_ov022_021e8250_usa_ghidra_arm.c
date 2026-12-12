/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SceneDestructor_021e8250 ov022_021e8250_usa_ghidra
#define DestructWidget_02012898 target_02012898
#define DestroyArray target_020b6020
#define FreeHeapLocked target_0200274c
#define DestructImageBuffer target_01ff81fc
#define DestructImageBufferC target_02008c44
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
extern u8 target_021ecf44[];
extern u8 target_021ed4c8[];
extern u8 target_021ed528[];
extern u8 target_021ed628[];
extern void * DestructImageBuffer();
extern void * DestructImageBufferC();
extern void FreeHeapLocked();
extern void DestroyArray();

undefined * SceneDestructor_021e8250(undefined *arg0)

{
  *(undefined4 *)arg0 = ((u32)target_021ed4c8);
  *(undefined4 *)(arg0 + 0x44450) = ((u32)target_021ed628);
  *(undefined4 *)(arg0 + 0x38) = ((u32)target_021ed528);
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
  DestructWidget_02012898((int)(arg0 + 0x442d8));
  DestructWidget_02012898((int)(arg0 + 0x44160));
  DestructWidget_02012898((int)(arg0 + 0x43ff0));
  DestroySoundHandle((int)(arg0 + 0x43fe8));
  DestructWidget_02012898((int)(arg0 + 0x43e74));
  DestructWidget_02012898((int)(arg0 + 0x43d04));
  DestroyArray((int)(arg0 + 0x43744),4,0x170,DestructWidget_02012898);
  DestroyArray((int)(arg0 + 0x43184),4,0x170,DestructWidget_02012898);
  DestroyArray((int)(arg0 + 0x42d34),3,0x170,DestructWidget_02012898);
  DestroyArray((int)(arg0 + 0x425c8),0x5f,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x424ec),0xb,0x14,DestructImageBufferC);
  DestructImageBuffer(arg0 + 0x424c4);
  DestroyArray((int)(arg0 + 0x4230c),0xb,0x28,DestructImageBuffer);
  DestructMicrogameRuntimeSceneBase(arg0,((u32)target_021ecf44));
  return arg0;
}

