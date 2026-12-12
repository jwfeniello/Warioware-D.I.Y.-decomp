/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsAtLeast0xF0000 ov020_021df304_usa_context
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

s32 IsAtLeast0xF0000(s32 arg0, s32 arg1) {
    if (arg1 >= 0xF0000) {
        return 1;
    }
    return 0;
}

