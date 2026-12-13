/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTransferRecordSlotAtOffset ov005_021f5b68_usa_tables
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_02203aec;
extern s8 *target_021a2b90;

s32 GetTransferRecordSlotAtOffset(void *arg0, s32 arg1) {
    s32 temp_r1;

    temp_r1 = arg1 + (M2C_FIELD(target_021a2b90, s32 *, 0xF68) * ((s8 *)&target_02203aec)[M2C_FIELD(target_021a2b90, s32 *, 0xF64)]);
    if ((temp_r1 < 0) || (temp_r1 >= (s32) M2C_FIELD(target_021a2b90, s32 *, 0xF9C))) {
        return 0;
    }
    return (s32) M2C_FIELD(&target_021a2b90[temp_r1], u8 *, 0xFA0);
}

