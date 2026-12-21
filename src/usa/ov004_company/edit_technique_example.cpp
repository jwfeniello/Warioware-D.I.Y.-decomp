#include "wwdiy/company.h"
#include "wwdiy/save.h"
extern "C" {
extern u8 gSaveManager[];
extern int gEditLock;
extern SaveManagerHigh gSaveManagerHigh;
void RequestSceneMode(void *, int), LoadWholeCreation(u8 *, u8 *, int, int, int);
}

/* Room 7's button (COMPANY_CALLBACK_EDIT_EXAMPLE): requests the microgame
 * editor (scene mode 13) on the technique's game of save group 9 (the
 * index in SaveManagerHigh.unknown28b54), loaded into work buffer 0 and
 * made the creation to write, with gEditLock COMPANY_EDIT_TECHNIQUE_EXAMPLE. */
extern "C" void EditTechniqueExample(CompanyScene *s) {
  RequestSceneMode(s->base.manager, COMPANY_SCENE_MICROGAME_EDITOR);
  u8 *record = gSaveManager + SAVE_RECORD_SIZE;   /* SaveManager.workBuffers[0] */
  LoadWholeCreation(gSaveManager, record, 0, COMPANY_SAVE_GROUP_TECHNIQUE_EDIT,
                         gSaveManagerHigh.unknown28b54);
  gSaveManagerHigh.writeRecord = (CreationHeader *)record;
  gEditLock = COMPANY_EDIT_TECHNIQUE_EXAMPLE;
}
