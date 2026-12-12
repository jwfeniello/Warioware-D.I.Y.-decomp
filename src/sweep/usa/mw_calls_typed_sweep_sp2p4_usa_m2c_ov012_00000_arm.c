/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaySoundAndRefreshCreationMode ov012_021e1a78_usa_m2c_sweep_sp2p4_byte
#define SwitchCreationMode ov012_021e2a04_usa_m2c_sweep_sp2p4_byte
#define PlaySoundEffect target_02005ba4
#define LoadCreationObjectPreview target_021e7150
#define DrawCreationModeBackgrounds target_021e787c
#define SelectCreationModeTab target_021e7b80
#define RefreshCreationModeStatusDisplay target_021e7c8c
#define ShowCreationModeEntryControl target_021e8370
#define RefreshCreationPreviewWidgets target_021e8574
#define RefreshCreationModeScreen target_021e9884
#define UpdateCreationModeTabText target_021e9b10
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
 PlaySoundEffect();
 LoadCreationObjectPreview();
 DrawCreationModeBackgrounds();
 SelectCreationModeTab();
 RefreshCreationModeStatusDisplay();
 ShowCreationModeEntryControl();
 RefreshCreationPreviewWidgets();
 target_021e896c();
 RefreshCreationModeScreen();
 UpdateCreationModeTabText();
extern s32 target_021a2c98;
extern s32 target_021a2ca8;
extern s32 target_021a2cb0;

void PlaySoundAndRefreshCreationMode(void *arg0) {
    s16 temp_r2;

    PlaySoundEffect(((void *)arg0) + 0x285C, 0xD);
    temp_r2 = M2C_FIELD(arg0, s16 *, 0x296A);
    if (target_021a2cb0 == temp_r2) {
        return;
    }
    target_021a2cb0 = (s32) temp_r2;
    RefreshCreationModeScreen(arg0);
}

void SwitchCreationMode(void *arg0, void *arg1) {
    u8 temp_lr;

    if (target_021a2ca8 == M2C_FIELD(arg1, u8 *, 0xBC)) {
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x1E7FC) = (s32) target_021a2ca8;
    temp_lr = M2C_FIELD(arg1, u8 *, 0xBC);
    target_021a2ca8 = (s32) temp_lr;
    target_021a2c98 = temp_lr - 1;
    PlaySoundEffect(((void *)arg0) + 0x285C, 0xE);
    if (M2C_FIELD(arg0, s32 *, 0x1E800) == -1) {
        LoadCreationObjectPreview(arg0);
        DrawCreationModeBackgrounds(arg0);
        SelectCreationModeTab(arg0);
        RefreshCreationModeStatusDisplay(arg0);
        M2C_FIELD(arg0, s32 *, 0x1E814) = 1;
    }
    ShowCreationModeEntryControl(arg0, 0);
    target_021e896c(arg0, target_021a2ca8 - 1, 0);
    RefreshCreationPreviewWidgets(arg0);
    UpdateCreationModeTabText(arg0);
}

