/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestroySceneResources_021debfc ov007_021debfc_usa_DestroySceneResources
#define DestroyArray target_020b6020
#define DestructWidget_02012898 target_02012898
#define DestructWidgetList_02012908 target_02012908
#define DestroySoundHandle target_02005b70
#define DestructImageBuffer target_01ff81fc
#define HandleCreationNameEntryPrompt target_021e545c
#define ShutdownSceneResources_021e009c target_021e009c
#define DestructSceneControlBaseMembers target_0203553c
#define OperatorDelete_02002878 target_02002878
#define DestructImageBufferC target_02008c44
#define DestroyMemberAt20 target_0200cd04
/* NAMES END */
typedef unsigned char u8;
struct Flags {
  unsigned char lo : 3, clear : 1, mid : 2, high : 2;
};
extern "C" {
extern u8 target_021e55d4[], target_021e56a4[], target_021e5634[],
    target_021a2b3c[], HandleCreationNameEntryPrompt[];
u8 *ShutdownSceneResources_021e009c(u8 *);
void DestructSceneControlBaseMembers(u8 *, u8 *), OperatorDelete_02002878(u8 *);
u8 *DestroyArray(u8 *, int, int, void (*)(u8 *));
void DestructImageBuffer(u8 *);
void DestroySoundHandle(u8 *);
void DestructImageBufferC(u8 *);
void DestroyMemberAt20(u8 *);
void DestructWidget_02012898(u8 *);
void DestructWidgetList_02012908(u8 *);
}

extern "C" u8 *DestroySceneResources_021debfc(u8 *s) {
  *(u8 **)s = target_021e55d4;
  *(u8 **)(s + 0x19054) = target_021e56a4;
  *(u8 **)(s + 0x38) = target_021e5634;
  ShutdownSceneResources_021e009c(s);
  target_021a2b3c[5] &= ~8;
  target_021a2b3c[5] |= 192;
  DestroyArray(s + 0x17418, 180, 40, DestructImageBuffer);
  DestroyArray(s + 0x157f8, 180, 40, DestructImageBuffer);
  DestroyArray(s + 0x13bd8, 180, 40, DestructImageBuffer);
  DestroyArray(s + 0x11fb8, 180, 40, DestructImageBuffer);
  DestroySoundHandle(s + 0xf358);
  DestroySoundHandle(s + 0xf350);
  DestroySoundHandle(s + 0xf348);
  DestroyArray(s + 0xf328, 4, 8, DestroySoundHandle);
  DestroySoundHandle(s + 0xf30c);
  DestroyMemberAt20(s + 0xf270);
  DestroyArray(s + 0xe9ac, 6, 368, DestructWidget_02012898);
  DestructWidgetList_02012908(s + 0xe8d4);
  DestroyArray(s + 0xcc14, 20, 368, DestructWidget_02012898);
  DestructWidgetList_02012908(s + 0xcb3c);
  DestroyArray(s + 0xb43c, 16, 368, DestructWidget_02012898);
  DestructWidgetList_02012908(s + 0xb364);
  DestroyArray(s + 0xb1f4, 1, 368, DestructWidget_02012898);
  DestructWidgetList_02012908(s + 0xb11c);
  DestroyArray(s + 0xae3c, 2, 368, DestructWidget_02012898);
  DestructWidgetList_02012908(s + 0xad64);
  DestroyArray(s + 0xaa84, 2, 368, DestructWidget_02012898);
  DestructWidgetList_02012908(s + 0xa9ac);
  DestroyArray(s + 0x51fc, 61, 368, DestructWidget_02012898);
  DestructWidgetList_02012908(s + 0x5124);
  DestroyArray(s + 0x3fe4, 12, 368, DestructWidget_02012898);
  DestructWidgetList_02012908(s + 0x3f0c);
  DestroyArray(s + 0x321c, 9, 368, DestructWidget_02012898);
  DestructWidgetList_02012908(s + 0x3144);
  DestroyArray(s + 0x25c4, 8, 368, DestructWidget_02012898);
  DestructWidgetList_02012908(s + 0x24ec);
  DestructImageBufferC(s + 0x24d8);
  DestructSceneControlBaseMembers(s, HandleCreationNameEntryPrompt);
  OperatorDelete_02002878(s);
  return s;
}