#include "wwdiy/company.h"
#include "wwdiy/save_access.h"
typedef unsigned char u8;

/* SaveRecord.progressFlags: the dojo is open. */
#define PROGRESS_DOJO_OPEN 7

extern "C" {
extern u8 gCompanyEntryMode;
extern u8 gCompanyRoom, gCompanyDoor, gCompanyLesson, gCompanyLessonKind;
extern short gCompanyJob, gCompanyJobTop, gCompanyStep, gCompanyStepTop, gCompanyEntry;
/* What was open and complete when the player came in. */
extern u8 gGamesMakerOpen, gRecordsMakerOpen, gComicsMakerOpen, gDojoOpen;
extern u8 gCompanyJobGroups, gCompanyTechniqueGroups;
u8 CountCompletedJobGroups(CompanyScene *);
u8 CountCompletedTechniqueGroups(CompanyScene *);
void SetUpCompanyScene(CompanyScene *);
}

/* Vtable slot 2: opens the company. From the main menu it starts in the
 * lobby with every list at its top and remembers what is open (the
 * MakerMatics, the dojo, the groups of jobs and techniques done), so that a
 * change can be announced; otherwise it starts in the room of a problem
 * or of its hint. */
extern "C" void StartCompanyScene(CompanyScene *scene) {
    SaveManager *save = &gSaveManager;
    switch (gCompanyEntryMode) {
    case COMPANY_ENTRY_MENU:
        scene->showNotice = 1;
        gCompanyRoom = COMPANY_ROOM_LOBBY;
        gCompanyDoor = 0;
        gCompanyJob = -1;
        gCompanyJobTop = 0;
        gCompanyStep = 0;
        gCompanyStepTop = 0;
        gCompanyLessonKind = 0;
        gCompanyLesson = 0;
        gCompanyEntry = 0;
        gGamesMakerOpen = save->record.gameMakerOpen;
        gRecordsMakerOpen = save->record.recordMakerOpen;
        gComicsMakerOpen = save->record.comicMakerOpen;
        gDojoOpen = save->record.progressFlags[PROGRESS_DOJO_OPEN];
        gCompanyJobGroups = CountCompletedJobGroups(scene);
        gCompanyTechniqueGroups = CountCompletedTechniqueGroups(scene);
        break;
    case COMPANY_ENTRY_PROBLEM:
        gCompanyRoom = COMPANY_ROOM_PROBLEM;
        break;
    case COMPANY_ENTRY_HINT:
        gCompanyRoom = COMPANY_ROOM_HINT;
        break;
    }
    SetUpCompanyScene(scene);
}
