/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetBlockSizeClamped main_02018b30_usa_operand_order
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

void SetBlockSizeClamped(void *arg0, u32 sp4) {

    u32 *var_r1;

    if (sp4 < (u32) M2C_FIELD(arg0, u32 *, 8)) {
        var_r1 = &sp4;
    } else {
        var_r1 = arg0 + 8;
    }
    M2C_FIELD(arg0, u32 *, 0xC) = (u32) *var_r1;
}
