#include "wwdiy/center.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/ov005_center_transfer.h"
#define SLOT_FIELDS 3
extern "C" {
int strcmp(const char *, const char *);
CenterCrateSlot *GetOpenCrateSlot(CenterScene *, int, int);
}

/* Callback of the storage service while shipping: looks in the player's
 * crate records for the one of the selected slot and keeps its number. */
extern "C" void FindCrateSlotRecord(int count, CenterField **records, CenterScene *scene) {
    int i;
    CenterField *fields;
    int kind, slot, id, hasId;
    CenterCrateSlot *record;
    if (count < 0 || count > CENTER_CRATE_RECORDS)
        return;
    record = GetOpenCrateSlot(scene, gCenterCrateKind, gCenterCrateSlot);
    record->exists = 0;
    int wantedKind = gCenterCrateKind, wantedSlot = gCenterCrateSlot;
    for (i = 0; i < count; i++) {
        fields = records[i];
        kind = -1;
        slot = -1;
        id = 0;
        hasId = 0;
        for (int j = 0; j < SLOT_FIELDS; j++) {
            const char *name = fields[j].name;
            if (!strcmp(name, gCenterFieldType))
                kind = fields[j].number;
            if (!strcmp(name, gCenterFieldIndex))
                slot = fields[j].number;
            if (!strcmp(name, gCenterFieldRecordId)) {
                id = fields[j].number;
                hasId = 1;
            }
        }
        if (!hasId || kind < 0 || slot < 0 || kind >= CENTER_CRATE_KINDS || slot >= CENTER_CRATE_SLOTS)
            continue;
        if (kind == wantedKind && slot == wantedSlot) {
            record->recordId = id;
            record->exists = 1;
            break;
        }
    }
}
