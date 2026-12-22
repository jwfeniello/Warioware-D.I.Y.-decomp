#include "wwdiy/center.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/ov005_center_transfer.h"
#define CRATE_RECORD_FIELDS 10
extern "C" {
extern CenterWork *gCenterWork;
extern const char gCenterFieldFileId[]; /* "m_file_id" */
int strcmp(const char *, const char *), IsCreationHeaderChecksumValid(u8 *, u8 *);
void MI_CpuCopy8(void *, void *, int);
}

/* Callback of the storage service: the records of the player's own crate,
 * one per slot (m_type the kind, m_index the slot). A slot whose header is
 * not valid counts as empty. */
extern "C" void ReadOwnCrateRecords(int count, CenterField **records, CenterScene *scene) {
    if (count < 0 || count > CENTER_CRATE_RECORDS)
        return;
    for (int i = 0; i < count; i++) {
        CenterField *fields = records[i];
        int kind = -1, slot = -1;
        for (int j = 0; j < CRATE_RECORD_FIELDS; j++) {
            const char *name = fields[j].name;
            if (!strcmp(name, gCenterFieldType))
                kind = fields[j].number;
            else if (!strcmp(name, gCenterFieldIndex))
                slot = fields[j].number;
        }
        if (kind < 0 || slot < 0 || kind >= CENTER_CRATE_KINDS || slot >= CENTER_CRATE_SLOTS)
            continue;
        CenterCrateSlot *record = &gCenterWork->ownSlots[kind][slot];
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
                MI_CpuCopy8(fields[j].data, gCenterWork->ownHeaders[kind][slot], SAVE_HEADER_SIZE);
            else if (!strcmp(name, gCenterFieldFileSize))
                record->fileSize = fields[j].number;
            else if (!strcmp(name, gCenterFieldFileTime))
                record->createTime = fields[j].number;
            else if (!strcmp(name, gCenterFieldFileDownloads))
                record->downloads = fields[j].number;
        }
        u8 *header = gCenterWork->ownHeaders[kind][slot];
        if (!IsCreationHeaderValid(header) || !IsCreationHeaderChecksumValid(header, scene->checksumWork))
            record->filled = 0;
    }
}
