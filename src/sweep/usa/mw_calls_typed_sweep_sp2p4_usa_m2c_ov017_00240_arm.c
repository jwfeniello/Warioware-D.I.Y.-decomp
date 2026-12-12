/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructGraphicsEditorScene_021f669c ov017_021f669c_usa_m2c_sweep_sp2p4_byte
#define ConstructWidgetList_02011758 target_02011758
#define ConstructArrayElements target_020b5f70
#define DestructWidget_02012898 target_02012898
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructSceneControlBase target_02008c18
#define ConstructImageBuffer target_01ff81c4
#define InitSoundHandle target_02005b54
#define DestructWidgetList_02012908 target_02012908
#define DestructImageBuffer target_01ff81fc
#define ConstructResourceHandle target_0200138c
#define ConstructListControl target_02011f90
#define InitWidgetArray target_0201683c
#define ConstructSceneBaseControls target_02035084
#define ConstructSceneMenuControls target_0203a888
#define ConstructSceneTextWidget target_02045d24
#define InitPromptSprite target_02046ad8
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
 InitSoundHandle();
 ConstructSceneControlBase();
 ConstructMenuControlBaseB();
 ConstructWidgetList_02011758();
 ConstructListControl();
 DestructWidget_02012898();
 DestructWidgetList_02012908();
 InitWidgetArray();
 ConstructSceneBaseControls();
 ConstructSceneMenuControls();
 ConstructSceneTextWidget();
 InitPromptSprite();
 ConstructArrayElements();
extern M2C_UNK target_02205888;
extern M2C_UNK target_022059f8;
extern M2C_UNK target_02205a58;
extern M2C_UNK target_02205ac8;
extern s32 target_021a2ba4;

void * ConstructGraphicsEditorScene_021f669c(void *arg0) {
    ConstructResourceHandle(((void *)arg0) + 0x1B230);
    ConstructSceneBaseControls(arg0, &target_02205888);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_022059f8;
    M2C_FIELD(arg0, M2C_UNK **, 0x1B230) = &target_02205ac8;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_02205a58;
    ConstructImageBuffer(((void *)arg0) + 0x24D8);
    ConstructArrayElements(((void *)arg0) + 0x2500, 4, 0x28, ConstructImageBuffer, DestructImageBuffer);
    ConstructImageBuffer(((void *)arg0) + 0x25A0);
    ConstructImageBuffer(((void *)arg0) + 0x25C8);
    ConstructSceneControlBase(((void *)arg0) + 0x25F0);
    ConstructSceneControlBase(((void *)arg0) + 0x2604);
    ConstructSceneControlBase(((void *)arg0) + 0x2618);
    ConstructSceneControlBase(((void *)arg0) + 0x262C);
    ConstructSceneControlBase(((void *)arg0) + 0x2640);
    ConstructSceneControlBase(((void *)arg0) + 0x2654);
    InitSoundHandle(((void *)arg0) + 0x2668);
    InitSoundHandle(((void *)arg0) + 0x2670);
    ConstructMenuControlBaseB(((void *)arg0) + 0x2678);
    ConstructArrayElements(((void *)arg0) + 0x2750, 0xA, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x35B0);
    ConstructArrayElements(((void *)arg0) + 0x3688, 0x22, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x6768);
    ConstructArrayElements(((void *)arg0) + 0x6840, 0x10, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x7F40);
    ConstructArrayElements(((void *)arg0) + 0x8018, 7, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x8A28);
    ConstructArrayElements(((void *)arg0) + 0x8B00, 3, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x8F50);
    ConstructArrayElements(((void *)arg0) + 0x9028, 6, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x98C8);
    ConstructArrayElements(((void *)arg0) + 0x99A0, 1, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x9B10);
    ConstructArrayElements(((void *)arg0) + 0x9BE8, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x9EC8);
    ConstructArrayElements(((void *)arg0) + 0x9FA0, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0xA280);
    ConstructArrayElements(((void *)arg0) + 0xA358, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0xA918);
    ConstructArrayElements(((void *)arg0) + 0xA9F0, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0xAFB0);
    ConstructArrayElements(((void *)arg0) + 0xB088, 4, 0xD8, ConstructMenuControlBaseB, DestructWidgetList_02012908);
    ConstructArrayElements(((void *)arg0) + 0xB3E8, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructWidgetList_02011758(((void *)arg0) + 0xB9A8);
    ConstructWidgetList_02011758(((void *)arg0) + 0xBB18);
    ConstructArrayElements(((void *)arg0) + 0xBC88, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructWidgetList_02011758(((void *)arg0) + 0xC248);
    ConstructMenuControlBaseB(((void *)arg0) + 0xC3B8);
    ConstructArrayElements(((void *)arg0) + 0xC490, 4, 0xD8, ConstructMenuControlBaseB, DestructWidgetList_02012908);
    ConstructArrayElements(((void *)arg0) + 0xC7F0, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(((void *)arg0) + 0xCDB0, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(((void *)arg0) + 0xD370, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(((void *)arg0) + 0xD930, 0x10, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0xF030);
    ConstructArrayElements(((void *)arg0) + 0xF108, 1, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructWidgetList_02011758(((void *)arg0) + 0xF278);
    ConstructSceneTextWidget(((void *)arg0) + 0xF3E8);
    ConstructListControl(((void *)arg0) + 0xF7D8);
    InitPromptSprite(((void *)arg0) + 0xF8B4);
    ConstructSceneMenuControls(((void *)arg0) + 0xFBD8);
    InitWidgetArray(((void *)arg0) + 0x1B224);
    M2C_FIELD(arg0, s32 *, 0x24C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x24CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D4) = 0;
    M2C_FIELD(arg0, s8 *, 0xFBC0) = 0;
    M2C_FIELD(arg0, s32 *, 0xFBC4) = -1;
    M2C_FIELD(arg0, s8 *, 0xFBC8) = 1;
    M2C_FIELD(arg0, s32 *, 0xFBCC) = 1;
    target_021a2ba4 = 0;
    M2C_FIELD(arg0, s32 *, 0xFBD0) = 0;
    M2C_FIELD(arg0, s32 *, 0xFBD4) = 0;
    return arg0;
}

