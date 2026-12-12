/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeletingDestructMicrogameScene_021e8998 ov024_021e8998_usa_deleting
#define DestructWidget_02012898 target_02012898
#define DestroyArray target_020b6020
#define DestructImageBufferC target_02008c44
#define FreeHeapLocked target_0200274c
#define DestructImageBuffer target_01ff81fc
#define DestructControlWithVirtualCleanup target_02012838
#define DestroySoundHandle target_02005b70
#define DestructMicrogameRuntimeSceneBase target_021deef0
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;
extern M2C_UNK ** DestructControlWithVirtualCleanup();
extern s32 DestroySoundHandle();
extern s32 DestructWidget_02012898();
extern s32 DestructMicrogameRuntimeSceneBase();
extern u8 target_021f05ac[];
extern u8 target_021f149c[];
extern u8 target_021f14fc[];
extern u8 target_021f15fc[];
extern void * DestructImageBuffer();
extern void * DestructImageBufferC();
extern void FreeHeapLocked();
extern void DestroyArray();

extern void OperatorDelete_02002878(void *);
undefined * DeletingDestructMicrogameScene_021e8998(undefined *arg0)

{
  *(undefined4 *)arg0 = ((u32)target_021f149c);
  *(undefined4 *)(arg0 + 0x46308) = ((u32)target_021f15fc);
  *(undefined4 *)(arg0 + 0x38) = ((u32)target_021f14fc);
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
  DestroySoundHandle((int)(arg0 + 0x462fc));
  DestructWidget_02012898((int)(arg0 + 0x4618c));
  DestructWidget_02012898((int)(arg0 + 0x4601c));
  DestructWidget_02012898((int)(arg0 + 0x45eac));
  DestructWidget_02012898((int)(arg0 + 0x45d3c));
  DestructWidget_02012898((int)(arg0 + 0x45bcc));
  DestructControlWithVirtualCleanup(arg0 + 0x45ad8);
  DestructWidget_02012898((int)(arg0 + 0x45968));
  DestructWidget_02012898((int)(arg0 + 0x457f8));
  DestroyArray((int)(arg0 + 0x45518),2,0x170,DestructWidget_02012898);
  DestructWidget_02012898((int)(arg0 + 0x453a8));
  DestructWidget_02012898((int)(arg0 + 0x45238));
  DestroyArray((int)(arg0 + 0x44f58),2,0x170,DestructWidget_02012898);
  DestructWidget_02012898((int)(arg0 + 0x44de8));
  DestructWidget_02012898((int)(arg0 + 0x44c78));
  DestructWidget_02012898((int)(arg0 + 0x44b08));
  DestructWidget_02012898((int)(arg0 + 0x44998));
  DestroyArray((int)(arg0 + 0x44894),0xd,0x14,DestructImageBufferC);
  DestructImageBufferC(arg0 + 0x44880);
  DestroyArray((int)(arg0 + 0x44768),7,0x28,DestructImageBuffer);
  DestructWidget_02012898((int)(arg0 + 0x445d8));
  DestructWidget_02012898((int)(arg0 + 0x44468));
  DestroyArray((int)(arg0 + 0x44188),2,0x170,DestructWidget_02012898);
  DestructWidget_02012898((int)(arg0 + 0x44018));
  DestructWidget_02012898((int)(arg0 + 0x43ea8));
  DestroyArray((int)(arg0 + 0x438e8),4,0x170,DestructWidget_02012898);
  DestructWidget_02012898((int)(arg0 + 0x43778));
  DestructWidget_02012898((int)(arg0 + 0x43608));
  DestroyArray((int)(arg0 + 0x43328),2,0x170,DestructWidget_02012898);
  DestructWidget_02012898((int)(arg0 + 0x431b8));
  DestroyArray((int)(arg0 + 0x42d68),3,0x170,DestructWidget_02012898);
  DestructImageBufferC(arg0 + 0x42d54);
  DestructImageBufferC(arg0 + 0x42d40);
  DestroyArray((int)(arg0 + 0x42ca0),8,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x42c78),2,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x42bd8),8,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x42bb0),2,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x42afc),9,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x42a5c),8,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x42750),0x27,0x14,DestructImageBufferC);
  DestroyArray((int)(arg0 + 0x42354),0x33,0x14,DestructImageBufferC);
  DestructImageBuffer(arg0 + 0x4232c);
  DestructMicrogameRuntimeSceneBase(arg0,((u32)target_021f05ac));
  OperatorDelete_02002878(arg0);
    return arg0;
}
