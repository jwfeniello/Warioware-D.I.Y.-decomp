/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SceneConstructor_021de508 ov000_021de508_usa_m2c_sweep_sp2p4_byte
#define ConstructArrayElements target_020b5f70
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructWidgetList_02011758 target_02011758
#define DestructWidget_02012898 target_02012898
#define ConstructMenuControl target_021de4e0
#define ConstructResourceHandle target_0200138c
#define ClearFiveWords target_02001c34
#define ConstructWidget_0200dcd0 target_0200dcd0
#define ConstructListControl target_02011f90
#define ConstructSceneBaseControls target_02035084
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define ConstructSceneControlBase target_02008c18
#define DestructImageBufferC target_02008c44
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
 ConstructResourceHandle();
 ClearFiveWords();
 ConstructWidget_0200dcd0();
 ConstructMenuControlBaseB();
 ConstructListControl();
 ConstructSceneBaseControls();
 ConstructArrayElements();
 ConstructMenuControl();
extern M2C_UNK ConstructImageBuffer;
extern M2C_UNK DestructImageBuffer;
extern M2C_UNK ConstructSceneControlBase;
extern M2C_UNK DestructImageBufferC;
extern M2C_UNK ConstructWidgetList_02011758;
extern M2C_UNK DestructWidget_02012898;
extern M2C_UNK target_021e2a34;
extern M2C_UNK target_021e3200;
extern M2C_UNK target_021e3260;
extern M2C_UNK target_021e32d0;

void * SceneConstructor_021de508(void *arg0) {
    ConstructResourceHandle(((void *)arg0) + 0x983C);
    ConstructSceneBaseControls(arg0, &target_021e2a34);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e3200;
    M2C_FIELD(arg0, M2C_UNK **, 0x983C) = &target_021e32d0;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e3260;
    ConstructArrayElements(((void *)arg0) + 0x24E8, 0x19, 0x28, &ConstructImageBuffer, &DestructImageBuffer);
    ConstructArrayElements(((void *)arg0) + 0x28D0, 0x27, 0x14, &ConstructSceneControlBase, &DestructImageBufferC);
    ConstructMenuControlBaseB(((void *)arg0) + 0x2BE8);
    ConstructArrayElements(((void *)arg0) + 0x2CC0, 0x24, 0x170, &ConstructWidgetList_02011758, &DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x6080);
    ConstructArrayElements(((void *)arg0) + 0x6158, 0x20, 0x170, &ConstructWidgetList_02011758, &DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x8F58);
    ConstructArrayElements(((void *)arg0) + 0x9030, 1, 0x170, &ConstructWidgetList_02011758, &DestructWidget_02012898);
    ConstructWidget_0200dcd0(((void *)arg0) + 0x91A0);
    ConstructListControl(((void *)arg0) + 0x9268);
    ConstructMenuControl(((void *)arg0) + 0x9644);
    ConstructMenuControl(((void *)arg0) + 0x9720);
    ClearFiveWords(((void *)arg0) + 0x97FC);
    M2C_FIELD(arg0, s32 *, 0x24C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x24CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D4) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D8) = 0;
    M2C_FIELD(arg0, s32 *, 0x24DC) = 0;
    M2C_FIELD(arg0, s32 *, 0x24E0) = 0;
    M2C_FIELD(arg0, s32 *, 0x24E4) = 0;
    M2C_FIELD(arg0, s32 *, 0x2BDC) = 0;
    return arg0;
}

