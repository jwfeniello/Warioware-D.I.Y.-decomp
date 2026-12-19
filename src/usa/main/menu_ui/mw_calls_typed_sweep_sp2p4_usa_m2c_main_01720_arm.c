/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpSceneBalloon main_02039d9c_usa_m2c_sweep_sp2p4_byte
#define UpdateSavingWindow main_02039e48_usa_m2c_sweep_sp2p4_byte
#define DestructKeyboard main_0203aa6c_usa_m2c_sweep_sp2p4_byte
#define DeleteKeyboard main_0203ab78_usa_m2c_sweep_sp2p4_byte
#define gSaveManager target_021a2d24
#define DestructSprite target_02012898
#define __cxa_vec_cleanup target_020b6020
#define gSaveManagerHigh target_021cad24
#define WriteCreationToPairSlot target_0202c52c
#define WriteCreationToSmallSlot target_0202c6c4
#define WriteCreationToJobSlot target_0202c854
#define DestructImageBuffer target_01ff81fc
#define WriteCreationToReservedSlots target_0202c7a0
#define SetMakerSlotEntry target_0202a3dc
#define SetJobSlotEntry target_0202a434
#define SetSmallSlotEntry target_0202a460
#define DestructSoundPlayer target_02005b70
#define DestructDisplayContainerBase target_02011b80
#define SwitchSaveCopy target_0202c2e8
#define StartSaveRecordWrite target_0202c364
#define FinishSavingWindow target_0203a394
#define ReleaseKeyboardSprites target_0203b2e8
#define gKeyboardVtable target_020c1b7c
#define AdvanceStepSequence target_02001c50
#define OperatorDelete_02002878 target_02002878
#define TickDisplayObject target_0200df2c
#define StartClearFreeCreationBlock target_0202c4e0
#define SetUpTutorialBalloon target_020440cc
#define gBackupDevice target_0219f920
#define IsLidOrWorkerIdle target_02007558
#define FindFreeCreationBlock target_0202c4b0
/* NAMES END */
#include "wwdiy/menu_ui.h"
#include "wwdiy/save.h"

void DestructImageBuffer();
void AdvanceStepSequence();
void OperatorDelete_02002878();
void DestructSoundPlayer();
void TickDisplayObject();
void DestructDisplayContainerBase();
void DestructSprite();
void SetMakerSlotEntry();
void SetJobSlotEntry();
void SetSmallSlotEntry();
void SwitchSaveCopy();
void StartSaveRecordWrite();
void StartClearFreeCreationBlock();
void WriteCreationToPairSlot();
void WriteCreationToSmallSlot();
void WriteCreationToReservedSlots();
void WriteCreationToJobSlot();
void FinishSavingWindow();
void ReleaseKeyboardSprites();
void SetUpTutorialBalloon();
void __cxa_vec_cleanup();
extern int gKeyboardVtable;        /* CKeyboard's vtable */
extern int gBackupDevice;
extern SaveManager gSaveManager;
extern SaveManagerHigh gSaveManagerHigh;
int IsLidOrWorkerIdle();
int FindFreeCreationBlock();

/* SaveManager.unknown28b3c through gSaveManagerHigh. */
#define SAVE_SELECTION_28B3C(kind) (((int *)gSaveManagerHigh.pad28b3c)[kind])
/* MenuPromptSprite.unknown18C is the kind saved (enum SaveKind). */
#define PROMPT_MIN_TIME 0x3C000    /* the saving window stays 60 frames at least */

/* MenuPromptSprite.state, what the saving window writes: only the save
 * record, or a creation of `kind` first (2 + 7 * kind on): the player's
 * own work, a lesson's or, probably, a job's, each kept in slots of its
 * own. The "done" forms also empty the slot it was edited in; the ship
 * screen uses them. */
