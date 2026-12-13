/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearAllChannelEntries main_0201c3c8_usa_m2c_sweep_sp2p4_byte_s
#define ClearChannelEntry target_0201c3ac
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

 ClearChannelEntry();

void ClearAllChannelEntries(void *arg0) {
    s32 var_r5;

    var_r5 = 0;
    do {
        ClearChannelEntry(arg0, ((void *)arg0) + 0x1634 + (var_r5 * 0x10));
        var_r5 += 1;
    } while (var_r5 < 0xA);
}

