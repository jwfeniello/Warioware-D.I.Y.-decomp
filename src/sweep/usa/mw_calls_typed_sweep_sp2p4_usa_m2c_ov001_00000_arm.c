/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructOverlay01Scene ov001_021de4e0_usa_m2c_sweep_sp2p4_byte
#define ConstructArrayElements target_020b5f70
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructWidgetList_02011758 target_02011758
#define DestructWidget_02012898 target_02012898
#define ConstructSceneControlBase target_02008c18
#define InitSoundHandle target_02005b54
#define ConstructResourceHandle target_0200138c
#define DestructImageBufferC target_02008c44
#define ConstructListControl target_02011f90
#define ConstructSceneBaseControls target_02035084
#define InitPromptSprite target_02046ad8
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define ReleaseTransferSceneResources target_021e0aa8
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
 InitSoundHandle();
 ConstructSceneControlBase();
 DestructImageBufferC();
 ConstructMenuControlBaseB();
 ConstructListControl();
 ConstructSceneBaseControls();
 InitPromptSprite();
 ConstructArrayElements();
M2C_UNK ConstructImageBuffer();
M2C_UNK DestructImageBuffer();
M2C_UNK ConstructWidgetList_02011758();
M2C_UNK DestructWidget_02012898();
extern M2C_UNK target_021e0690;
extern M2C_UNK ReleaseTransferSceneResources;
extern M2C_UNK target_021e0b08;
extern M2C_UNK target_021e0b78;

void * ConstructOverlay01Scene(void *arg0) {
    ConstructResourceHandle(((void *)arg0) + 0x44A4);
    ConstructSceneBaseControls(arg0, &target_021e0690);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &ReleaseTransferSceneResources;
    M2C_FIELD(arg0, M2C_UNK **, 0x44A4) = &target_021e0b78;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e0b08;
    ConstructArrayElements(((void *)arg0) + 0x24D8, 5, 0x28, ConstructImageBuffer, DestructImageBuffer);
    ConstructArrayElements(((void *)arg0) + 0x25A0, 5, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructSceneControlBase(((void *)arg0) + 0x2604);
    ConstructSceneControlBase(((void *)arg0) + 0x2618);
    InitSoundHandle(((void *)arg0) + 0x262C);
    InitSoundHandle(((void *)arg0) + 0x2634);
    ConstructMenuControlBaseB(((void *)arg0) + 0x263C);
    ConstructArrayElements(((void *)arg0) + 0x2714, 0xB, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x36E4);
    ConstructArrayElements(((void *)arg0) + 0x37BC, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x3A9C);
    ConstructArrayElements(((void *)arg0) + 0x3B74, 2, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x3E54);
    ConstructArrayElements(((void *)arg0) + 0x3F2C, 1, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructListControl(((void *)arg0) + 0x409C);
    InitPromptSprite(((void *)arg0) + 0x4178);
    M2C_FIELD(arg0, s32 *, 0x24C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x24CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D4) = 0;
    M2C_FIELD(arg0, s8 *, 0x4484) = 0;
    M2C_FIELD(arg0, s32 *, 0x4488) = 0;
    M2C_FIELD(arg0, s32 *, 0x448C) = 0x13E0;
    M2C_FIELD(arg0, s32 *, 0x4490) = 0x1000;
    M2C_FIELD(arg0, s32 *, 0x4498) = -1;
    M2C_FIELD(arg0, s32 *, 0x449C) = 0;
    M2C_FIELD(arg0, s32 *, 0x44A0) = 0x20;
    return arg0;
}

