/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitBothTrackEntries main_020304f0_usa_related_routine
#define InitTrackEntries target_0202e688
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

 InitTrackEntries();

void InitBothTrackEntries(s32 arg0) {
    s32 var_r6;

    var_r6 = 0;
    do {
        InitTrackEntries((var_r6 * 0x114) + ((s32)((u8*)arg0+0xb95a)+7));
        var_r6 += 1;
    } while (var_r6 < 2);
}
