/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteSaveRecordToCard main_0202c600_usa_m2c_sweep_sp2p4_natural_o2p
#define WriteSaveRecord main_0202c6c4_usa_m2c_sweep_sp2p4_natural_o2p
#define WriteSaveRecordWithChecksum main_0202c7a0_usa_m2c_sweep_sp2p4_natural_o2p
#define WriteSaveRecordWithGroupSlots main_0202c854_usa_m2c_sweep_sp2p4_natural_o2p
#define GetSaveRecordSize target_0202d410
#define StartCardLoadThread target_020074dc
#define DC_FlushRange target_02093e28
#define GetSaveBlockOffset target_020285b4
#define ComputeRecordChecksum target_0202d8dc
#define ComputeSaveRecordChecksum target_0202d914
#define FillEmptyGroupSlots target_020289f0
#define SetMenuSlotHalfword target_0202a434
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
M2C_UNK StartCardLoadThread();
M2C_UNK FillEmptyGroupSlots();
M2C_UNK SetMenuSlotHalfword();
M2C_UNK DC_FlushRange();
extern M2C_UNK target_0219f920;
s32 GetSaveBlockOffset();
s32 GetSaveRecordSize();
void ComputeRecordChecksum();
void ComputeSaveRecordChecksum();

void WriteSaveRecordToCard(void *arg0, u8 arg1, s32 arg2) {
    s32 temp_r7;
    void *temp_r8;

    if (M2C_FIELD(arg0, s32 *, 0x28B24) == -1) {
        return;
    }
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x28B2C), s16 *, 0) = 0x11;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x28B2C), s16 *, 2) = 0x11;
    ComputeRecordChecksum(M2C_FIELD(arg0, void **, 0x28B2C));
    ComputeSaveRecordChecksum(M2C_FIELD(arg0, void **, 0x28B2C));
    temp_r8 = M2C_FIELD(arg0, void **, 0x28B2C);
    DC_FlushRange((s32) temp_r8, GetSaveRecordSize(arg1));
    temp_r7 = GetSaveBlockOffset(arg1, (u8) M2C_FIELD(arg0, s32 *, 0x28B24));
    StartCardLoadThread(&target_0219f920, temp_r7, (s32) temp_r8, GetSaveRecordSize(arg1));
    M2C_FIELD(((arg1 * 0xB6) + (s32) arg0 + (arg2 * 2)), s16 *, 0x6E0) = (s16) (M2C_FIELD(arg0, s32 *, 0x28B24) + 1);
}

void WriteSaveRecord(void *arg0, u8 arg1) {
    s32 temp_r6;
    void *temp_r7;

    if (M2C_FIELD(arg0, s32 *, 0x28B24) == -1) {
        return;
    }
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x28B2C), s16 *, 0) = 0x11;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x28B2C), s16 *, 2) = 0x11;
    ComputeRecordChecksum(M2C_FIELD(arg0, void **, 0x28B2C));
    ComputeSaveRecordChecksum(M2C_FIELD(arg0, void **, 0x28B2C));
    temp_r7 = M2C_FIELD(arg0, void **, 0x28B2C);
    DC_FlushRange((s32) temp_r7, GetSaveRecordSize(arg1));
    temp_r6 = GetSaveBlockOffset(arg1, (u8) M2C_FIELD(arg0, s32 *, 0x28B24));
    StartCardLoadThread(&target_0219f920, temp_r6, (s32) temp_r7, GetSaveRecordSize(arg1));
    M2C_FIELD(((arg1 * 6) + (s32) arg0 + (M2C_FIELD((arg0 + (arg1 * 4)), s32 *, 0x28B3C) * 2)), s16 *, 0x93E) = (s16) (M2C_FIELD(arg0, s32 *, 0x28B24) + 1);
    FillEmptyGroupSlots(arg0, arg1, M2C_FIELD(arg0, s32 *, 0x28B24));
}

void WriteSaveRecordWithChecksum(void *arg0, u8 arg1) {
    s32 temp_r6;
    void *temp_r7;

    if (M2C_FIELD(arg0, s32 *, 0x28B24) == -1) {
        return;
    }
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x28B2C), s16 *, 0) = 0x11;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x28B2C), s16 *, 2) = 0x11;
    ComputeRecordChecksum(M2C_FIELD(arg0, void **, 0x28B2C));
    ComputeSaveRecordChecksum(M2C_FIELD(arg0, void **, 0x28B2C));
    temp_r7 = M2C_FIELD(arg0, void **, 0x28B2C);
    DC_FlushRange((s32) temp_r7, GetSaveRecordSize(arg1));
    temp_r6 = GetSaveBlockOffset(arg1, (u8) M2C_FIELD(arg0, s32 *, 0x28B24));
    StartCardLoadThread(&target_0219f920, temp_r6, (s32) temp_r7, GetSaveRecordSize(arg1));
    FillEmptyGroupSlots(arg0, arg1, M2C_FIELD(arg0, s32 *, 0x28B24));
}

void WriteSaveRecordWithGroupSlots(void *arg0, u8 arg1) {
    s32 temp_r6;
    void *temp_r7;

    if (M2C_FIELD(arg0, s32 *, 0x28B24) == -1) {
        return;
    }
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x28B2C), s16 *, 0) = 0x11;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x28B2C), s16 *, 2) = 0x11;
    ComputeRecordChecksum(M2C_FIELD(arg0, void **, 0x28B2C));
    ComputeSaveRecordChecksum(M2C_FIELD(arg0, void **, 0x28B2C));
    temp_r7 = M2C_FIELD(arg0, void **, 0x28B2C);
    DC_FlushRange((s32) temp_r7, GetSaveRecordSize(arg1));
    temp_r6 = GetSaveBlockOffset(arg1, (u8) M2C_FIELD(arg0, s32 *, 0x28B24));
    StartCardLoadThread(&target_0219f920, temp_r6, (s32) temp_r7, GetSaveRecordSize(arg1));
    SetMenuSlotHalfword(arg0, arg1, M2C_FIELD((arg0 + (arg1 * 4)), s32 *, 0x28B48), (u16) (M2C_FIELD(arg0, s32 *, 0x28B24) + 1));
    FillEmptyGroupSlots(arg0, arg1, M2C_FIELD(arg0, s32 *, 0x28B24));
}

