/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadFriendCrateRecords ov005_021ec540_usa_ReadTransferPageResults
#define strcmp target_020ab570
#define gCenterFieldType target_02203b20
#define gCenterFieldIndex target_02203b28
#define gCenterFieldOwnerId target_02203b30
#define gCenterFieldRecordId target_02203b38
#define gCenterFieldEnable target_02203b44
#define gCenterFieldFileId target_02203b68
#define gCenterFieldHeader target_02203b50
#define gCenterFieldFileSize target_02203b8c
#define gCenterFieldFileTime target_02203be0
#define gCenterFieldFileDownloads target_02203b9c
#define IsCreationHeaderValid target_0202da58
#define IsCreationHeaderChecksumValid target_0202d95c
#define MI_CpuCopy8 target_020956d8
/* NAMES END */
#include "wwdiy/center.h"
#define CRATE_RECORD_FIELDS 10
extern "C" {
extern CenterWork *gCenterWork;
/* Field names of "box_us_eu" */
extern const char gCenterFieldType[]; /* "m_type" */
extern const char gCenterFieldIndex[]; /* "m_index" */
extern const char gCenterFieldOwnerId[]; /* "ownerid" */
extern const char gCenterFieldRecordId[]; /* "recordid" */
extern const char gCenterFieldEnable[]; /* "m_enable" */
extern const char gCenterFieldFileId[]; /* "m_file_id" */
extern const char gCenterFieldHeader[]; /* "m_header" */
extern const char gCenterFieldFileSize[]; /* "m_file_id.size" */
extern const char gCenterFieldFileTime[]; /* "m_file_id.create_time" */
extern const char gCenterFieldFileDownloads[]; /* "m_file_id.downloads" */
int strcmp(const char *, const char *), IsCreationHeaderValid(u8 *),
    IsCreationHeaderChecksumValid(u8 *, u8 *);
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
