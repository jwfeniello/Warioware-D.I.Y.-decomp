/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define VerifySaveRecordChecksum main_0202d2dc_usa_m2c_records_members_sweep_sp2p4_natural
#define gSaveMagic target_020b7c80
#define strncmp target_020ab684
#define ByteChecksum target_0202d3e8
/* NAMES END */
#include "wwdiy/save.h"

extern int gSaveMagic;                     /* "DSMIO_S" */
int strncmp(signed char *, int *, int);
unsigned int ByteChecksum(u8 *, unsigned int);

/* Where LoadLatestSave reads the checksum of a save record: the word at 0x10,
 * which is 0 while the checksum is computed. */
#define RECORD_CHECKSUM(record) ((record)->unknown0010)

/* Whether a save record read from the card is usable: the magic, the
 * checksum and a version of at least SAVE_VERSION. Also keeps the highest
 * version seen in SaveManager.newestVersion. */
int VerifySaveRecordChecksum(SaveManager *manager, SaveRecord *record) {
    unsigned int version;
    unsigned int seenVersion;
    unsigned int checksum;

    if (strncmp((signed char *)record->magic, &gSaveMagic, 8) != 0) {
        return 0;
    }
    checksum = RECORD_CHECKSUM(record);
    RECORD_CHECKSUM(record) = 0;
    if (checksum != ByteChecksum((u8 *)record, SAVE_RECORD_SIZE)) {
        return 0;
    }
    RECORD_CHECKSUM(record) = checksum;
    seenVersion = record->version;
    if (seenVersion > (unsigned int)manager->newestVersion) {
        manager->newestVersion = seenVersion;
    }
    version = record->version;
    if (version < SAVE_VERSION) {
        return 0;
    }
    manager->newestVersion = version;
    return 1;
}
