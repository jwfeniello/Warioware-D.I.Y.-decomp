/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindExceptionRecord main_020b4af8_usa_FindExceptionRecord
#define DecodeUnsignedNumber target_020b4a08
#define __FindExceptionTable target_020b6768
#define BinarySearch target_020b4a94
#define SkipExceptionRecordHeader target_020b6788
/* NAMES END */
typedef unsigned char u8;

struct Entry {
    u8 *start;
    unsigned length;
    u8 *record;
};

struct Info {
    u8 *start, *record, *handler;
    Entry *begin, *end;
};

extern "C" int __FindExceptionTable(Info *, u8 *);
extern "C" Entry *BinarySearch(Entry *, int, u8 *);
extern "C" u8 *SkipExceptionRecordHeader(u8 *), *DecodeUnsignedNumber(u8 *, unsigned *);

extern "C" void FindExceptionRecord(u8 *pc, Info *info) {
    info->record = 0;
    info->handler = 0;
    if (!__FindExceptionTable(info, pc))
        return;
    Entry *entry = BinarySearch(info->begin, info->end - info->begin, pc);
    if (!entry)
        return;
    info->record = (entry->length & 1) ? (u8 *)&entry->record : entry->record;
    info->start = entry->start;
    unsigned where = pc - entry->start;
    u8 *data = SkipExceptionRecordHeader(info->record);
    unsigned position = 0, delta, length, handler;
    for (;;) {
        data = DecodeUnsignedNumber(data, &delta);
        if (!delta)
            return;
        data = DecodeUnsignedNumber(data, &length);
        data = DecodeUnsignedNumber(data, &handler);
        position += delta;
        if (where < position)
            return;
        position += length;
        if (where <= position) {
            info->handler = info->record + handler;
            return;
        }
    }
}
