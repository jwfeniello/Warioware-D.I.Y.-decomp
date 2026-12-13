/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTransferScrollDirection ov005_021f5d6c_usa_recovered_types
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 *target_021a2b90;

s32 GetTransferScrollDirection(void) {
    s32 temp_r1;
    s32 *temp_r0;
    s32 temp_r0_2;

    temp_r0 = (void *)((u8 *)target_021a2b90 + 0xf64);
    temp_r1 = M2C_FIELD(temp_r0, s32 *, 0xc);
    temp_r0_2 = M2C_FIELD(temp_r0, s32 *, 0x8);
    if (temp_r0_2 == temp_r1) {
        return 0;
    }
    if (temp_r0_2 < temp_r1) {
        return 2;
    }
    return 1;
}
