/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructOverlay26SceneDeleting ov026_021e8508_usa_deleting
#define DestructWidget_02012898 target_02012898
#define DestructImageBufferC target_02008c44
#define DestroyArray target_020b6020
#define FreeHeapLocked target_0200274c
#define DestroySoundHandle target_02005b70
#define DestructMicrogameRuntimeSceneBase target_021deef0
#define DestructImageBuffer target_01ff81fc
#define OperatorDelete_02002878 target_02002878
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
extern u8 target_021ed360[];
extern u8 target_021ed77c[];
extern u8 target_021ed7dc[];
extern u8 target_021ed8dc[];
extern void * DestructImageBuffer();
extern void * DestructImageBufferC();
extern void FreeHeapLocked();
extern void DestroyArray();

extern void OperatorDelete_02002878(void *);
int DestructOverlay26SceneDeleting(int arg0)

{
  *(undefined4 *)arg0 = ((u32)target_021ed77c);
  *(undefined4 *)(arg0 + 0x43e68) = ((u32)target_021ed8dc);
  *(undefined4 *)(arg0 + 0x38) = ((u32)target_021ed7dc);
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
  DestructWidget_02012898(arg0 + 0x43ce4);
  DestructWidget_02012898(arg0 + 0x43b74);
  DestructWidget_02012898(arg0 + 0x43a04);
  DestroyArray(arg0 + 0x43724,2,0x170,DestructWidget_02012898);
  DestroyArray(arg0 + 0x43444,2,0x170,DestructWidget_02012898);
  DestructWidget_02012898(arg0 + 0x432d4);
  DestructWidget_02012898(arg0 + 0x43164);
  DestructWidget_02012898(arg0 + 0x42ff4);
  DestroyArray(arg0 + 0x42a34,4,0x170,DestructWidget_02012898);
  DestroyArray(arg0 + 0x425e4,3,0x170,DestructWidget_02012898);
  DestroySoundHandle(arg0 + 0x425dc);
  DestructImageBufferC((undefined *)(arg0 + 0x425c8));
  DestructImageBufferC((undefined *)(arg0 + 0x425b4));
  DestructImageBufferC((undefined *)(arg0 + 0x425a0));
  DestructImageBufferC((undefined *)(arg0 + 0x4258c));
  DestroyArray(arg0 + 0x42474,0xe,0x14,DestructImageBufferC);
  DestroyArray(arg0 + 0x423c0,9,0x14,DestructImageBufferC);
  DestroyArray(arg0 + 0x42334,7,0x14,DestructImageBufferC);
  DestructImageBuffer((undefined *)(arg0 + 0x4230c));
  DestructMicrogameRuntimeSceneBase(arg0,((u32)target_021ed360));
  OperatorDelete_02002878(arg0);
    return arg0;
}
