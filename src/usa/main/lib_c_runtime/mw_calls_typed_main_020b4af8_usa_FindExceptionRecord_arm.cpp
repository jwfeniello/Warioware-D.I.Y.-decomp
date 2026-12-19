/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindExceptionRecord main_020b4af8_usa_FindExceptionRecord
#define DecodeUnsignedNumber target_020b4a08
#define __FindExceptionTable target_020b6768
#define BinarySearch target_020b4a94
#define SkipExceptionRecordHeader target_020b6788
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern "C" {
int __FindExceptionTable(UnwindInfo *info, u8 *address);
ExceptionTableEntry *BinarySearch(ExceptionTableEntry *table, int count, u8 *address);
u8 *SkipExceptionRecordHeader(u8 *record);
u8 *DecodeUnsignedNumber(u8 *data, unsigned *number);
}

/* Finds the exception data for an address in the program: the record of the
 * function and, in its list of ranges, the first action for that place. Both
 * stay NULL when there is nothing to do there. */
extern "C" void FindExceptionRecord(u8 *address, UnwindInfo *info) {
    info->record = NULL;
    info->action = NULL;
    if (!__FindExceptionTable(info, address)) {
        return;
    }
    ExceptionTableEntry *entry = BinarySearch(info->table, info->tableEnd - info->table, address);
    if (!entry) {
        return;
    }
    info->record = (entry->size & 1) ? (u8 *)&entry->record : entry->record;
    info->function = entry->start;
    unsigned wanted = address - entry->start;
    u8 *data = SkipExceptionRecordHeader(info->record);
    unsigned position = 0;
    unsigned gap;                  /* from the end of the range before; 0 ends the list */
    unsigned length;
    unsigned action;               /* offset in the record */
    for (;;) {
        data = DecodeUnsignedNumber(data, &gap);
        if (!gap) {
            return;
        }
        data = DecodeUnsignedNumber(data, &length);
        data = DecodeUnsignedNumber(data, &action);
        position += gap;
        if (wanted < position) {
            return;
        }
        position += length;
        if (wanted <= position) {
            info->action = info->record + action;
            return;
        }
    }
}
