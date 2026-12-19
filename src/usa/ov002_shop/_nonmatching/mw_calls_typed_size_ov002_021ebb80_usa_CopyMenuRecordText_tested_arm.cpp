/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyMenuRecordText ov002_021ebb80_usa_CopyMenuRecordText
#define gSaveWorkBuffer target_021a5d24
#define gSaveManager target_021a2d24
#define LoadCreationHeader target_0202bddc
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gSaveWorkBuffer[], gSaveManager[];
int LoadCreationHeader(u8 *, u8 *, int, int, int);
}

extern "C" int CopyMenuRecordText(void *, u8 *entry, int group, int slot) {
    if (!entry)
        return 0;
    int id = (signed char)entry[1];
    if (id != -1) {
        u8 *record = gSaveWorkBuffer;
        if (LoadCreationHeader(gSaveManager, record, group, slot, id)) {
            {
                record[52] = 0;
                u8 *src = record + 28;
                if ((int)src) {
                    for (int i = 0; i < 25; i++)
                        (entry + i)[4] = *src++;
                }
            }
            {
                record[90] = 0;
                u8 *src = record + 72;
                if ((int)src) {
                    for (int i = 0; i < 19; i++)
                        (entry + i)[29] = *src++;
                }
            }
        } else
            return 1;
    }
    return 0;
}