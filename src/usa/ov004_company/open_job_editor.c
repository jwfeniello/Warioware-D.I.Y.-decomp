#include "wwdiy/company.h"
#include "wwdiy/save.h"
typedef unsigned int u32;
typedef int s32;

extern s32 FinishCreationLoad(s32, s32);
extern u32 gEditLock;
/* gGameApp: byte 0x1C is set before the job editor opens; meaning
 * unknown (comic_home.h reads a counter at +0x18 of it). */
extern u8 target_021a2cd4[];
#define UNKNOWN_2CD4_1C 0x1c
extern SaveManager gSaveManager;
/* gWorkCreation: SaveManager.workBuffers[1], holding the job. */
extern u8 target_021b5d24[];
extern SaveManagerHigh gSaveManagerHigh;
extern void RequestSceneMode(void *, u32);

/* Opens the job editor on the job in work buffer 1 (COMPANY_CALLBACK_START_JOB
 * and _START_SAVED_JOB): makes it the creation to write, requests scene
 * mode 15 (ov015) and sets gEditLock to COMPANY_EDIT_JOB. */
/* The (u32) casts keep the buffer's address in one register as the
 * retail code does; without them it is loaded twice. */
void OpenJobEditor(CompanyScene *scene) {
    FinishCreationLoad((s32)&gSaveManager, (s32)(u32)target_021b5d24);
    gSaveManagerHigh.writeRecord = (CreationHeader *)(u32)target_021b5d24;
    RequestSceneMode(scene->base.manager, COMPANY_SCENE_JOB_EDITOR);
    target_021a2cd4[UNKNOWN_2CD4_1C] = 1;
    gEditLock = COMPANY_EDIT_JOB;
}
