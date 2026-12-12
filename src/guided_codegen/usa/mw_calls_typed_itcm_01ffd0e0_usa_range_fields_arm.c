/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyMicrogameObjectVelocity itcm_01ffd0e0_usa_range_fields
#define UpdateAttachedObjectPositions target_01ffd420
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

void UpdateAttachedObjectPositions(void **, u8 *, M2C_UNK *);

void ApplyMicrogameObjectVelocity(u8 *arg0, s32 arg1) {
    s32 temp_r3;
    u32 temp_r2_2;
    u8 *temp_lr;
    void *temp_r2;

    temp_lr = arg0 + 0x50;
    temp_r3 = arg1 * 0x2A14;
    temp_r2 = temp_lr + temp_r3;
    if (*(temp_lr + temp_r3) == 0) {
        return;
    }
    M2C_FIELD(temp_r2, s32 *, 8) = (s32) (M2C_FIELD(temp_r2, s32 *, 8) + M2C_FIELD(temp_r2, s32 *, 0x48));
    M2C_FIELD(temp_r2, s32 *, 0xC) = (s32) (M2C_FIELD(temp_r2, s32 *, 0xC) + M2C_FIELD(temp_r2, s32 *, 0x4C));
    if ((s32) M2C_FIELD(temp_r2, s32 *, 8) > 0x04000000) {
        M2C_FIELD(temp_r2, s32 *, 8) = 0x04000000;
    }
    s32 field_value_17 = M2C_FIELD(temp_r2, s32 *, 8);
    if ((s32) field_value_17 < -0x04000000) {
        M2C_FIELD(temp_r2, s32 *, 8) = -0x04000000;
    }
    if ((s32) M2C_FIELD(temp_r2, s32 *, 0xC) > 0x04000000) {
        M2C_FIELD(temp_r2, s32 *, 0xC) = 0x04000000;
    }
    if ((s32) M2C_FIELD(temp_r2, s32 *, 0xC) < -0x04000000) {
        M2C_FIELD(temp_r2, s32 *, 0xC) = -0x04000000;
    }
    temp_r2_2 = M2C_FIELD((arg0 + temp_r3), u32 *, 0x68);
    switch (temp_r2_2) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
        UpdateAttachedObjectPositions((void **) arg0, (u8 *) arg1, NULL);
        return;
        return;
    }
    return;
}