enum SaveJob {
    SAVE_JOB_NONE = 0,
    SAVE_JOB_RECORD = 1,
    SAVE_JOB_OWN = 2,             /* WriteCreationToPairSlot */
    SAVE_JOB_LESSON = 3,           /* WriteCreationToSmallSlot */
    SAVE_JOB_OFFICE = 4,           /* WriteCreationToJobSlot */
    SAVE_JOB_OWN_DONE = 5,
    SAVE_JOB_LESSON_DONE = 6,
    SAVE_JOB_OFFICE_DONE = 7,
    SAVE_JOB_CREATION = 8          /* WriteCreationToReservedSlots */
};
#define SAVE_JOB(job, kind) ((job) + 7 * (kind))
#define DONE_JOB(job, kind) (SAVE_JOB(job, kind) - SAVE_JOB_OWN_DONE)

/* Loads the scene's tutorial balloon with the scene's own sprites. */
void SetUpSceneBalloon(SceneBase *scene) {
    SetUpTutorialBalloon(scene->panel, scene->sprites.cells, scene->sprites.animations, 0);
}

/* The saving window's update: writes the save to the game card while the
 * window is shown. One step (sequence[0]) begins each time the card is
 * idle again:
 *   the save record alone (SAVE_JOB_RECORD): switch to the other of the
 *   two copies, write it, done;
 *   a creation: find a free block, read it, write the creation, switch
 *   the copy, write the save record, done. Without a free block it ends at
 *   once.
 * When it is done and 60 frames have passed, FinishSavingWindow closes
 * the window. */
