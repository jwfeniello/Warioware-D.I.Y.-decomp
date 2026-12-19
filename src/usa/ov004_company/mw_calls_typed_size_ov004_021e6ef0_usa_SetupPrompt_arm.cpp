/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AskEraseJob ov004_021e6ef0_usa_SetupPrompt
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ShowButtonStateAndPlaySound target_02037bd4
#define SizePromptToText target_020388fc
#define ShowPromptChoice2 target_02038290
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"
extern "C" {
extern SceneCallback gNoCallback;
extern SceneCallback gCompanyCallbacks[];
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void ShowButtonStateAndPlaySound(CompanyScene *, CompanySprite *, int, int, int);
void SizePromptToText(CompanyScene *, CompanyTilemap *frame, int message, int firstTile, int unknown,
                      int openSound, int closeSound, int buttonRise);
/* Opens a choice window with the callbacks of its buttons (the second
 * argument is 0 in every call here). */
void ShowPromptChoice2(CompanyScene *, int kind, SceneCallback first, SceneCallback,
                                     SceneCallback, SceneCallback, SceneCallback);
}

/* The jobs room's erase button (jobSprites[6]): asks "Delete this job
 * data?"; the first button erases it (COMPANY_CALLBACK_ERASE_JOB:
 * ClearSelectedMenuSlot). */
extern "C" void AskEraseJob(CompanyScene *s, CompanySprite *button) {
  ShowButtonStateAndPlaySound(s, button, 0, 1, 0);
  SizePromptToText(s, &s->windowTilemap2,
                   GetMessageString(gMessageBank, COMPANY_MESSAGE(COMPANY_MSG_ERASE_JOB)),
                   COMPANY_PROMPT_ARGS);
  SceneCallback erase;
  erase = gCompanyCallbacks[COMPANY_CALLBACK_ERASE_JOB];
  erase.adjust -= SCENE_CALLBACK_ADJUST;
  ShowPromptChoice2(s, 0, erase, gNoCallback, gNoCallback,
                                  gNoCallback, gNoCallback);
}
