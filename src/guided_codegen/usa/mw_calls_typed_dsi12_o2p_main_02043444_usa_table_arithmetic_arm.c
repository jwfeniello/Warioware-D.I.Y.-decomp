/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyTileRowsAndClearPadding main_02043444_usa_table_arithmetic
#define MemCopy32 target_020955c4
#define MemFill32 target_02095568
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

void MemFill32(s32, void *, u32);
void MemCopy32(u32 *, s32, u32);

void CopyTileRowsAndClearPadding(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u8 arg5, s32 arg6, u8 arg7) {
    s32 temp_r0;
    s32 temp_r4;

    if ((u32) arg7 > 3U) {
        MemCopy32((u32 *)((arg1 + arg6) - 0x20), arg0 + arg4, 0x20U);
    }
    temp_r4 = arg0 + arg3;
    MemCopy32((u32 *)(arg1 + arg6), temp_r4, 0x20U);
    temp_r0 = arg7 % 8;
    if (temp_r0 <= 0) {
        return;
    }
    MemFill32(0, (void *)(temp_r4 + 0x20), (8 - temp_r0) << 5);
}
