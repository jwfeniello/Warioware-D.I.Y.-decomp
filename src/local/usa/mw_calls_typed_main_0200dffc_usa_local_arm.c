/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateWidgetAbsolutePosition main_0200dffc_usa_local
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

void UpdateWidgetAbsolutePosition(void *arg0) {
    s32 var_r1;
    void *temp_r1;

    temp_r1 = M2C_FIELD(arg0, void **, 8);
    if (temp_r1 != NULL) {
        M2C_FIELD(arg0, s16 *, 0x10) = (s16) (M2C_FIELD(arg0, s16 *, 0x38) + (M2C_FIELD(temp_r1, s16 *, 0x10) + M2C_FIELD(arg0, s16 *, 0x14)));
        var_r1 = M2C_FIELD(arg0, s16 *, 0x3A) + (M2C_FIELD(M2C_FIELD(arg0, void **, 8), s16 *, 0x12) + M2C_FIELD(arg0, s16 *, 0x16));
    } else {
        M2C_FIELD(arg0, s16 *, 0x10) = (s16) (M2C_FIELD(arg0, s16 *, 0x14) + M2C_FIELD(arg0, s16 *, 0x38));
        var_r1 = M2C_FIELD(arg0, s16 *, 0x16) + M2C_FIELD(arg0, s16 *, 0x3A);
    }
    M2C_FIELD(arg0, s16 *, 0x12) = var_r1;
}

