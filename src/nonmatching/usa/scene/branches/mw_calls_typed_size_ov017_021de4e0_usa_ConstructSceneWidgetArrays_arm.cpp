/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructSceneWidgetArrays ov017_021de4e0_usa_ConstructSceneWidgetArrays
#define ConstructArrayElements target_020b5f70
#define ConstructWidgetList_02011758 target_02011758
#define DestructWidget_02012898 target_02012898
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructSceneControlBase target_02008c18
#define ConstructImageBuffer target_01ff81c4
#define ConstructDerivedObject target_02011b58
#define InitCallbackWidget target_02011bc0
#define DestructWidget_020129c0 target_020129c0
#define ConstructMenuWidget target_02012a90
#define FreeImageBufferB target_02012b0c
#define InitSoundHandle target_02005b54
#define DestructWidgetList_02012908 target_02012908
#define InitWidgetArray target_0201683c
#define DestructImageBuffer target_01ff81fc
#define ConstructSceneBaseControls target_02035084
#define ConstructResourceHandle target_0200138c
#define ConstructWidget_0200dcd0 target_0200dcd0
#define ConstructListControl target_02011f90
#define ConstructSceneTextWidget target_02045d24
#define InitPromptSprite target_02046ad8
#define LoadGraphicsEditorBuffers target_021f605c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_02202c28[];
extern u8 target_02203358[];
extern u8 target_022033b8[];
extern u8 target_02203428[];
void ConstructSceneBaseControls(u8 *, u8 *);
void ConstructArrayElements(u8 *, int, int, void (*)(u8 *), void (*)(u8 *));
void ConstructImageBuffer(u8 *);
void DestructImageBuffer(u8 *);
void ConstructResourceHandle(u8 *);
void InitSoundHandle(u8 *);
void ConstructSceneControlBase(u8 *);
void ConstructWidget_0200dcd0(u8 *);
void ConstructMenuControlBaseB(u8 *);
void ConstructWidgetList_02011758(u8 *);
void ConstructDerivedObject(u8 *);
void InitCallbackWidget(u8 *);
void ConstructListControl(u8 *);
void DestructWidget_02012898(u8 *);
void DestructWidgetList_02012908(u8 *);
void DestructWidget_020129c0(u8 *);
void ConstructMenuWidget(u8 *);
void FreeImageBufferB(u8 *);
void InitWidgetArray(u8 *);
void ConstructSceneTextWidget(u8 *);
void InitPromptSprite(u8 *);
void LoadGraphicsEditorBuffers(u8 *);
}

