/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowMenuEntryDetailPanel ov002_021e96a8_usa_point_update
#define SetEntryDetailPanelCallback target_021e5e4c
#define SetControlVisibility target_0200ea20
#define RestartControlAnimation target_0200f274
#define ResetMenuPanelLayout target_0204263c
#define SetControlCallback_021e65b4 target_021e65b4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef s32 M2C_UNK;

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern M2C_UNK target_021ef7c0;
extern s32 target_021a2cc4;
void SetControlVisibility(void *, s32);
void RestartControlAnimation(void *, u16);
void ResetMenuPanelLayout(void *);
void SetEntryDetailPanelCallback(void *, s32);
void SetControlCallback_021e65b4(void *);

void ShowMenuEntryDetailPanel(void *arg0) {
    M2C_UNK outgoing_4;
    M2C_UNK outgoing_0;
    s32 temp_r1;

    if (((s32) target_021a2cc4 >= 0) && ((s32) target_021a2cc4 < 0x16)) {
        if (((u32) (VOL_FIELD(arg0, u8 *, 0x2DC52) << 0x18) >> 0x1F) == 0) {
            SetControlCallback_021e65b4(arg0);
        } else {
            SetEntryDetailPanelCallback(arg0, 1);
            RestartControlAnimation(arg0 + 0xAF6C, 1U);
            {
                struct Point { s32 x, y; } point;
                point.x = VOL_FIELD(&target_021ef7c0, s32 *, 0x48);
                point.y = VOL_FIELD(&target_021ef7c0, s32 *, 0x4C) - 0x70;
                *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0xB020)) = point;
            }
        }
        ResetMenuPanelLayout(arg0 + 0x170E8);
        SetControlVisibility(arg0 + 0x161B0, 0);
        return;
    }
    if (((u32) (VOL_FIELD(arg0, u8 *, 0x2DC52) << 0x18) >> 0x1F) != 0) {
        SetEntryDetailPanelCallback(arg0, 0);
    }
}
