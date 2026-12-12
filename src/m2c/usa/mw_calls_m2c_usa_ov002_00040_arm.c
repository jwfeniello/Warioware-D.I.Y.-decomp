/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OnPreviewDoneActivateEntry ov002_021e494c_usa_m2c
#define RefreshRecordMenuActions ov002_021e2e2c_usa_m2c
#define InitEntryDetailPanel ov002_021e3adc_usa_m2c
#define ActivateButtonAndPlaySound target_02037bd4
#define ActivateSelectedMenuEntry target_021e49c0
#define SetEntryDetailPanelCallback target_021e5e4c
#define ShowMenuEntryControl target_021e647c
#define RefreshEntryActionVisibility target_021ea33c
#define SortMenuEntriesByScore target_021eb5e4
#define UpdatePreviewWorker target_0202c054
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


 ActivateButtonAndPlaySound();
 ActivateSelectedMenuEntry();
 SetEntryDetailPanelCallback();
 ShowMenuEntryControl();
 RefreshEntryActionVisibility();
 SortMenuEntriesByScore();
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021a5d24;
extern s32 target_021a2c04;
s32 UpdatePreviewWorker();

void OnPreviewDoneActivateEntry(M2C_UNK arg0, void *arg1) {
    if (UpdatePreviewWorker(&target_021a2d24, &target_021a5d24) == 0) {
        return;
    }
    ActivateSelectedMenuEntry(arg0, arg1);
}

void RefreshRecordMenuActions(void *arg0) {
    u32 temp_r1;

    if (((u32) (M2C_FIELD(arg0, u8 *, 0x18148) << 0x18) >> 0x1F) != 0) {
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x2DC48) = (s32) M2C_FIELD(arg0, s32 *, 0x21AB8);
    temp_r1 = (u32) (M2C_FIELD(arg0, u8 *, 0x2DC52) << 0x1C) >> 0x1F;
    if (temp_r1 != 0) {
        RefreshEntryActionVisibility(arg0, temp_r1);
    }
    if (target_021a2c04 != 0) {
        return;
    }
    SortMenuEntriesByScore(arg0, target_021a2c04, M2C_FIELD(arg0, s32 *, 0x21B08));
}

void InitEntryDetailPanel(void *arg0, M2C_UNK arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, 0, 1, 0);
    SetEntryDetailPanelCallback(arg0, 0);
    ShowMenuEntryControl(arg0, 2, 0);
    M2C_FIELD(arg0, s32 *, 0x2DC7C) = 0x2000;
}

