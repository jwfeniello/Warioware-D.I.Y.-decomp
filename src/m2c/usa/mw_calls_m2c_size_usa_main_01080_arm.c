/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CompareSaveRecordEntries main_02024fd8_usa_m2c
#define MemCopyAsm target_020956d8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))


 MemCopyAsm();

void CompareSaveRecordEntries(void *arg0) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r1;
    s32 temp_r1_2;
    s32 temp_r1_3;
    s32 temp_r1_4;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x7C);
    if ((temp_r0 != 0) && (temp_r1 = M2C_FIELD(arg0, s32 *, 0x31CC), (temp_r1 != 0))) {
        MemCopyAsm(temp_r0, temp_r1, M2C_FIELD(arg0, s32 *, 0x8C) * 0xC);
    }
    temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x80);
    if ((temp_r0_2 != 0) && (temp_r1_2 = M2C_FIELD(arg0, s32 *, 0x31D0), (temp_r1_2 != 0))) {
        MemCopyAsm(temp_r0_2, temp_r1_2, M2C_FIELD(arg0, s32 *, 0x8C) * 4);
    }
    temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x84);
    if ((temp_r0_3 != 0) && (temp_r1_3 = M2C_FIELD(arg0, s32 *, 0x31D4), (temp_r1_3 != 0))) {
        MemCopyAsm(temp_r0_3, temp_r1_3, M2C_FIELD(arg0, s32 *, 0x8C));
    }
    temp_r0_4 = M2C_FIELD(arg0, s32 *, 0x88);
    if ((temp_r0_4 != 0) && (temp_r1_4 = M2C_FIELD(arg0, s32 *, 0x31D8), (temp_r1_4 != 0))) {
        MemCopyAsm(temp_r0_4, temp_r1_4, M2C_FIELD(arg0, s32 *, 0x8C) * M2C_FIELD(arg0, s32 *, 0x1C));
    }
    if (M2C_FIELD(arg0, u8 *, 3) != 0) {
        M2C_FIELD(arg0, u8 *, 0x31F8) = (u8) M2C_FIELD(arg0, u8 *, 2);
        M2C_FIELD(arg0, u8 *, 3) = 0U;
    }
}

