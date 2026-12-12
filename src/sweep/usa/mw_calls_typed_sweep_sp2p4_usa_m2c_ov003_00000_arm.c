/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMenuListScene_021de4e0 ov003_021de4e0_usa_m2c_sweep_sp2p4_byte
#define DrawCalendarMessages ov003_021df3c0_usa_m2c_sweep_sp2p4_byte
#define SetMenuMessageTextExpanded target_02043ae4
#define GetMessageString target_0200c3cc
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructArrayElements target_020b5f70
#define ConstructWidgetList_02011758 target_02011758
#define DestructWidget_02012898 target_02012898
#define ConstructResourceHandle target_0200138c
#define ConstructListControl target_02011f90
#define ConstructSceneBaseControls target_02035084
#define ConstructSceneTextWidget target_02045d24
#define ShowSoundSubPanel target_021dfc1c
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
 ConstructMenuControlBaseB();
 ConstructListControl();
 ConstructSceneBaseControls();
 SetMenuMessageTextExpanded();
 ConstructSceneTextWidget();
 ConstructArrayElements();
extern M2C_UNK ConstructWidgetList_02011758;
extern M2C_UNK DestructWidget_02012898;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021dfa6c;
extern M2C_UNK target_021dfbbc;
extern M2C_UNK ShowSoundSubPanel;
extern M2C_UNK target_021dfc8c;
extern s32 target_021a2cbc;
s32 GetMessageString();

void * ConstructMenuListScene_021de4e0(void *arg0) {
    ConstructResourceHandle(((void *)arg0) + 0x4C68);
    ConstructSceneBaseControls(arg0, &target_021dfa6c);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021dfbbc;
    M2C_FIELD(arg0, M2C_UNK **, 0x4C68) = &target_021dfc8c;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &ShowSoundSubPanel;
    ConstructMenuControlBaseB(((void *)arg0) + 0x24D8);
    ConstructArrayElements(((void *)arg0) + 0x25B0, 9, 0x170, &ConstructWidgetList_02011758, &DestructWidget_02012898);
    ConstructMenuControlBaseB(((void *)arg0) + 0x32A0);
    ConstructArrayElements(((void *)arg0) + 0x3378, 0xE, 0x170, &ConstructWidgetList_02011758, &DestructWidget_02012898);
    ConstructListControl(((void *)arg0) + 0x4798);
    ConstructSceneTextWidget(((void *)arg0) + 0x4874);
    M2C_FIELD(arg0, s32 *, 0x24C8) = 0;
    M2C_FIELD(arg0, s32 *, 0x24CC) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x24D4) = 0;
    M2C_FIELD(arg0, s8 *, 0x4C64) = 1;
    return arg0;
}

void DrawCalendarMessages(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x4C64) == 0) {
        switch (target_021a2cbc) {
        case 0:
            SetMenuMessageTextExpanded(((void *)arg0) + 0x23E8, GetMessageString(&target_021a2760, 0x220003));
            return;
        case 1:
            SetMenuMessageTextExpanded(((void *)arg0) + 0x23E8, GetMessageString(&target_021a2760, 0x220004));
            return;
        case 2:
            SetMenuMessageTextExpanded(((void *)arg0) + 0x23E8, GetMessageString(&target_021a2760, 0x220005));
            return;
        }
    } else {
        switch (target_021a2cbc) {
        case 0:
            SetMenuMessageTextExpanded(((void *)arg0) + 0x23E8, GetMessageString(&target_021a2760, 0x220001));
            return;
        case 1:
            SetMenuMessageTextExpanded(((void *)arg0) + 0x23E8, GetMessageString(&target_021a2760, 0x220002));
            return;
        case 2:
            SetMenuMessageTextExpanded(((void *)arg0) + 0x23E8, GetMessageString(&target_021a2760, 0x220006));
            return;
        }
    }
}