extern "C" u8 *ConstructSceneWidgetArrays(u8 *s) {
  u8 *temp_r5, *var_r5, *var_r6;
  ConstructResourceHandle(s + 0x23E5C);
  ConstructSceneBaseControls(s, target_02202c28);
  *(u8 **)(s + 0) = target_02203358;
  *(u8 **)(s + 0x23E5C) = target_02203428;
  *(u8 **)(s + 0x38) = target_022033b8;
  ConstructImageBuffer(s + 0x2524);
  ConstructImageBuffer(s + 0x254C);
  ConstructImageBuffer(s + 0x2574);
  ConstructImageBuffer(s + 0x259C);
  ConstructImageBuffer(s + 0x25C4);
  ConstructImageBuffer(s + 0x25EC);
  ConstructImageBuffer(s + 0x2614);
  ConstructImageBuffer(s + 0x263C);
  ConstructArrayElements((s + 0x2664), 0xE, 0x28, ConstructImageBuffer, DestructImageBuffer);
  ConstructArrayElements((s + 0x2894), 0xB, 0x28, ConstructImageBuffer, DestructImageBuffer);
  ConstructSceneControlBase(s + 0x2A4C);
  ConstructSceneControlBase(s + 0x2A60);
  ConstructSceneControlBase(s + 0x2A74);
  ConstructSceneControlBase(s + 0x2A88);
  ConstructSceneControlBase(s + 0x2A9C);
  ConstructSceneControlBase(s + 0x2AB0);
  ConstructSceneControlBase(s + 0x2AC4);
  ConstructSceneControlBase(s + 0x2AD8);
  ConstructSceneControlBase(s + 0x2AEC);
  ConstructSceneControlBase(s + 0x2B00);
  ConstructSceneControlBase(s + 0x2B14);
  ConstructSceneControlBase(s + 0x2B28);
  ConstructSceneControlBase(s + 0x2B3C);
  ConstructSceneControlBase(s + 0x2B50);
  InitSoundHandle(s + 0x2B64);
  InitSoundHandle(s + 0x2B6C);
  InitSoundHandle(s + 0x2B74);
  InitSoundHandle(s + 0x2B7C);
  InitSoundHandle(s + 0x2B84);
  InitCallbackWidget(s + 0x2B8C);
  ConstructArrayElements((s + 0x2C74), 0xA, 0x174, ConstructDerivedObject, DestructWidget_020129c0);
  InitCallbackWidget(s + 0x3AFC);
  ConstructArrayElements((s + 0x3BE4), 9, 0x174, ConstructDerivedObject, DestructWidget_020129c0);
  InitCallbackWidget(s + 0x48F8);
  ConstructArrayElements((s + 0x49E0), 5, 0x174, ConstructDerivedObject, DestructWidget_020129c0);
  InitCallbackWidget(s + 0x5124);
  ConstructArrayElements((s + 0x520C), 5, 0x174, ConstructDerivedObject, DestructWidget_020129c0);
  InitCallbackWidget(s + 0x5950);
  ConstructArrayElements((s + 0x5A38), 2, 0x174, ConstructDerivedObject, DestructWidget_020129c0);
  InitCallbackWidget(s + 0x5D20);
  ConstructArrayElements((s + 0x5E08), 5, 0x174, ConstructDerivedObject, DestructWidget_020129c0);
  InitCallbackWidget(s + 0x654C);
  ConstructArrayElements((s + 0x6634), 0xE, 0x174, ConstructDerivedObject, DestructWidget_020129c0);
  ConstructWidgetList_02011758(s + 0x7A8C);
  InitCallbackWidget(s + 0x7BFC);
  ConstructArrayElements((s + 0x7CE4), 0xB, 0x174, ConstructDerivedObject, DestructWidget_020129c0);
  ConstructWidgetList_02011758(s + 0x8CE0);
  ConstructMenuControlBaseB(s + 0x8E50);
  ConstructArrayElements((s + 0x8F28), 0x20, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(s + 0xBD28);
  ConstructArrayElements((s + 0xBE00), 0x12, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(s + 0xD7E0);
  ConstructArrayElements((s + 0xD8B8), 9, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(s + 0xE5A8);
  ConstructArrayElements((s + 0xE680), 6, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(s + 0xEF20);
  ConstructArrayElements((s + 0xEFF8), 4, 0xD8, ConstructMenuControlBaseB, DestructWidgetList_02012908);
  ConstructArrayElements((s + 0xF358), 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructArrayElements((s + 0xF918), 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructArrayElements((s + 0xFED8), 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructArrayElements((s + 0x10498), 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructArrayElements((s + 0x10A58), 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructWidgetList_02011758(s + 0x11018);
  ConstructWidgetList_02011758(s + 0x11188);
  ConstructWidgetList_02011758(s + 0x112F8);
  ConstructWidgetList_02011758(s + 0x11468);
  ConstructMenuControlBaseB(s + 0x115D8);
  ConstructArrayElements((s + 0x116B0), 3, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(s + 0x11B00);
  ConstructArrayElements((s + 0x11BD8), 0xF, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(s + 0x13168);
  ConstructArrayElements((s + 0x13240), 9, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(s + 0x13F30);
  ConstructArrayElements((s + 0x14008), 7, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(s + 0x14A18);
  ConstructArrayElements((s + 0x14AF0), 0x25, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructMenuControlBaseB(s + 0x18020);
  ConstructArrayElements((s + 0x180F8), 4, 0xD8, ConstructMenuControlBaseB, DestructWidgetList_02012908);
  ConstructArrayElements((s + 0x18458), 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructArrayElements((s + 0x18A18), 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructArrayElements((s + 0x18FD8), 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructArrayElements((s + 0x19598), 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructWidgetList_02011758(s + 0x19B58);
  ConstructMenuControlBaseB(s + 0x19CC8);
  ConstructArrayElements((s + 0x19DA0), 4, 0xD8, ConstructMenuControlBaseB, DestructWidgetList_02012908);
  ConstructArrayElements((s + 0x1A100), 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructArrayElements((s + 0x1A6C0), 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructArrayElements((s + 0x1AC80), 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructArrayElements((s + 0x1B240), 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
  ConstructWidgetList_02011758(s + 0x1B800);
  ConstructWidget_0200dcd0(s + 0x1B970);
  ConstructSceneTextWidget(s + 0x1BA38);
  ConstructListControl(s + 0x1BE28);
  ConstructWidgetList_02011758(s + 0x1BF04);
  InitPromptSprite(s + 0x1C074);
  ConstructWidgetList_02011758(s + 0x1C380);
  ConstructWidgetList_02011758(s + 0x1C4F0);
  ConstructWidgetList_02011758(s + 0x1C660);
  ConstructWidgetList_02011758(s + 0x1C7D0);
  ConstructWidgetList_02011758(s + 0x1C940);
  ConstructArrayElements((s + 0x1CAB0), 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
  var_r5 = s + 0x1CDD4;
  var_r6 = s + 0x1CE04;
  do {
    InitWidgetArray(var_r5);
    var_r5 += 0xC;
  } while (var_r5 < var_r6);
  temp_r5 = s + 0x1CE34;
  do {
    InitWidgetArray(var_r6);
    var_r6 += 0xC;
  } while (var_r6 < temp_r5);
  InitWidgetArray(temp_r5);
  ConstructArrayElements((s + 0x1CE40), 8, 0x80, ConstructMenuWidget, FreeImageBufferB);
  ConstructArrayElements((s + 0x1D240), 4, 0x80, ConstructMenuWidget, FreeImageBufferB);
  ConstructArrayElements((s + 0x1D440), 4, 0x80, ConstructMenuWidget, FreeImageBufferB);
  ConstructMenuWidget(s + 0x1D640);
  ConstructArrayElements((s + 0x1D6C0), 4, 0x80, ConstructMenuWidget, FreeImageBufferB);
  ConstructMenuWidget(s + 0x1D8C0);
  ConstructArrayElements((s + 0x1D940), 4, 0x80, ConstructMenuWidget, FreeImageBufferB);
  ConstructArrayElements((s + 0x1DB40), 4, 0x80, ConstructMenuWidget, FreeImageBufferB);
  *(int *)(s + 0x24C8) = 0;
  *(int *)(s + 0x24CC) = 0;
  *(int *)(s + 0x24D0) = 0;
  *(int *)(s + 0x24D4) = 0;
  *(int *)(s + 0x24D8) = 0;
  *(int *)(s + 0x24DC) = 0;
  *(int *)(s + 0x24E0) = 0;
  *(int *)(s + 0x24E4) = 0;
  *(int *)(s + 0x24E8) = 0;
  *(int *)(s + 0x24EC) = 0;
  *(int *)(s + 0x24F0) = 0;
  *(int *)(s + 0x24F4) = 0;
  *(int *)(s + 0x24F8) = 0;
  *(int *)(s + 0x24FC) = 0;
  *(int *)(s + 0x2500) = 0;
  *(int *)(s + 0x251C) = 0;
  *(int *)(s + 0x2520) = 0;
  *(int *)(s + 0x1CD90) = 0;
  *(int *)(s + 0x1CD94) = 0;
  *(short *)(s + 0x1CD98) = 0;
  *(short *)(s + 0x1CD9A) = 0;
  *(u8 *)(s + 0x1CD9C) = 0;
  *(u8 *)(s + 0x1CD9D) = 0;
  *(u8 *)(s + 0x1CD9E) = 0;
  *(u8 *)(s + 0x1CD9F) = 0;
  *(u8 *)(s + 0x1CDA0) = 1;
  *(u8 *)(s + 0x1CDA1) = 0;
  *(u8 *)(s + 0x1CDA2) = 0;
  *(u8 *)(s + 0x1CDA3) = 0;
  *(u8 *)(s + 0x1CDA4) = 0;
  *(u8 *)(s + 0x1CDA5) = 0;
  *(u8 *)(s + 0x1CDA6) = 0;
  *(u8 *)(s + 0x1CDA7) = 0;
  *(u8 *)(s + 0x1CDA8) = 0;
  *(u8 *)(s + 0x1CDA9) = 0;
  *(u8 *)(s + 0x1CDAA) = 0;
  *(u8 *)(s + 0x1CDAB) = 0;
  *(int *)(s + 0x1CDAC) = 0;
  *(int *)(s + 0x1CDB0) = 0;
  *(int *)(s + 0x1CDB4) = 0;
  *(int *)(s + 0x1CDB8) = 0;
  *(int *)(s + 0x1CDBC) = 0;
  *(int *)(s + 0x1CDC0) = 0;
  *(u8 *)(s + 0x1CDC4) = 0;
  *(int *)(s + 0x1CDC8) = 0;
  *(u8 *)(s + 0x1CDCC) = 0;
  *(u8 *)(s + 0x1CDCD) = 0;
  *(u8 *)(s + 0x1CDCE) = 0;
  *(u8 *)(s + 0x1CDCF) = 0;
  *(int *)(s + 0x1CDD0) = -1;
  *(int *)(s + 0x1DD40) = 0;
  *(int *)(s + 0x1DD44) = 0;
  *(int *)(s + 0x1DD48) = 0;
  *(int *)(s + 0x1DD4C) = 0x60;
  *(int *)(s + 0x1DD50) = 0x40;
  *(int *)(s + 0x1DD54) = 0xC0;
  *(int *)(s + 0x1DD58) = 0x80;
  *(int *)(s + 0x1DD64) = *(int *)(s + 0x1DD4C);
  *(int *)(s + 0x1DD68) = *(int *)(s + 0x1DD50);
  *(int *)(s + 0x1DD5C) = *(int *)(s + 0x1DD54);
  *(int *)(s + 0x1DD60) = *(int *)(s + 0x1DD58);
  *(int *)(s + 0x1DD6C) = *(int *)(s + 0x1DD4C);
  *(int *)(s + 0x1DD70) = *(int *)(s + 0x1DD50);
  *(int *)(s + 0x1DD74) = 0;
  *(int *)(s + 0x1DD78) = 0;
  *(int *)(s + 0x1DD7C) = 0;
  *(int *)(s + 0x1DD80) = 0;
  *(int *)(s + 0x1DD84) = 1;
  *(int *)(s + 0x1DD88) = 1;
  *(int *)(s + 0x1DD8C) = 1;
  *(int *)(s + 0x1DD90) = 0x10;
  *(int *)(s + 0x1DD94) = 1;
  *(int *)(s + 0x1DD98) = (*(int *)(s + 0x1DD84) << 0xC);
  *(int *)(s + 0x1DD9C) = 0;
  *(int *)(s + 0x1DDA0) = 0;
  *(int *)(s + 0x1DDA4) = 0;
  *(int *)(s + 0x1DDA8) = 0;
  *(int *)(s + 0x1DDAC) = 0;
  *(int *)(s + 0x1DDB0) = 0;
  *(int *)(s + 0x1DDB4) = 0;
  *(int *)(s + 0x1DDB8) = 0;
  *(int *)(s + 0x1DDBC) = 0;
  *(int *)(s + 0x1DDC0) = 0;
  *(int *)(s + 0x1DDC4) = 0;
  *(int *)(s + 0x1DDC8) = 0;
  *(int *)(s + 0x1DDCC) = 0;
  *(int *)(s + 0x1DDD0) = 0;
  *(int *)(s + 0x1DDD4) = 0;
  *(int *)(s + 0x1DDD8) = 0;
  *(int *)(s + 0x1DDDC) = 0;
  *(int *)(s + 0x1DDE0) = 0;
  *(int *)(s + 0x1DDE4) = 0;
  *(int *)(s + 0x1DDE8) = 0;
  *(u8 *)(s + 0x1DDEC) = 0;
  *(int *)(s + 0x1DDF0) = 0;
  *(int *)(s + 0x1DDF4) = 0;
  *(int *)(s + 0x1DDF8) = 0;
  *(u8 *)(s + 0x1DDFC) = 0;
  *(int *)(s + 0x1DE00) = 0;
  *(int *)(s + 0x1DE04) = 0;
  *(short *)(s + 0x1DE08) = 0;
  *(int *)(s + 0x1DE0C) = 0;
  *(int *)(s + 0x1DE10) = 0;
  *(int *)(s + 0x1DE14) = 0;
  *(u8 *)(s + 0x1DE18) = 0;
  *(int *)(s + 0x1DE1C) = 0;
  *(short *)(s + 0x1DE20) = 0;
  *(int *)(s + 0x1DE24) = 0;
  *(int *)(s + 0x1DE28) = 0;
  *(u8 *)(s + 0x1DE2C) = 0;
  *(int *)(s + 0x1DE30) = 0;
  *(int *)(s + 0x1DE34) = 0;
  *(int *)(s + 0x1DE38) = 0;
  *(u8 *)(s + 0x1DE3C) = 1;
  *(int *)(s + 0x1DE40) = 0;
  *(int *)(s + 0x1DE44) = 0;
  *(int *)(s + 0x1DE48) = 0;
  *(int *)(s + 0x1DE4C) = 0;
  *(short *)(s + 0x1DE50) = 0;
  *(short *)(s + 0x1DE52) = 0;
  *(u8 *)(s + 0x23E54) = 0;
  *(u8 *)(s + 0x23E55) = 0;
  *(u8 *)(s + 0x23E56) = 0;
  *(int *)(s + 0x23E58) = 0;
  LoadGraphicsEditorBuffers(s);
  return s;
}