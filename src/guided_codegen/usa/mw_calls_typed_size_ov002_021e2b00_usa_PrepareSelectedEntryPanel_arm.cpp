/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PrepareSelectedEntryPanel ov002_021e2b00_usa_PrepareSelectedEntryPanel
#define gSaveManager target_021a2d24
#define ConfigureRecordMenuActions target_021e97e8
#define SetEntryAnimation target_02011960
#define SetBgLayersVisibility_021ecc44 target_021ecc44
#define RestartControlAnimation target_0200f274
#define ResetMenuPanelLayout target_0204263c
#define SetControlVisibility target_0200ea20
#define IsSaveRecordMatch target_02040094
#define IsValidArchiveHeader target_0202da58
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;

struct Flags {
  u8 a : 1, b : 1, pushed : 1, ready : 1, pending : 1, c : 2, hidden : 1;
};
extern "C" {
extern int target_021a2c60;
extern u8 gSaveManager[];
extern MemberCallbackRecord target_021ef7c0[];
void ConfigureRecordMenuActions(u8 *, int, int), SetEntryAnimation(u8 *, int, int),
    SetBgLayersVisibility_021ecc44(u8 *, int), RestartControlAnimation(u8 *, int),
    ResetMenuPanelLayout(u8 *), SetControlVisibility(u8 *, int);
int IsSaveRecordMatch(u8 *, int), IsValidArchiveHeader(u8 *);
}

extern "C" void PrepareSelectedEntryPanel(u8 *scene) {
  if (((Flags *)(scene + 0x18148))->hidden)
    return;
  *(int *)(scene + 0x2dc48) = *(int *)(scene + 0x21ab8);
  ((Flags *)(scene + 0x2dc52))->pushed = 0;
  ((Flags *)(scene + 0x2dc52))->ready = 0;
  ((Flags *)(scene + 0x2dc53))->a = 0;
  ((Flags *)(scene + 0x2dc52))->pending = 1;
  *(int *)(scene + 0x2dc70) = 20;
  ConfigureRecordMenuActions(scene, 0, ((Flags *)(scene + 0x2dc52))->pushed);
  if (target_021a2c60 == 1 &&
      IsSaveRecordMatch(scene + 0x18128, *(int *)(scene + 0x21ab8))) {
    ((Flags *)(scene + 0x2dc53))->b = 0;
    SetEntryAnimation(scene + 0x10104, 0, 0);
  }
  scene[0x2ea1c] = 0;
  SetBgLayersVisibility_021ecc44(scene, 0);
  u8 *data = gSaveManager + 0x3000;
  if (data && IsValidArchiveHeader(data)) {
    RestartControlAnimation(scene + 0xfebc, 1);
    MemberCallbackRecord p = target_021ef7c0[115];
    p.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 0xff70) = p;
  }
  ResetMenuPanelLayout(scene + 0x12854);
  SetControlVisibility(scene + 0x1107c, 0);
}
