/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsifree target_0205122c
#define FreeEntryListWithCallbacks target_0204f7b8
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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
M2C_UNK FreeEntryListWithCallbacks();
M2C_UNK gsifree();
M2C_UNK target_02067160();
M2C_UNK target_0206723c();
M2C_UNK target_0206a260();
extern M2C_UNK target_020c4b78;
extern s8 target_020c4a08;
extern s8 target_020c4a2c;
extern s8 target_020c4bb8;
extern s8 target_020c4bc4;
s32 target_020607d0();
s32 target_02066fe0();
s32 target_02067394();
void target_02060b9c();
void target_02060bcc();

s32 main_02060814_usa_m2c_abi_sweep_sp2p4_byte(s32 **arg0, s32 arg1, s32 arg2) {
    void *sp0;
    s32 *temp_r1;
    s32 *temp_r1_2;
    s32 *temp_r4;
    s32 temp_r5;
    s32 temp_r5_2;

    temp_r4 = *arg0;
    if (target_02066fe0(arg0, arg1, &sp0) == 0) {
        target_0206a260(arg0, &target_020c4b78);
        return 2;
    }
    if (arg2 == 1) {
        target_02060b9c(arg0, ((void *)temp_r4) + 0x210, &target_020c4bb8);
        target_02060b9c(arg0, ((void *)temp_r4) + 0x210, &target_020c4a08);
        target_02060bcc(arg0, ((void *)temp_r4) + 0x210, M2C_FIELD(temp_r4, s32 *, 0x198));
        target_02060b9c(arg0, ((void *)temp_r4) + 0x210, &target_020c4bc4);
        target_02060bcc(arg0, ((void *)temp_r4) + 0x210, M2C_FIELD(sp0, s32 *, 0));
        target_02060b9c(arg0, ((void *)temp_r4) + 0x210, &target_020c4a2c);
    }
    temp_r1 = M2C_FIELD(sp0, s32 **, 8);
    if (temp_r1 != NULL) {
        temp_r5 = M2C_FIELD(temp_r1, s32 *, 0);
        gsifree(M2C_FIELD(temp_r1, s32 **, 8));
        M2C_FIELD(M2C_FIELD(sp0, s32 **, 8), s32 *, 8) = 0;
        gsifree(M2C_FIELD(M2C_FIELD(sp0, s32 **, 8), s32 **, 0xC));
        M2C_FIELD(M2C_FIELD(sp0, s32 **, 8), s32 *, 0xC) = 0;
        gsifree(M2C_FIELD(sp0, s32 **, 8));
        M2C_FIELD(sp0, s32 **, 8) = NULL;
        if (target_02067394(sp0) != 0) {
            target_02067160(arg0, sp0);
        }
        M2C_FIELD(temp_r4, s32 *, 0x5D0) = (s32) (M2C_FIELD(temp_r4, s32 *, 0x5D0) - 1);
        target_0206723c(arg0, target_020607d0, temp_r5);
    }
    temp_r1_2 = M2C_FIELD(sp0, s32 **, 0xC);
    if (temp_r1_2 != NULL) {
        temp_r5_2 = M2C_FIELD(temp_r1_2, s32 *, 0);
        gsifree(M2C_FIELD(temp_r1_2, s32 **, 8));
        M2C_FIELD(M2C_FIELD(sp0, s32 **, 0xC), s32 *, 8) = 0;
        gsifree(M2C_FIELD(M2C_FIELD(sp0, s32 **, 0xC), s32 **, 0xC));
        M2C_FIELD(M2C_FIELD(sp0, s32 **, 0xC), s32 *, 0xC) = 0;
        gsifree(M2C_FIELD(M2C_FIELD(sp0, s32 **, 0xC), s32 **, 0x10));
        M2C_FIELD(M2C_FIELD(sp0, s32 **, 0xC), s32 *, 0x10) = 0;
        gsifree(M2C_FIELD(M2C_FIELD(sp0, s32 **, 0xC), s32 **, 0x14));
        M2C_FIELD(M2C_FIELD(sp0, s32 **, 0xC), s32 *, 0x14) = 0;
        gsifree(M2C_FIELD(sp0, s32 **, 0xC));
        M2C_FIELD(sp0, s32 **, 0xC) = NULL;
        if (M2C_FIELD(M2C_FIELD(sp0, s32 **, 0xC), s32 *, 0x38) != 0) {
            FreeEntryListWithCallbacks();
            M2C_FIELD(M2C_FIELD(sp0, s32 **, 0xC), s32 *, 0x38) = 0;
        }
        if (target_02067394(sp0) != 0) {
            target_02067160(arg0, sp0);
        }
        M2C_FIELD(temp_r4, s32 *, 0x5D0) = (s32) (M2C_FIELD(temp_r4, s32 *, 0x5D0) - 1);
        target_0206723c(arg0, target_020607d0, temp_r5_2);
    }
    return 0;
}

