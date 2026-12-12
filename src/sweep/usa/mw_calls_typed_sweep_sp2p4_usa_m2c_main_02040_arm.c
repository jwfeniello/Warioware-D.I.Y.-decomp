/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructScriptScene main_0204d474_usa_m2c_sweep_sp2p4_byte
#define ConstructWidgetList_02011758 target_02011758
#define ConstructArrayElements target_020b5f70
#define ConstructResourceHandle target_0200138c
#define ConstructSceneControlBase target_02008c18
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructListControl target_02011f90
#define ConstructSceneBaseControls target_02035084
#define ConstructPromptSprite target_02039e10
#define ConstructSceneTextWidget target_02045d24
#define InitPromptSprite target_02046ad8
#define ConstructObjectArray3 target_0204f474
#define DestructWidget_02012898 target_02012898
#define DoNothing_0204d470 target_0204d470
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
 ConstructSceneControlBase();
 ConstructMenuControlBaseB();
 ConstructWidgetList_02011758();
 ConstructListControl();
 ConstructSceneBaseControls();
 ConstructPromptSprite();
 ConstructSceneTextWidget();
 InitPromptSprite();
 ConstructArrayElements();
M2C_UNK ConstructObjectArray3();
extern M2C_UNK target_020c295c;
extern M2C_UNK target_020c2afc;
extern M2C_UNK target_020c2b5c;
extern M2C_UNK target_020c2bcc;
void DestructWidget_02012898();
void DoNothing_0204d470();

void * ConstructScriptScene(void *arg0) {
    ConstructResourceHandle(((void *)arg0) + 0xCA54);
    ConstructSceneBaseControls(arg0, &target_020c295c);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_020c2afc;
    M2C_FIELD(arg0, M2C_UNK **, 0xCA54) = &target_020c2bcc;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_020c2b5c;
    ConstructSceneControlBase(((void *)arg0) + 0x24D8);
    ConstructMenuControlBaseB(((void *)arg0) + 0x24EC);
    ConstructArrayElements(((void *)arg0) + 0x25C4, 0x64, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructPromptSprite(((void *)arg0) + 0xB584);
    ConstructWidgetList_02011758(((void *)arg0) + 0xB714);
    ConstructSceneTextWidget(((void *)arg0) + 0xB884);
    ConstructListControl(((void *)arg0) + 0xBC74);
    InitPromptSprite(((void *)arg0) + 0xBD50);
    ConstructArrayElements(((void *)arg0) + 0xC060, 0x5B, 0x1C, ConstructObjectArray3, DoNothing_0204d470);
    M2C_FIELD(arg0, s32 *, 0x24C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x24CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D4) = 0;
    M2C_FIELD(arg0, s32 *, 0xC05C) = -1;
    return arg0;
}

