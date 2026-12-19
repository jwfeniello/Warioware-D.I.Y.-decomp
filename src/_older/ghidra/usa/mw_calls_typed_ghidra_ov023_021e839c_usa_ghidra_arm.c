/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructAshleyStage ov023_021e839c_usa_ghidra
#define DestructSprite target_02012898
#define __cxa_vec_cleanup target_020b6020
#define FreeHeapLocked target_0200274c
#define DestructTilemap target_02008c44
#define DestructImageBuffer target_01ff81fc
#define DestructSoundPlayer target_02005b70
#define DestructMicrogameRuntimeSceneBase target_021deef0
#define vtable_CGPAs_021f00e8 target_021f00e8
#define vtable_CGPAs target_021f0148
#define vtable_CGPAs_021f0248 target_021f0248
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;
extern s32 DestructSoundPlayer();
extern s32 DestructSprite();
extern s32 DestructMicrogameRuntimeSceneBase();
extern u8 target_021eee60[];
extern u8 vtable_CGPAs_021f00e8[];
extern u8 vtable_CGPAs[];
extern u8 vtable_CGPAs_021f0248[];
extern void * DestructImageBuffer();
extern void * DestructTilemap();
extern void FreeHeapLocked();
extern void __cxa_vec_cleanup();

undefined * DestructAshleyStage(undefined *arg0)

{
  *(undefined4 *)arg0 = ((u32)vtable_CGPAs_021f00e8);
  *(undefined4 *)(arg0 + 0x4606c) = ((u32)vtable_CGPAs_021f0248);
  *(undefined4 *)(arg0 + 0x38) = ((u32)vtable_CGPAs);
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
  DestructSoundPlayer((int)(arg0 + 0x46060));
  DestructSprite((int)(arg0 + 0x45ec0));
  DestructSprite((int)(arg0 + 0x45d50));
  DestructSprite((int)(arg0 + 0x45be0));
  DestructSprite((int)(arg0 + 0x45a70));
  DestructSprite((int)(arg0 + 0x45900));
  DestructSprite((int)(arg0 + 0x45790));
  DestructSprite((int)(arg0 + 0x45610));
  DestructSprite((int)(arg0 + 0x454a0));
  DestructSprite((int)(arg0 + 0x45330));
  DestructSprite((int)(arg0 + 0x451c0));
  DestructSprite((int)(arg0 + 0x45050));
  DestructSprite((int)(arg0 + 0x44e94));
  DestructSprite((int)(arg0 + 0x44d24));
  __cxa_vec_cleanup((int)(arg0 + 0x448d4),3,0x170,DestructSprite);
  __cxa_vec_cleanup((int)(arg0 + 0x44314),4,0x170,DestructSprite);
  __cxa_vec_cleanup((int)(arg0 + 0x43ec4),3,0x170,DestructSprite);
  DestructSprite((int)(arg0 + 0x43d54));
  __cxa_vec_cleanup((int)(arg0 + 0x43794),4,0x170,DestructSprite);
  __cxa_vec_cleanup((int)(arg0 + 0x43344),3,0x170,DestructSprite);
  __cxa_vec_cleanup((int)(arg0 + 0x432f4),4,0x14,DestructTilemap);
  __cxa_vec_cleanup((int)(arg0 + 0x4318c),0x12,0x14,DestructTilemap);
  __cxa_vec_cleanup((int)(arg0 + 0x42fd4),0x16,0x14,DestructTilemap);
  __cxa_vec_cleanup((int)(arg0 + 0x42d18),0x23,0x14,DestructTilemap);
  __cxa_vec_cleanup((int)(arg0 + 0x428f4),0x35,0x14,DestructTilemap);
  DestructImageBuffer(arg0 + 0x428cc);
  __cxa_vec_cleanup((int)(arg0 + 0x4232c),0x24,0x28,DestructImageBuffer);
  DestructMicrogameRuntimeSceneBase(arg0,((u32)target_021eee60));
  return arg0;
}

