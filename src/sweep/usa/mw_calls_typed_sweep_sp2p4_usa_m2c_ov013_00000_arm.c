/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMusicArrangeScene ov013_021de4e0_usa_m2c_sweep_sp2p4_natural
#define ConstructArrayElements target_020b5f70
#define ConstructWidgetList_02011758 target_02011758
#define ConstructMenuControlBaseB target_0200feb4
#define DestructWidget_02012898 target_02012898
#define InitSoundHandle target_02005b54
#define ConstructSceneControlBase target_02008c18
#define ConstructImageBuffer target_01ff81c4
#define ConstructResourceHandle target_0200138c
#define DestroySoundHandle target_02005b70
#define DestructImageBufferC target_02008c44
#define InitCallbackWidget target_02011bc0
#define ConstructListControl target_02011f90
#define ConstructFadeState target_020346c0
#define ConstructSceneBaseControls target_02035084
#define ConstructPromptSprite target_02039e10
#define ConstructSceneMenuControls target_0203a888
#define ConstructSceneTextWidget target_02045d24
#define InitPromptSprite target_02046ad8
#define ConstructDerivedObject target_02011b58
#define DestructWidget_020129c0 target_020129c0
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
 DestroySoundHandle();
 ConstructSceneControlBase();
 DestructImageBufferC();
 ConstructMenuControlBaseB();
 ConstructWidgetList_02011758();
 InitCallbackWidget();
 ConstructListControl();
 DestructWidget_02012898();
 ConstructFadeState();
 ConstructSceneBaseControls();
 ConstructPromptSprite();
 ConstructSceneMenuControls();
 ConstructSceneTextWidget();
 InitPromptSprite();
 ConstructArrayElements();
M2C_UNK ConstructDerivedObject();
M2C_UNK DestructWidget_020129c0();
extern M2C_UNK target_021e358c;
extern M2C_UNK target_021e3878;
extern M2C_UNK target_021e38d8;
extern M2C_UNK target_021e3948;

void * ConstructMusicArrangeScene(void *arg0) {
    ConstructResourceHandle(arg0 + 0x1864C);
    ConstructSceneBaseControls(arg0, &target_021e358c);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e3878;
    M2C_FIELD(arg0, M2C_UNK **, 0x1864C) = &target_021e3948;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e38d8;
    ConstructImageBuffer(arg0 + 0x24D8);
    ConstructSceneControlBase(arg0 + 0x2500);
    ConstructSceneControlBase(arg0 + 0x2514);
    ConstructArrayElements(arg0 + 0x2528, 2, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(arg0 + 0x2550, 4, 8, InitSoundHandle, DestroySoundHandle);
    InitSoundHandle(arg0 + 0x2570);
    InitSoundHandle(arg0 + 0x2578);
    InitSoundHandle(arg0 + 0x2580);
    InitCallbackWidget(arg0 + 0x2588);
    ConstructArrayElements(arg0 + 0x2670, 2, 0x174, ConstructDerivedObject, DestructWidget_020129c0);
    ConstructMenuControlBaseB(arg0 + 0x2958);
    ConstructArrayElements(arg0 + 0x2A30, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x2FF0);
    ConstructArrayElements(arg0 + 0x30C8, 0x1B, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x5798);
    ConstructArrayElements(arg0 + 0x5870, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x5B50);
    ConstructArrayElements(arg0 + 0x5C28, 1, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x5D98);
    ConstructArrayElements(arg0 + 0x5E70, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x6150);
    ConstructArrayElements(arg0 + 0x6228, 1, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x6398);
    ConstructArrayElements(arg0 + 0x6470, 8, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x6FF0);
    ConstructArrayElements(arg0 + 0x70C8, 6, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x7968);
    ConstructArrayElements(arg0 + 0x7A40, 0x34, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructPromptSprite(arg0 + 0xC500);
    ConstructListControl(arg0 + 0xC690);
    ConstructWidgetList_02011758(arg0 + 0xC76C);
    ConstructSceneTextWidget(arg0 + 0xC8DC);
    InitPromptSprite(arg0 + 0xCCCC);
    ConstructSceneMenuControls(arg0 + 0xCFD8);
    ConstructFadeState(arg0 + 0x1862C);
    M2C_FIELD(arg0, s32 *, 0x24C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x24CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D4) = 0;
    M2C_FIELD(arg0, s32 *, 0x18624) = 0;
    M2C_FIELD(arg0, s8 *, 0x18628) = 0;
    return arg0;
}

