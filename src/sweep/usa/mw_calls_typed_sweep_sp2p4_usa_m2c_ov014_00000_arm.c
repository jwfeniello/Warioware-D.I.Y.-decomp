/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructOverlay14Scene ov014_021de4e0_usa_m2c_sweep_sp2p4_byte
#define ShowIndexedSpriteFrame_021dfd2c ov014_021dfd2c_usa_m2c_sweep_sp2p4_byte
#define ConstructArrayElements target_020b5f70
#define ConstructWidgetList_02011758 target_02011758
#define ConstructMenuControlBaseB target_0200feb4
#define DestructWidget_02012898 target_02012898
#define ConstructSceneControlBase target_02008c18
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define ConstructResourceHandle target_0200138c
#define DestructImageBufferC target_02008c44
#define SetSpriteAnimationIndex target_0200aa2c
#define InitCallbackWidget target_02011bc0
#define ConstructListControl target_02011f90
#define InitWidgetArray target_0201683c
#define ConstructSceneBaseControls target_02035084
#define ConstructPromptSprite target_02039e10
#define ConstructSceneMenuControls target_0203a888
#define ConstructSceneTextWidget target_02045d24
#define InitPromptSprite target_02046ad8
#define ConstructDerivedObject target_02011b58
#define DestructWidget_020129c0 target_020129c0
#define SetEditorPanelInputDisabled target_021e31d0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 ConstructImageBuffer();
 DestructImageBuffer();
 ConstructResourceHandle();
 ConstructSceneControlBase();
 DestructImageBufferC();
 SetSpriteAnimationIndex();
 ConstructMenuControlBaseB();
 ConstructWidgetList_02011758();
 InitCallbackWidget();
 ConstructListControl();
 DestructWidget_02012898();
 InitWidgetArray();
 ConstructSceneBaseControls();
 ConstructPromptSprite();
 ConstructSceneMenuControls();
 ConstructSceneTextWidget();
 InitPromptSprite();
 ConstructArrayElements();
M2C_UNK ConstructDerivedObject();
M2C_UNK DestructWidget_020129c0();
extern M2C_UNK target_021e2dc4;
extern M2C_UNK target_021e3170;
extern M2C_UNK SetEditorPanelInputDisabled;
extern M2C_UNK target_021e3240;
extern s32 target_021a2c18;

void * ConstructOverlay14Scene(void *arg0) {
    ConstructResourceHandle(((void *)arg0) + 0x1296C);
    ConstructSceneBaseControls(arg0, &target_021e2dc4);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e3170;
    M2C_FIELD(arg0, M2C_UNK **, 0x1296C) = &target_021e3240;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &SetEditorPanelInputDisabled;
    ConstructImageBuffer(((void *)arg0) + 0x24D8);
    ConstructImageBuffer(((void *)arg0) + 0x2500);
    ConstructArrayElements(((void *)arg0) + 0x2528, 4, 0x28, ConstructImageBuffer, DestructImageBuffer);
    ConstructSceneControlBase(((void *)arg0) + 0x25C8);
    ConstructArrayElements(((void *)arg0) + 0x25DC, 2, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructSceneControlBase(((void *)arg0) + 0x2604);
    ConstructSceneControlBase(((void *)arg0) + 0x2618);
    InitCallbackWidget(((void *)arg0) + 0x262C);
    ConstructArrayElements(((void *)arg0) + 0x2714, 2, 0x174, ConstructDerivedObject, DestructWidget_020129c0);
    ConstructMenuControlBaseB(((void *)arg0) + 0x29FC);
    ConstructArrayElements(((void *)arg0) + 0x2AD4, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x3094);
    ConstructArrayElements(((void *)arg0) + 0x316C, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x344C);
    ConstructArrayElements(((void *)arg0) + 0x3524, 3, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x3974);
    ConstructArrayElements(((void *)arg0) + 0x3A4C, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x3D2C);
    ConstructArrayElements(((void *)arg0) + 0x3E04, 9, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x4AF4);
    ConstructArrayElements(((void *)arg0) + 0x4BCC, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x4EAC);
    ConstructArrayElements(((void *)arg0) + 0x4F84, 0xB, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x5F54);
    ConstructArrayElements(((void *)arg0) + 0x602C, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x65EC);
    ConstructArrayElements(((void *)arg0) + 0x66C4, 1, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructPromptSprite(((void *)arg0) + 0x6834);
    ConstructListControl(((void *)arg0) + 0x69C4);
    ConstructWidgetList_02011758(((void *)arg0) + 0x6AA0);
    ConstructSceneTextWidget(((void *)arg0) + 0x6C10);
    InitPromptSprite(((void *)arg0) + 0x7000);
    InitWidgetArray(((void *)arg0) + 0x730C);
    ConstructSceneMenuControls(((void *)arg0) + 0x7318);
    M2C_FIELD(arg0, s32 *, 0x24C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x24CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D4) = 0;
    M2C_FIELD(arg0, s32 *, 0x12964) = -1;
    M2C_FIELD(arg0, s32 *, 0x12968) = 0;
    return arg0;
}

void ShowIndexedSpriteFrame_021dfd2c(void *arg0) {
    if (target_021a2c18 != 0) {
        SetSpriteAnimationIndex(((void *)arg0) + 0x678C, (s16) (target_021a2c18 + 0x4B));
    }
    M2C_FIELD(arg0, u8 *, 0x66F0) = (u8) ((M2C_FIELD(arg0, u8 *, 0x66F0) & ~1) | 1);
}

