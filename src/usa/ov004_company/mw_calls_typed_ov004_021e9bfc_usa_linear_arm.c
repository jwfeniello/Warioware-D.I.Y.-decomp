/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenJobEditor ov004_021e9bfc_usa_linear
#define gEditLock target_021a2c24
#define CloseSceneFileAndWaitDevice target_0202c1a4
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define RequestSceneMode target_02002298
/* NAMES END */
#include "wwdiy/company.h"
#include "wwdiy/save.h"
typedef unsigned int u32;
typedef int s32;

extern s32 CloseSceneFileAndWaitDevice(s32, s32);
extern u32 gEditLock;
/* data_021a2cd4: byte 0x1C is set before the job editor opens; meaning
 * unknown (comic_home.h reads a counter at +0x18 of it). */
extern u8 target_021a2cd4[];
#define UNKNOWN_2CD4_1C 0x1c
extern SaveManager gSaveManager;
/* data_021b5d24: SaveManager.workBuffers[1], holding the job. */
extern u8 target_021b5d24[];
extern SaveManagerHigh gSaveManagerHigh;
extern void RequestSceneMode(void *, u32);

/* Opens the job editor on the job in work buffer 1 (COMPANY_CALLBACK_START_JOB
 * and _START_SAVED_JOB): makes it the creation to write, requests scene
 * mode 15 (ov015) and sets gEditLock to COMPANY_EDIT_JOB. */
/* The (u32) casts keep the buffer's address in one register as the
 * retail code does; without them it is loaded twice. */
void OpenJobEditor(CompanyScene *scene) {
    CloseSceneFileAndWaitDevice((s32)&gSaveManager, (s32)(u32)target_021b5d24);
    gSaveManagerHigh.writeRecord = (CreationHeader *)(u32)target_021b5d24;
    RequestSceneMode(scene->base.manager, COMPANY_SCENE_JOB_EDITOR);
    target_021a2cd4[UNKNOWN_2CD4_1C] = 1;
    gEditLock = COMPANY_EDIT_JOB;
}
