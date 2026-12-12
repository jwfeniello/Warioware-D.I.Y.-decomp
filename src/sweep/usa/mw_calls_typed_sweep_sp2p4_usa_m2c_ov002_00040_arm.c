/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleMenuSlotZoomButton ov002_021e3768_usa_m2c_sweep_sp2p4_byte
#define SaveSelectedEntryAndRefresh ov002_021e3ea4_usa_m2c_sweep_sp2p4_byte
#define SaveMenuAndClearTileCell ov002_021e45d8_usa_m2c_sweep_sp2p4_byte
#define SetControlVisibility target_0200ea20
#define ActivateButtonAndPlaySound target_02037bd4
#define SaveData target_020401b0
#define ShowMenuEntryControl target_021e647c
#define PlaySoundEffect target_02005ba4
#define SetEntryAnimation target_02011960
#define ClearTileCellAndUpdate target_02028b6c
#define AnimateMenuSlotTransition target_021e59cc
#define SetSelectedEntryPanelCallback target_021e5c04
#define RefreshMenuSlotVisibility target_021e72a0
#define ConfigureRecordMenuActions target_021e97e8
#define StartMenuZoom target_021eb2c8
#define SetBgLayersVisibility_021ecc44 target_021ecc44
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
 SetControlVisibility();
 SetEntryAnimation();
 ClearTileCellAndUpdate();
 ActivateButtonAndPlaySound();
 SaveData();
 AnimateMenuSlotTransition();
 SetSelectedEntryPanelCallback();
 ShowMenuEntryControl();
 RefreshMenuSlotVisibility();
 ConfigureRecordMenuActions();
 StartMenuZoom();
 SetBgLayersVisibility_021ecc44();
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021cad24;
extern s32 target_021a2be0;
extern s32 target_021a2c04;
extern s32 target_021a2c7c;
extern s32 target_021a2cc4;
extern u8 target_021a2b68;

void HandleMenuSlotZoomButton(void *arg0, M2C_UNK arg1) {
    M2C_FIELD(arg0, u8 *, 0x2DC52) = (u8) (M2C_FIELD(arg0, u8 *, 0x2DC52) | 4);
    M2C_FIELD(arg0, u8 *, 0x2DC53) = (u8) (M2C_FIELD(arg0, u8 *, 0x2DC53) & ~2);
    SetEntryAnimation(((void *)arg0) + 0x10104, 0U, 0U);
    SetControlVisibility(((void *)arg0) + 0x4C54, 0);
    SetControlVisibility(((void *)arg0) + 0x642C, 0);
    AnimateMenuSlotTransition(arg0, 0);
    ShowMenuEntryControl(arg0, target_021a2be0 + 5, 0);
    StartMenuZoom(arg0, 0x2000, 0x1000, 3);
    ActivateButtonAndPlaySound(arg0, arg1, 0, 1, 0);
}

void SaveSelectedEntryAndRefresh(void *arg0, M2C_UNK arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, 0, 1, 0);
    SetSelectedEntryPanelCallback(arg0, 0);
    ShowMenuEntryControl(arg0, 2, 0);
    SaveData(((void *)arg0) + 0x18128);
    M2C_FIELD(arg0, u8 *, 0x18148) = (u8) (M2C_FIELD(arg0, u8 *, 0x18148) | 0x80);
    M2C_FIELD(arg0, s32 *, 0x2DC7C) = 0x2000;
    M2C_FIELD(arg0, s8 *, 0x2EA1C) = 0;
    SetBgLayersVisibility_021ecc44(arg0, 0x10);
    if (target_021a2b68 != 0) {
        M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
    }
}

void SaveMenuAndClearTileCell(void *arg0) {
    target_021a2cc4 = 0;
    target_021a2c7c = M2C_FIELD(arg0, s32 *, 0x21AB4);
    ClearTileCellAndUpdate(M2C_FIELD(arg0, s32 *, 0x21B08), target_021a2c04, M2C_FIELD(arg0, s32 *, 0x21AB8));
    SaveData(((void *)arg0) + 0x18128);
    M2C_FIELD(&target_021cad24, s8 *, 0xB08) = 1;
    RefreshMenuSlotVisibility(arg0, 1, 0, 1);
    ConfigureRecordMenuActions(arg0, 0, 0U);
    PlaySoundEffect(((void *)arg0) + 0x120, 0x24);
}

