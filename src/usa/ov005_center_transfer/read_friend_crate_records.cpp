#include "wwdiy/center.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/ov005_center_transfer.h"
#define CRATE_RECORD_FIELDS 10
extern "C" {
extern CenterWork *gCenterWork;
extern const char gCenterFieldOwnerId[]; /* "ownerid" */
extern const char gCenterFieldFileId[]; /* "m_file_id" */
int strcmp(const char *, const char *), IsCreationHeaderChecksumValid(u8 *, u8 *);
void MI_CpuCopy8(void *, void *, int);
}

/* Callback of the storage service: the crate records of up to five friends.
 * Like ReadOwnCrateRecords, but the owner's number finds the friend. */
extern "C" void ReadFriendCrateRecords(int count, CenterField **records, CenterScene *scene) {
    for (int i = 0; i < count; i++) {
        CenterField *fields = records[i];
        int hasOwner = 0, owner = -1, kind = -1, slot = -1, who = -1;
        for (int j = 0; j < CRATE_RECORD_FIELDS; j++) {
            const char *name = fields[j].name;
            if (!strcmp(name, gCenterFieldOwnerId)) {
                owner = fields[j].number;
                hasOwner = 1;
            } else if (!strcmp(name, gCenterFieldType))
                kind = fields[j].number;
            else if (!strcmp(name, gCenterFieldIndex))
                slot = fields[j].number;
        }
        if (!hasOwner)
            continue;
        if (kind < 0 || slot < 0 || kind >= CENTER_CRATE_KINDS || slot >= CENTER_CRATE_SLOTS)
            continue;
        for (unsigned k = 0; k < gCenterWork->crates.count; k++) {
            if (owner == gCenterWork->crates.ownerIds[k]) {
                who = gCenterWork->crates.friends[k];
                break;
            }
        }
        if (who < 0)
            continue;
        CenterCrateSlot *record = &gCenterWork->crates.slots[who][kind][slot];
        record->exists = 1;
        for (int j = 0; j < CRATE_RECORD_FIELDS; j++) {
            const char *name = fields[j].name;
            if (!strcmp(name, gCenterFieldRecordId))
                record->recordId = fields[j].number;
            else if (!strcmp(name, gCenterFieldEnable))
                record->filled = fields[j].number;
            else if (!strcmp(name, gCenterFieldFileId))
                record->fileId = fields[j].number;
            else if (!strcmp(name, gCenterFieldHeader))
                MI_CpuCopy8(fields[j].data, gCenterWork->crates.headers[who][kind][slot], SAVE_HEADER_SIZE);
            else if (!strcmp(name, gCenterFieldFileSize))
                record->fileSize = fields[j].number;
            else if (!strcmp(name, gCenterFieldFileTime))
                record->createTime = fields[j].number;
            else if (!strcmp(name, gCenterFieldFileDownloads))
                record->downloads = fields[j].number;
        }
        u8 *header = gCenterWork->crates.headers[who][kind][slot];
        if (!IsCreationHeaderValid(header) || !IsCreationHeaderChecksumValid(header, scene->checksumWork))
            record->filled = 0;
    }
}
