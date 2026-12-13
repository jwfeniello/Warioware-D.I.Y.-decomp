/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetMenuModeWidgets ov004_021e2640_usa_ResetMenuModeWidgets
#define gSaveManager target_021a2d24
#define CommitSaveWithWorkerSync target_0202c25c
#define gNoCallback target_020bfc00
#define gSaveManagerHigh target_021cad24
#define gCompanyDojoResult target_021a2b62
#define GetMenuSlotStateSecondary target_0202a4fc
#define SetWidgetByteA94IfPrimary target_0202a4ec
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"

/* The widgets' virtual methods; slot 2 resets one. */
struct Control {
  virtual void first();
  virtual void second();
  virtual void reset();
};
extern "C" {
extern SceneCallback gNoCallback;
extern u8 gSaveManager[];
extern u8 gSaveManagerHigh[];      /* gSaveManager + 0x28000 */
extern short gCompanyEntry;
extern u8 gCompanyDojoResult;
int GetMenuSlotStateSecondary(u8 *, int, int);
void SetWidgetByteA94IfPrimary(u8 *, int, int, int);
void CommitSaveWithWorkerSync(u8 *);
}

/* SaveManager + 0x28B08: set when the save has changes to write
 * (CommitSaveWithWorkerSync writes it when set). */
#define SAVE_DIRTY 0x28B08
#define SAVE_DIRTY_HIGH 0xB08
#define WIDGET(s, i) ((Control *)&(s)->widgets[i])

/* Resets the widgets `room` used when leaving it: widgets[1] for the
 * lesson room; widgets[0] and [1] and the list sprites' step callbacks
 * for the job and step lists; widgets[2]-[4] for the dojo and problem
 * rooms; widgets[2] for rooms 8 and 9. In the result room, when
 * data_021a2b62 is 1, technique gCompanyEntry is marked complete (status
 * 3) if it was not, and the save is written if it changed. */
extern "C" void ResetMenuModeWidgets(CompanyScene *s, int room) {
  switch (room) {
  case COMPANY_ROOM_LESSONS:
    WIDGET(s, 1)->reset();
    break;
  case COMPANY_ROOM_JOBS:
  case COMPANY_ROOM_STEPS:
    WIDGET(s, 0)->reset();
    WIDGET(s, 1)->reset();
    for (int i = 0; i < 15; i++)
      s->listSprites[i].step = gNoCallback;
    break;
  case COMPANY_ROOM_DOJO:
  case COMPANY_ROOM_PROBLEM:
    WIDGET(s, 2)->reset();
    WIDGET(s, 3)->reset();
    WIDGET(s, 4)->reset();
    break;
  case COMPANY_ROOM_RESULT: {
    u8 *save = gSaveManager;
    WIDGET(s, 2)->reset();
    if (gCompanyDojoResult == 1 &&
        GetMenuSlotStateSecondary(save, 0, gCompanyEntry) != COMPANY_STATUS_COMPLETE) {
      SetWidgetByteA94IfPrimary(save, 0, gCompanyEntry, COMPANY_STATUS_COMPLETE);
      save[SAVE_DIRTY] = 1;
    }
    if (gSaveManagerHigh[SAVE_DIRTY_HIGH])
      CommitSaveWithWorkerSync(gSaveManager);
    break;
  }
  case COMPANY_ROOM_9:
    WIDGET(s, 2)->reset();
    break;
  }
}
