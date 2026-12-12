/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CanUseSelectedMenuEntry ov002_021ec65c_usa_linear_guards
#define ClearSaveRecordIfEnabled target_0202878c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern s32 ClearSaveRecordIfEnabled(void *, void *, s32);
extern u8 target_021a5d24[];

s32 CanUseSelectedMenuEntry(void * arg0) {
    u32 value0;
    s32 result1;
    u8 value2;
    if (((u32)(((u32)target_021a5d24)) == (u32)(0))) {
        return 0;
    }
    value0 = *(u32 *)((((u32)arg0) + 0x21b08));
    result1 = ClearSaveRecordIfEnabled((void *)(value0), (void *)(((u32)target_021a5d24)), 1);
    if (((u32)(result1) == (u32)(0))) {
        value2 = *(u8 *)((((u32)target_021a5d24) + 0xe8));
        if (((u32)(value2) != (u32)(0))) {
            return 0;
        }
    }
    return 1;
}

