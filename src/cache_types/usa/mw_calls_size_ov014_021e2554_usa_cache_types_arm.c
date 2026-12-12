/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearRecordSlot ov014_021e2554_usa_cache_types
#define MemFill32 target_02095568
#define GetRecordSlotData target_02032274
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

 MemFill32();
extern unsigned char target_021b8e24;
extern s32 GetRecordSlotData();
extern s32 target_021b5d24;

s32 ClearRecordSlot(s32 arg0, s32 arg1) {
    if ((arg1 < 0) || (arg1 >= 4)) {
        return 0;
    }
    MemFill32(0, GetRecordSlotData((s32) &target_021b5d24, arg1), 0xC00U);
    *(&target_021b8e24 + arg1) = 0;
    return 1;
}
