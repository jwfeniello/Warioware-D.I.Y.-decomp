/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemCopyAsm target_020956d8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK MemCopyAsm();
extern M2C_UNK target_0224f604;
extern M2C_UNK target_0224f618;

s32 ov030_02211dfc_usa_field_widths(s8 *arg0, void *arg1, s32 arg2) {
    M2C_UNK (*temp_r7)(M2C_UNK *, s8 *, M2C_UNK);
    s8 *temp_r0;

    temp_r7 = M2C_FIELD(arg0, M2C_UNK (**)(M2C_UNK *, s8 *, M2C_UNK), 0x1014);
    s8 *(*allocate)(M2C_UNK *,s32) = M2C_FIELD(arg0, s8 *(**)(M2C_UNK *, s32), 0x1010);
    if (arg2 <= 0) {
        return 0;
    }
    temp_r0 = allocate(&target_0224f618, M2C_FIELD(arg1, u32 *, 0xC) + arg2);
    if (temp_r0 == NULL) {
        return 0;
    }
    MemCopyAsm(M2C_FIELD(arg1, s8 **, 0), temp_r0, M2C_FIELD(arg1, u32 *, 0xC));
    temp_r7(&target_0224f604, M2C_FIELD(arg1, s8 **, 0), 0);
    if (temp_r0 == NULL) {
        return 0;
    }
    M2C_FIELD(arg1, s32 *, 4) = (s32) (M2C_FIELD(arg1, s32 *, 4) + (temp_r0 - M2C_FIELD(arg1, s8 **, 0)));
    M2C_FIELD(arg1, u32 *, 0xC) = (u32) (M2C_FIELD(arg1, u32 *, 0xC) + arg2);
    M2C_FIELD(arg1, s8 **, 0) = temp_r0;
    M2C_FIELD(arg1, s8 **, 8) = &temp_r0[M2C_FIELD(arg1, u32 *, 0xC)];
    return 1;
}