void UpdateSavingWindow(MenuPromptSprite *prompt) {
    unsigned int recordStep;
    unsigned int step;
    unsigned int job;

    TickDisplayObject();
    if (prompt->state == 0) {
        return;
    }
    if (prompt->finished != 0) {
        if (prompt->sprite.timer < PROMPT_MIN_TIME) {
            return;
        }
        FinishSavingWindow(prompt);
        return;
    }
    if (IsLidOrWorkerIdle(&gBackupDevice) == 0) {
        return;
    }
    AdvanceStepSequence(prompt->sequence, 0);
    job = prompt->state;
    switch (job) {
    default:
        break;
    case SAVE_JOB_RECORD:
        recordStep = prompt->sequence[0];
        switch (recordStep) {
        case 2:
            prompt->finished = 1;
            break;
        case 0:
            SwitchSaveCopy(&gSaveManager);
            break;
        case 1:
            StartSaveRecordWrite(&gSaveManager);
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
        step = prompt->sequence[0];
        switch (step) {
        default:
            break;
        case 0:
            if (FindFreeCreationBlock(&gSaveManager, prompt->unknown18C) == 0) {
                prompt->finished = 1;
            }
            break;
        case 1:
            StartClearFreeCreationBlock(&gSaveManager, prompt->unknown18C);
            break;
        case 2:
            switch (job) {
            default:
                break;
            case SAVE_JOB(SAVE_JOB_OWN, 0):
                WriteCreationToPairSlot(&gSaveManager, 0);
                break;
            case SAVE_JOB(SAVE_JOB_LESSON, 0):
                WriteCreationToSmallSlot(&gSaveManager, 0);
                break;
            case SAVE_JOB(SAVE_JOB_OFFICE, 0):
                WriteCreationToJobSlot(&gSaveManager, 0);
                break;
            case SAVE_JOB(SAVE_JOB_OWN_DONE, 0):
                WriteCreationToPairSlot(&gSaveManager, 0);
                break;
            case SAVE_JOB(SAVE_JOB_LESSON_DONE, 0):
                WriteCreationToSmallSlot(&gSaveManager, 0);
                break;
            case SAVE_JOB(SAVE_JOB_OFFICE_DONE, 0):
                WriteCreationToJobSlot(&gSaveManager, 0);
                break;
            case SAVE_JOB(SAVE_JOB_CREATION, 0):
                WriteCreationToReservedSlots(&gSaveManager, 0);
                break;
            case SAVE_JOB(SAVE_JOB_OWN, 1):
                WriteCreationToPairSlot(&gSaveManager, 1);
                break;
            case SAVE_JOB(SAVE_JOB_LESSON, 1):
                WriteCreationToSmallSlot(&gSaveManager, 1);
                break;
            case SAVE_JOB(SAVE_JOB_OFFICE, 1):
                WriteCreationToJobSlot(&gSaveManager, 1);
                break;
            case SAVE_JOB(SAVE_JOB_OWN_DONE, 1):
                WriteCreationToPairSlot(&gSaveManager, 1);
                break;
            case SAVE_JOB(SAVE_JOB_LESSON_DONE, 1):
                WriteCreationToSmallSlot(&gSaveManager, 1);
                break;
            case SAVE_JOB(SAVE_JOB_OFFICE_DONE, 1):
                WriteCreationToJobSlot(&gSaveManager, 1);
                break;
            case SAVE_JOB(SAVE_JOB_CREATION, 1):
                WriteCreationToReservedSlots(&gSaveManager, 1);
                break;
            case SAVE_JOB(SAVE_JOB_OWN, 2):
                WriteCreationToPairSlot(&gSaveManager, 2);
                break;
            case SAVE_JOB(SAVE_JOB_LESSON, 2):
                WriteCreationToSmallSlot(&gSaveManager, 2);
                break;
            case SAVE_JOB(SAVE_JOB_OFFICE, 2):
                WriteCreationToJobSlot(&gSaveManager, 2);
                break;
            case SAVE_JOB(SAVE_JOB_OWN_DONE, 2):
                WriteCreationToPairSlot(&gSaveManager, 2);
                break;
            case SAVE_JOB(SAVE_JOB_LESSON_DONE, 2):
                WriteCreationToSmallSlot(&gSaveManager, 2);
                break;
            case SAVE_JOB(SAVE_JOB_OFFICE_DONE, 2):
                WriteCreationToJobSlot(&gSaveManager, 2);
                break;
            case SAVE_JOB(SAVE_JOB_CREATION, 2):
                WriteCreationToReservedSlots(&gSaveManager, 2);
                break;
            }
            break;
        case 3:
            SwitchSaveCopy(&gSaveManager);
            break;
        case 4:
            /* The slot the finished creation was edited in is emptied. (The switch is on the
             * difference: on `job` itself it compiles differently.) */
            switch (job - SAVE_JOB_OWN_DONE) {
            default:
                break;
            case DONE_JOB(SAVE_JOB_OWN_DONE, 0):
                SetMakerSlotEntry(&gSaveManager, 0, gSaveManagerHigh.pairSlot[0], 0);
                break;
            case DONE_JOB(SAVE_JOB_LESSON_DONE, 0):
                SetSmallSlotEntry(&gSaveManager, 0, SAVE_SELECTION_28B3C(0), 0);
                break;
            case DONE_JOB(SAVE_JOB_OFFICE_DONE, 0):
                SetJobSlotEntry(&gSaveManager, 0, gSaveManagerHigh.selection[0], 0);
                break;
            case DONE_JOB(SAVE_JOB_OWN_DONE, 1):
                SetMakerSlotEntry(&gSaveManager, 1, gSaveManagerHigh.pairSlot[1], 0);
                break;
            case DONE_JOB(SAVE_JOB_LESSON_DONE, 1):
                SetSmallSlotEntry(&gSaveManager, 1, SAVE_SELECTION_28B3C(1), 0);
                break;
            case DONE_JOB(SAVE_JOB_OFFICE_DONE, 1):
                SetJobSlotEntry(&gSaveManager, 1, gSaveManagerHigh.selection[1], 0);
                break;
            case DONE_JOB(SAVE_JOB_OWN_DONE, 2):
                SetMakerSlotEntry(&gSaveManager, 2, gSaveManagerHigh.pairSlot[2], 0);
                break;
            case DONE_JOB(SAVE_JOB_LESSON_DONE, 2):
                SetSmallSlotEntry(&gSaveManager, 2, SAVE_SELECTION_28B3C(2), 0);
                break;
            case DONE_JOB(SAVE_JOB_OFFICE_DONE, 2):
                SetJobSlotEntry(&gSaveManager, 2, gSaveManagerHigh.selection[2], 0);
                break;
            }
            StartSaveRecordWrite(&gSaveManager);
            break;
        case 5:
            prompt->finished = 1;
            break;
        }
        break;
    }
    prompt->sequence[1] = prompt->sequence[0] + 1;
}

/* Destroys the keyboard (CKeyboard): releases what it loaded, then its
 * members in reverse order of construction and the list base. */
Keyboard *DestructKeyboard(Keyboard *keyboard) {
    keyboard->list.vtable = &gKeyboardVtable;
    ReleaseKeyboardSprites();
    DestructSprite(&keyboard->keyFacePressedSprite);
    DestructSprite(&keyboard->keyFaceSprite);
    DestructSprite(&keyboard->cursor);
    DestructSprite(&keyboard->randomButton);
    DestructSprite(&keyboard->cancelButton);
    DestructSprite(&keyboard->okButton);
    __cxa_vec_cleanup(keyboard->cells, KEYBOARD_CELLS, sizeof(MenuSprite), DestructSprite);
    DestructSprite(&keyboard->backspaceButton);
    __cxa_vec_cleanup(keyboard->sprites68A0, 10, sizeof(MenuSprite), DestructSprite);
    __cxa_vec_cleanup(keyboard->pageTabs, KEYBOARD_PAGES, sizeof(MenuSprite), DestructSprite);
    __cxa_vec_cleanup(keyboard->keys, KEYBOARD_KEYS, sizeof(MenuSprite), DestructSprite);
    DestructSoundPlayer(keyboard->sound);
    __cxa_vec_cleanup(keyboard->cellImages, KEYBOARD_CELLS, sizeof(CanvasSurface), DestructImageBuffer);
    DestructImageBuffer(&keyboard->keyFacePressed);
    DestructImageBuffer(&keyboard->keyFace);
    DestructDisplayContainerBase(keyboard);
    return keyboard;
}

/* The same, and frees the keyboard (the deleting destructor). */
Keyboard *DeleteKeyboard(Keyboard *keyboard) {
    keyboard->list.vtable = &gKeyboardVtable;
    ReleaseKeyboardSprites();
    DestructSprite(&keyboard->keyFacePressedSprite);
    DestructSprite(&keyboard->keyFaceSprite);
    DestructSprite(&keyboard->cursor);
    DestructSprite(&keyboard->randomButton);
    DestructSprite(&keyboard->cancelButton);
    DestructSprite(&keyboard->okButton);
    __cxa_vec_cleanup(keyboard->cells, KEYBOARD_CELLS, sizeof(MenuSprite), DestructSprite);
    DestructSprite(&keyboard->backspaceButton);
    __cxa_vec_cleanup(keyboard->sprites68A0, 10, sizeof(MenuSprite), DestructSprite);
    __cxa_vec_cleanup(keyboard->pageTabs, KEYBOARD_PAGES, sizeof(MenuSprite), DestructSprite);
    __cxa_vec_cleanup(keyboard->keys, KEYBOARD_KEYS, sizeof(MenuSprite), DestructSprite);
    DestructSoundPlayer(keyboard->sound);
    __cxa_vec_cleanup(keyboard->cellImages, KEYBOARD_CELLS, sizeof(CanvasSurface), DestructImageBuffer);
    DestructImageBuffer(&keyboard->keyFacePressed);
    DestructImageBuffer(&keyboard->keyFace);
    DestructDisplayContainerBase(keyboard);
    OperatorDelete_02002878(keyboard);
    return keyboard;
}
