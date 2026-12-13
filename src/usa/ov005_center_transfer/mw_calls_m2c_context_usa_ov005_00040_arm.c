/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearThreeWords ov005_021e3bf0_usa_context
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

void ClearThreeWords(s32 *arg0) {
    u32 var_r2;

    var_r2 = 0;
    do {
        arg0[var_r2] = 0;
        var_r2 += 1;
    } while (var_r2 < 3U);
}

