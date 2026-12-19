/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsSaveFlag2Clear main_02039df4_usa_m2c
#define DestructSavingWindow main_0203a420_usa_m2c
#define StartSaveJob main_0203a2dc_usa_m2c
#define IsSaveFlag2ClearOrEditLocked main_02039dbc_usa_m2c
#define gLid target_021a2b3c
#define gEditLock target_021a2c24
#define DestroySoundHandle target_02005b70
#define DestructSpriteImage target_02009ec8
#define DestroyMemberAt20 target_0200cd04
/* NAMES END */
#include "wwdiy/menu_ui.h"

void DestroySoundHandle();
void DestructSpriteImage();
void DestroyMemberAt20();
extern unsigned char gLid[];
#define LID_FLAGS 5                /* byte 5 of gLid; bit 2 has an unknown meaning */
/* gSaveManager.record + 0x2000; word 0xB2C there is SaveRecord.flags. */
#define gSaveRecord2000 target_021a4d24
extern unsigned char gSaveRecord2000[];
#define SAVE_FLAGS (*(int *)(gSaveRecord2000 + 0xB2C))
extern int gEditLock;

/* Whether bit 1 of the save's flags is still clear. */
int IsSaveFlag2Clear(void) {
    if (!(SAVE_FLAGS & 2)) {
        return 1;
    }
    return 0;
}

/* Destroys a saving window sprite. */
int DestructSavingWindow(MenuPromptSprite *prompt) {
    DestructSpriteImage(prompt->sprite.image);
    DestroySoundHandle(prompt->sprite.sound);
    DestroyMemberAt20(prompt->sprite.motion);
    return (int)prompt;
}

/* Starts a saving window on save job `job` (enum SaveJob in
 * UpdateSavingWindow's source): 1 the save record only, 2-8 a game
 * and the record, 9-15 a record, 16-22 a comic. */
void StartSaveJob(MenuPromptSprite *prompt, unsigned int job) {
    unsigned int startedJob;

    prompt->state = job;
    prompt->sequence[1] = 0;
    prompt->finished = 0;
    startedJob = prompt->state;
    switch (startedJob) {
    default:
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        prompt->unknown18C = 0;    /* SAVE_KIND_GAME */
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        prompt->unknown18C = 1;    /* SAVE_KIND_RECORD */
        break;
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
        prompt->unknown18C = 2;    /* SAVE_KIND_COMIC */
        break;
    }
    prompt->sprite.timer = 0;
    gLid[LID_FLAGS] = (unsigned char)(gLid[LID_FLAGS] & ~4);
}

/* Whether bit 1 of the save's flags is clear or the editor is locked to a
 * lesson or a job (gEditLock). */
int IsSaveFlag2ClearOrEditLocked(void) {
    if (!(SAVE_FLAGS & 2) || (gEditLock != 0)) {
        return 1;
    }
    return 0;
}
