#include "wwdiy/save.h"

void FreeSavedCreationCopy();
void LoadCreation();
void ClearCreationHeader();
void ClearCreation();
void ValidateLoadedCreation();
void CheckCreationHeaderStub();
int IsCreationHeaderValid();
void ResetWorkGame();
extern SaveManager gSaveManager;
/* The save record from SAVE_RECORD_2000 on. */
typedef struct SaveRecordEnd {
    u8 pad0[0x2CBC - SAVE_RECORD_2000];
    int jobGamesShipped;                   /* SaveRecord.jobGamesShipped */
} SaveRecordEnd;
extern SaveRecordEnd gSaveRecord2000;
extern SaveManagerHigh gSaveManagerHigh;
int GetCreationSlotEntry();
int GetCreationSize();

#define WITH_HEADER 1                      /* LoadCreation arguments */
#define AT_ONCE 0                          /* not on the card thread */

/* Loads the header of a creation: creation `index` of `source` (enum
 * LoadSource in the source of LoadCreation). Its checks clear the header when
 * it is not valid. */
void LoadCreationHeader(SaveManager *manager, CreationHeader *header, int kind, int source, int index) {
    ClearCreationHeader(header);
    LoadCreation(manager, header, kind, source, index, GetCreationSlotEntry(manager, kind, source, index),
                 WITH_HEADER, SAVE_HEADER_SIZE, AT_ONCE, manager);
    CheckCreationHeaderStub(header);
    IsCreationHeaderValid(header);
}

/* Counts a job's game that has been shipped, for the package numbers
 * (jobsShipped) and the medals (jobGamesShipped), and gets the game being
 * edited ready for the next one. */
void CountShippedJobGame(void) {
    gSaveManager.record.jobsShipped.words[SAVE_KIND_GAME] = gSaveManager.record.jobsShipped.words[SAVE_KIND_GAME] + 1;
    gSaveRecord2000.jobGamesShipped = gSaveRecord2000.jobGamesShipped + 1;
    ResetWorkGame(gSaveManagerHigh.writeRecord);
}

/* Frees the copy of the creation as last saved (SaveManager.savedCopy); the
 * manager passes through in its register. */
void FreeSavedCreationCopyB(void) {
    FreeSavedCreationCopy();
}

/* Loads a whole creation at once and checks it (ValidateLoadedCreation, which
 * also unpacks it). */
void LoadWholeCreation(SaveManager *manager, CreationHeader *creation, int kind, int source, int index) {
    int entry;

    ClearCreation(creation, kind);
    entry = GetCreationSlotEntry(manager, kind, source, index);
    LoadCreation(manager, creation, kind, source, index, entry, WITH_HEADER, GetCreationSize(kind), AT_ONCE, manager);
    ValidateLoadedCreation(creation, kind, 0);
    IsCreationHeaderValid(creation);
}

/* The day a built-in item was obtained. */
u16 GetItemObtainedDay(SaveRecord *save, int kind, int item) {
    if ((item < 0) || (item >= SAVE_ITEMS)) {
        return 0;
    }
    return save->obtainedDay[kind][item];
}

/* LoadCreationHeader with the slots of another save record, such as
 * a friend's. */
void LoadCreationHeaderFrom(SaveManager *manager, CreationHeader *header, int kind, int source, int index,
                                SaveRecord *save) {
    ClearCreationHeader(header);
    LoadCreation(manager, header, kind, source, index, GetCreationSlotEntry(save, kind, source, index),
                 WITH_HEADER, SAVE_HEADER_SIZE, AT_ONCE, save);
    CheckCreationHeaderStub(header);
    IsCreationHeaderValid(header);
}
