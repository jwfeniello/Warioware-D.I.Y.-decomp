/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectTechnique ov004_021e7f0c_usa_SelectAvailableMenuSlot
#define PlaySoundEffect target_02005ba4
#define MoveDisplayObjectToObject target_0200f144
#define SetTechniqueGroupColors target_021e5a4c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"
extern "C" {
extern short gCompanyEntry;
void PlaySoundEffect(u8 *, int), MoveDisplayObjectToObject(CompanySprite *, CompanySprite *, int, int),
    SetTechniqueGroupColors(CompanyScene *, int, short);
}

/* dojoSprites[32]: the cursor on the selected technique; [73] the
 * explanation button. */
#define DOJO_CURSOR 32
#define DOJO_EXPLANATION 73

/* A technique button of the dojo (dojoSprites[0]-[31], id = technique):
 * selects it unless it is selected already or locked (techniqueStates 0),
 * moves the cursor there, shows its group's colours, starts the board
 * animation and enables the explanation button for a completed one. */
extern "C" void SelectTechnique(CompanyScene *s, CompanySprite *button) {
  int technique = button->id;
  if (technique != gCompanyEntry && s->techniqueStates[technique]) {
    gCompanyEntry = technique;
    MoveDisplayObjectToObject(&s->dojoSprites[DOJO_CURSOR], button, 8, 4);
    SetTechniqueGroupColors(s, COMPANY_ROOM_DOJO, technique);
    s->pageFrame = 1;
    if (s->techniqueStates[technique] == COMPANY_STATUS_COMPLETE)
      s->dojoSprites[DOJO_EXPLANATION].enabled = 1;
    else
      s->dojoSprites[DOJO_EXPLANATION].enabled = 0;
    PlaySoundEffect(s->base.sounds[0], COMPANY_SOUND_SELECT);
  }
}
