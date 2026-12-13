/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EraseSelectedJob ov004_021e6fc4_usa_ClearSelectedMenuSlot
#define gSaveManagerHigh target_021cad24
#define gSaveManager target_021a2d24
#define SetMenuSlotHalfword target_0202a434
#define PlaySoundEffect target_02005ba4
#define CommitSaveWithWorkerSync target_0202c25c
#define DrawJobListRows target_021e4764
#define GetCompanyListSelection target_021ea560
#define GetCompanyListTop target_021ea4b8
/* NAMES END */
#include "wwdiy/company.h"
#include "wwdiy/save.h"
extern "C" {
extern u8 gCompanyRoom;
extern u8 gSaveManager[];
void PlaySoundEffect(u8 *, int), SetMenuSlotHalfword(u8 *, int, int, int),
    CommitSaveWithWorkerSync(u8 *), DrawJobListRows(CompanyScene *, int);
short GetCompanyListSelection(CompanyScene *, int), GetCompanyListTop(CompanyScene *, int);
}

/* SaveManager.selection[0] (0x28B48) through gSaveManagerHigh. */
struct HighSelection {
  u8 pad[0x28b08 - SAVE_MANAGER_HIGH];
  u8 dirty;                        /* SaveManagerHigh.dirty */
  u8 pad1[0x28b48 - 0x28b09];
  int selection;
};
/* SaveRecord.selectedEntry (0x2D72) through data_021a4d24
 * (gSaveManager + 0x2000). */
struct Record2000 {
  u8 pad[0x2d72 - 0x2000];
  u8 selectedEntry;
};
extern "C" HighSelection gSaveManagerHigh;
extern "C" Record2000 target_021a4d24;

/* The erase prompt's first button (COMPANY_CALLBACK_ERASE_JOB): erases the
 * selected job's saved data (SetMenuSlotHalfword), marks it played, redraws
 * the job list from its top row (func_ov004_021e4764), clears the save's
 * selection and selected entry, and writes the save. */
extern "C" void EraseSelectedJob(CompanyScene *s) {
  short job = GetCompanyListSelection(s, gCompanyRoom);
  PlaySoundEffect(s->base.sounds[0], COMPANY_SOUND_ERASED);
  SetMenuSlotHalfword(gSaveManager, 0, job, 0);
  s->jobStates[job] = COMPANY_ENTRY_PLAYED;
  DrawJobListRows(s, GetCompanyListTop(s, gCompanyRoom));
  gSaveManagerHigh.selection = 0;
  target_021a4d24.selectedEntry = 0;
  gSaveManagerHigh.dirty = 1;
  if (gSaveManagerHigh.dirty)
    CommitSaveWithWorkerSync(gSaveManager);
}
