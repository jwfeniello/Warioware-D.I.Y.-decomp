/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructSongArrangementScene ov018_021ec4d4_usa_m2c_abi_sweep_sp2p4_natural
#define ConstructWidgetList_02011758 target_02011758
#define ConstructArrayElements target_020b5f70
#define ConstructMenuControlBaseB target_0200feb4
#define DestructWidget_02012898 target_02012898
#define ConstructSceneControlBase target_02008c18
#define InitSoundHandle target_02005b54
#define ConstructImageBuffer target_01ff81c4
#define ConstructResourceHandle target_0200138c
#define DestroySoundHandle target_02005b70
#define ConstructListControl target_02011f90
#define ConstructFadeState target_020346c0
#define ConstructSceneBaseControls target_02035084
#define ConstructSceneTextWidget target_02045d24
#define InitPromptSprite target_02046ad8
#define ConstructSoundMenuControl_021de6f0 target_021de6f0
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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
M2C_UNK ConstructImageBuffer();
M2C_UNK ConstructResourceHandle();
M2C_UNK InitSoundHandle();
M2C_UNK DestroySoundHandle();
M2C_UNK ConstructSceneControlBase();
M2C_UNK ConstructMenuControlBaseB();
M2C_UNK ConstructWidgetList_02011758();
M2C_UNK ConstructListControl();
M2C_UNK DestructWidget_02012898();
M2C_UNK ConstructFadeState();
M2C_UNK ConstructSceneBaseControls();
M2C_UNK ConstructSceneTextWidget();
M2C_UNK InitPromptSprite();
M2C_UNK ConstructArrayElements();
M2C_UNK ConstructSoundMenuControl_021de6f0();
extern M2C_UNK *target_021a2c20;
extern M2C_UNK target_0220a600;
extern M2C_UNK target_0220aa30;
extern M2C_UNK target_0220aa90;
extern M2C_UNK target_0220ab00;
extern u8 *target_021a2c1c;

void * ConstructSongArrangementScene(void *arg0) {
    ConstructResourceHandle(arg0 + 0x2245C);
    ConstructSceneBaseControls(arg0, &target_0220a600);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_0220aa30;
    M2C_FIELD(arg0, M2C_UNK **, 0x2245C) = &target_0220ab00;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_0220aa90;
    ConstructImageBuffer(arg0 + 0x24D8);
    ConstructSceneControlBase(arg0 + 0x2500);
    ConstructSceneControlBase(arg0 + 0x2514);
    ConstructSceneControlBase(arg0 + 0x2528);
    ConstructSceneControlBase(arg0 + 0x253C);
    ConstructSceneControlBase(arg0 + 0x2550);
    ConstructSceneControlBase(arg0 + 0x2564);
    ConstructArrayElements(arg0 + 0x2578, 4, 8, InitSoundHandle, DestroySoundHandle);
    InitSoundHandle(arg0 + 0x2598);
    InitSoundHandle(arg0 + 0x25A0);
    ConstructSoundMenuControl_021de6f0(arg0 + 0x25A8);
    ConstructMenuControlBaseB(arg0 + 0xA834);
    ConstructArrayElements(arg0 + 0xA90C, 4, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0xAECC);
    ConstructArrayElements(arg0 + 0xAFA4, 6, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0xB844);
    ConstructArrayElements(arg0 + 0xB91C, 3, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0xBD6C);
    ConstructArrayElements(arg0 + 0xBE44, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0xC124);
    ConstructArrayElements(arg0 + 0xC1FC, 3, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0xC64C);
    ConstructArrayElements(arg0 + 0xC724, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0xCA04);
    ConstructArrayElements(arg0 + 0xCADC, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0xCDBC);
    ConstructArrayElements(arg0 + 0xCE94, 0x10, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0xE594);
    ConstructArrayElements(arg0 + 0xE66C, 0x34, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x1312C);
    ConstructArrayElements(arg0 + 0x13204, 0x3B, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x186D4);
    ConstructArrayElements(arg0 + 0x187AC, 6, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x1904C);
    ConstructArrayElements(arg0 + 0x19124, 0xD, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x1A3D4);
    ConstructArrayElements(arg0 + 0x1A4AC, 8, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(arg0 + 0x1B02C);
    ConstructArrayElements(arg0 + 0x1B104, 8, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructListControl(arg0 + 0x1BC84);
    ConstructWidgetList_02011758(arg0 + 0x1BD60);
    ConstructSceneTextWidget(arg0 + 0x1BED0);
    InitPromptSprite(arg0 + 0x1C2C0);
    ConstructFadeState(arg0 + 0x1C5E4);
    M2C_FIELD(arg0, s32 *, 0x24C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x24CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D4) = 0;
    target_021a2c20 = NULL;
    target_021a2c1c = NULL;
    M2C_FIELD(arg0, s32 *, 0x1C5CC) = 0;
    M2C_FIELD(arg0, s8 *, 0x1C5D0) = 0;
    M2C_FIELD(arg0, s8 *, 0x1C5D1) = 0;
    M2C_FIELD(arg0, s8 *, 0x1C5D2) = 1;
    M2C_FIELD(arg0, s8 *, 0x1C5D3) = 0;
    M2C_FIELD(arg0, s8 *, 0x209E8) = 0;
    M2C_FIELD(arg0, s8 *, 0x209E9) = 0;
    M2C_FIELD(arg0, s32 *, 0x209EC) = 0;
    M2C_FIELD(arg0, s32 *, 0x209F0) = 0;
    M2C_FIELD(arg0, s32 *, 0x209F4) = 0;
    M2C_FIELD(arg0, s32 *, 0x209F8) = 3;
    M2C_FIELD(arg0, s32 *, 0x209FC) = 2;
    M2C_FIELD(arg0, s8 *, 0x2244B) = 0;
    M2C_FIELD(arg0, s8 *, 0x22455) = 1;
    M2C_FIELD(arg0, s8 *, 0x22456) = 0;
    M2C_FIELD(arg0, s8 *, 0x22457) = 0;
    M2C_FIELD(arg0, s8 *, 0x22458) = 1;
    M2C_FIELD(arg0, s8 *, 0x22459) = 0;
    return arg0;
}

