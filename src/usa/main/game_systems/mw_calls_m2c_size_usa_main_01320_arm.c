/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartCreationLoadFrom main_0202bef8_usa_m2c
#define LoadCreation target_0202b670
#define GetCreationSlotEntry target_0202a350
#define ClearCreationHeader target_0202d760
#define ClearCreation target_0202d778
#define CheckCreationHeaderStub target_0202d8d8
#define IsCreationHeaderValid target_0202da58
#define GetCreationSize target_0202d410
/* NAMES END */
#include "wwdiy/save.h"

void LoadCreation();
void ClearCreationHeader();
void ClearCreation();
void CheckCreationHeaderStub();
int IsCreationHeaderValid();
int GetCreationSlotEntry();
int GetCreationSize();

/* Starts loading a creation of the save record `save` (the player's own or a
 * friend's): its header at once, and when that is valid its body on the card
 * thread; UpdateSaveLoad finishes the load. Returns 0 when there is no valid
 * creation. */
int StartCreationLoadFrom(SaveManager *manager, CreationHeader *creation, int kind, int source, int index,
                              SaveRecord *save) {
    int entry;

    ClearCreation(creation, kind);
    ClearCreationHeader(creation);
    LoadCreation(manager, creation, kind, source, index, GetCreationSlotEntry(save, kind, source, index),
                 1, SAVE_HEADER_SIZE, 0, save);
    CheckCreationHeaderStub(creation);
    if (IsCreationHeaderValid(creation) == 0) {
        return 0;
    }
    entry = GetCreationSlotEntry(save, kind, source, index);
    /* without the header, on the card thread */
    LoadCreation(manager, creation, kind, source, index, entry, 0, GetCreationSize(kind), 1, save);
    return 1;
}
