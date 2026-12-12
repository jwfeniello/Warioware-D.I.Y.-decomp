/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PackByteIntoHalfword main_0201a6dc_usa_semantic_lines
#define ByteSwap16 target_02019234_a2
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;

u16  ByteSwap16(u16, s32);

void PackByteIntoHalfword(u16 *arg0, u16 *arg1, s32 arg2) {
    s32 temp_r1;
    s32 temp_r1_2;
    s32 var_r0;

    temp_r1 = *arg1;
    if (arg2 != 0) {
        temp_r1_2 = temp_r1 & ~0xFF;
        *arg1 = temp_r1_2;
        u32 call_value_9_0 = (u32)((u16) (*arg0 << 8));
        var_r0 = *arg1 | ByteSwap16(call_value_9_0, (s32) temp_r1_2);
    } else {
        *arg1 = temp_r1 & ~0xFF00;
        var_r0 = *arg1 | (u16) (*arg0 << 8);
    }
    *arg1 = var_r0;
}

