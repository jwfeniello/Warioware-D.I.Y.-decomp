/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetMenuEntryStatusByKind ov002_021ebd1c_usa_recovered_types
#define GetMenuEntryStatus target_0202a48c
#define GetSaveRecordTableEntry target_0202a41c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

s32 GetSaveRecordTableEntry();
s32 GetMenuEntryStatus();

s32 GetMenuEntryStatusByKind(s32 arg0, s32 arg1, u32 arg2, s32 arg3) {
    s32 var_r0;

    switch (arg1) {
    case 0:
        if (GetSaveRecordTableEntry(arg0, arg2, arg3) != 0) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        return var_r0;
    case 1:
        if (GetMenuEntryStatus(arg0, arg2, arg3) == 1) {
            return 1;
        }
        if (GetMenuEntryStatus(arg0, arg2, arg3) == 2) {
            return 1;
        }
    default:
        return 0;
    }
}
