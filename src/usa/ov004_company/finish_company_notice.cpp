#include "wwdiy/company.h"
#include "wwdiy/save_access.h"
#include "generated/member_callback.h"

extern "C" {
extern unsigned char gGamesMakerOpen, gRecordsMakerOpen, gComicsMakerOpen, gDojoOpen;
extern MemberCallbackRecord gCompanyCallbacks[];
void SetControlVisibility(MenuSprite *, int visible);
int GetLessonProgress(SaveManager *, int kind, int);
void SetLessonProgress(SaveManager *, int kind, int, int value);
void StartMaskTransition(MenuMask *, int mode, int frames, int);
}

/* gCompanyCallbacks[88], OnNoticeClosed: called when the window has closed. */
#define COMPANY_NOTICE_CLOSED 88
#define SPEECH_CLOSE 2
#define SPEECH_FRAMES 16
/* SaveRecord.flags: probably that all techniques being complete was handled. */
#define SAVE_FLAG_TECHNIQUES_DONE 0x400
#define SAVE_FLAG_COMPANY_NAMED 0x10000
/* SaveRecord.progressFlags: the dojo is open. */
#define PROGRESS_DOJO_OPEN 7
#define NOTICE_TEXT(scene) MESSAGE_WINDOW_BITS(MESSAGE_WINDOW_OF(&(scene)->base))
/* A control's flags byte at 0x2C as bit fields. */
struct ControlBits {
    unsigned char hidden : 1, rest : 7;
};

/* Step while a notice is read: when its text has ended, notes in the save
 * what the notice opened (a lesson, a MakerMatic, the dojo) and closes the
 * speech window. After notice 4 the window's id is 4: the brand keyboard
 * follows. */
extern "C" void FinishCompanyNotice(CompanyScene *scene, MenuSprite *button, MenuSprite *arrow) {
    if (scene->notice == 0)
        return;
    SaveManager *save = &gSaveManager;
    if (!((ControlBits *)((unsigned char *)button + 0x2c))->hidden)
        SetControlVisibility(arrow, NOTICE_TEXT(scene)->paused);
    if (!NOTICE_TEXT(scene)->done)
        return;
    switch (scene->notice) {
    case 1:
        save->record.flags |= SAVE_FLAG_COMPANY_NAMED;
        break;
    case 2:
        if (GetLessonProgress(save, COMPANY_LESSON_RECORDS, 0) == 0)
            SetLessonProgress(save, COMPANY_LESSON_RECORDS, 0, 1);
        break;
    case 3:
        if (GetLessonProgress(save, COMPANY_LESSON_COMICS, 0) == 0)
            SetLessonProgress(save, COMPANY_LESSON_COMICS, 0, 1);
        break;
    case 5:
        if (!save->record.gameMakerOpen)
            save->record.gameMakerOpen = 1;
        gGamesMakerOpen = 1;
        break;
    case 6:
        if (!save->record.recordMakerOpen)
            save->record.recordMakerOpen = 1;
        gRecordsMakerOpen = 1;
        break;
    case 7:
        if (!save->record.comicMakerOpen)
            save->record.comicMakerOpen = 1;
        gComicsMakerOpen = 1;
        break;
    case 8:
        gDojoOpen = 1;
        if (!save->record.progressFlags[PROGRESS_DOJO_OPEN])
            save->record.progressFlags[PROGRESS_DOJO_OPEN] = 1;
        break;
    case 11:
        save->record.flags |= SAVE_FLAG_TECHNIQUES_DONE;
        break;
    }
    if (scene->notice == 4)
        scene->speechWindow.id = 4;
    else
        scene->speechWindow.id = 0;
    MemberCallbackRecord closed = gCompanyCallbacks[COMPANY_NOTICE_CLOSED];
    closed.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    *(MemberCallbackRecord *)&scene->speechWindow.done = closed;
    StartMaskTransition(&scene->speechWindow, SPEECH_CLOSE, SPEECH_FRAMES, -1);
    scene->notice = 0;
}
