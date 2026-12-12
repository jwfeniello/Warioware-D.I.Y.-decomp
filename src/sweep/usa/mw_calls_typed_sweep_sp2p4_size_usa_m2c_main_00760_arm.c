/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetChannelSlotArray main_0201aef4_usa_m2c_sweep_sp2p4_byte_s
#define ClearChannelEntryStruct target_0201aed4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 ClearChannelEntryStruct();

void ResetChannelSlotArray(s32 *arg0) {
    s32 var_r6;

    var_r6 = 0;
    do {
        ClearChannelEntryStruct(arg0, (var_r6 * 0xC) + (((void *)arg0) + 0x28));
        var_r6 += 1;
    } while (var_r6 < 0x20);
    M2C_FIELD(arg0, s32 *, 0x1A8) = 0;
}

