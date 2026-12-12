/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SceneConstructor_021de508 ov028_021de508_usa_m2c_sweep_sp2p4_byte
#define SelectWidgetAndEnable ov028_021df380_usa_m2c_sweep_sp2p4_byte
#define UpdateTransferCountDisplay ov028_021df880_usa_m2c_sweep_sp2p4_byte
#define ConstructWidgetList_02011758 target_02011758
#define ConstructMenuControlBaseB target_0200feb4
#define SetControlVisibility target_0200ea20
#define DestructWidget_02012898 target_02012898
#define ConstructArrayElements target_020b5f70
#define ConstructSceneBase_021de4e0 target_021de4e0
#define ConstructImageBuffer target_01ff81c4
#define ConstructResourceHandle target_0200138c
#define InitSoundHandle target_02005b54
#define ConstructPaletteResource target_02007930
#define ConstructSceneControlBase target_02008c18
#define SetSpriteAnimationIndex target_0200aa2c
#define ConstructWidget_0200dcd0 target_0200dcd0
#define SetAnimationActive target_0200ee2c
#define ConstructListControl target_02011f90
#define InitWidgetArray target_0201683c
#define GetTransferContext_020263b8 target_020263b8
#define ConstructSceneBaseControls target_02035084
#define ActivateButtonAndPlaySound target_02037bd4
#define ResetSceneAndApplySprite target_021df3c4
#define HandleTouchButtonPress_Field53644 target_021dfaac
#define GetTransferContext_020263a8 target_020263a8
#define Transfer_GetWord31A4 target_0202645c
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
 ConstructResourceHandle();
 InitSoundHandle();
 ConstructPaletteResource();
 ConstructSceneControlBase();
 SetSpriteAnimationIndex();
 ConstructWidget_0200dcd0();
 SetControlVisibility();
 SetAnimationActive();
 ConstructMenuControlBaseB();
 ConstructWidgetList_02011758();
 ConstructListControl();
 DestructWidget_02012898();
 InitWidgetArray();
 GetTransferContext_020263b8();
 ConstructSceneBaseControls();
 ActivateButtonAndPlaySound();
 ConstructArrayElements();
 ConstructSceneBase_021de4e0();
 ResetSceneAndApplySprite();
extern M2C_UNK HandleTouchButtonPress_Field53644;
extern M2C_UNK target_021dfcb4;
extern M2C_UNK target_021dfd14;
extern M2C_UNK target_021dfd84;
s32 GetTransferContext_020263a8();
s32 Transfer_GetWord31A4();

void * SceneConstructor_021de508(void *arg0) {
    ConstructResourceHandle(((void *)arg0) + 0x326C);
    ConstructSceneBaseControls(arg0, &HandleTouchButtonPress_Field53644);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021dfcb4;
    M2C_FIELD(arg0, M2C_UNK **, 0x326C) = &target_021dfd84;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021dfd14;
    ConstructImageBuffer(((void *)arg0) + 0x24D8);
    ConstructSceneControlBase(((void *)arg0) + 0x2500);
    ConstructPaletteResource(((void *)arg0) + 0x2514);
    ConstructMenuControlBaseB(((void *)arg0) + 0x2520);
    ConstructArrayElements(((void *)arg0) + 0x25F8, 1, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x2768);
    ConstructArrayElements(((void *)arg0) + 0x2840, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructWidget_0200dcd0(((void *)arg0) + 0x2B20);
    ConstructWidgetList_02011758(((void *)arg0) + 0x2BE8);
    ConstructWidgetList_02011758(((void *)arg0) + 0x2D58);
    ConstructMenuControlBaseB(((void *)arg0) + 0x2EC8);
    ConstructSceneBase_021de4e0(((void *)arg0) + 0x2FA0);
    ConstructSceneBase_021de4e0(((void *)arg0) + 0x307C);
    ConstructListControl(((void *)arg0) + 0x3158);
    InitWidgetArray(((void *)arg0) + 0x3234);
    InitSoundHandle(((void *)arg0) + 0x3264);
    M2C_FIELD(arg0, s32 *, 0x24C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x24CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D4) = 0;
    M2C_FIELD(arg0, s32 *, 0x3240) = 0;
    M2C_FIELD(arg0, s32 *, 0x3260) = 0;
    M2C_FIELD(arg0, s32 *, 0x3244) = 0;
    M2C_FIELD(arg0, s32 *, 0x3248) = 0;
    M2C_FIELD(arg0, s32 *, 0x3254) = 0;
    return arg0;
}

void SelectWidgetAndEnable(void *arg0, M2C_UNK arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, 0, 1, 0);
    ResetSceneAndApplySprite(arg0, arg1);
    SetAnimationActive(((void *)arg0) + 0x2840, 0);
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) | 0x80);
}

void UpdateTransferCountDisplay(void *arg0) {
    if (GetTransferContext_020263a8() != 0) {
        GetTransferContext_020263b8();
        SetSpriteAnimationIndex(((void *)arg0) + 0x2E20, (s16) (0x11 - Transfer_GetWord31A4()));
        SetControlVisibility(((void *)arg0) + 0x2D58, 1);
        return;
    }
    SetControlVisibility(((void *)arg0) + 0x2D58, 0);
}

