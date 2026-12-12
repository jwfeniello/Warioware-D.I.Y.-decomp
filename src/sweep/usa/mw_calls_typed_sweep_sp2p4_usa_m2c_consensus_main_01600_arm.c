/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectScriptAndLoadRecord main_02034c58_usa_m2c_consensus_sweep_sp2p4_byte
#define PushScriptCallFrame main_02034fbc_usa_m2c_consensus_sweep_sp2p4_byte
#define CopyRecord target_02034ca8
#define LoadScriptTableAndCountEntries target_02034a4c
#define LoadScriptMessageBank target_02034acc
#define PopScriptCallStack target_0203502c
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
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020c975c;
s32 * CopyRecord(s32 *, s32 *);
void LoadScriptTableAndCountEntries(void *);
void LoadScriptMessageBank(void *);
void PopScriptCallStack(void *);

void SelectScriptAndLoadRecord(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0xD0) = arg1;
    M2C_FIELD(arg0, s32 *, 0xD4) = 0;
    M2C_FIELD(arg0, s32 *, 0xCC) = 0;
    LoadScriptTableAndCountEntries(arg0);
    CopyRecord(((void *)arg0) + 8, (s32 *) ((M2C_FIELD(arg0, s32 *, 0xD4) * 0x44) + M2C_FIELD(arg0, s32 *, 4)));
    LoadScriptMessageBank(arg0);
    M2C_FIELD(&target_020c975c, s8 *, 0x78) = 0;
}

void PushScriptCallFrame(void *arg0, s32 arg1) {
    s32 temp_r2;

    temp_r2 = M2C_FIELD(arg0, s32 *, 0xCC);
    if (temp_r2 < 8) {
        M2C_FIELD((arg0 + (temp_r2 * 8)), s32 *, 0x8C) = (s32) M2C_FIELD(arg0, s32 *, 0xD0);
        M2C_FIELD((arg0 + (M2C_FIELD(arg0, s32 *, 0xCC) * 8)), s32 *, 0x90) = (s32) M2C_FIELD(arg0, s32 *, 0xD4);
        M2C_FIELD(arg0, s32 *, 0xCC) = (s32) (M2C_FIELD(arg0, s32 *, 0xCC) + 1);
        M2C_FIELD(arg0, s32 *, 0xD0) = arg1;
        M2C_FIELD(arg0, s32 *, 0xD4) = 0;
        LoadScriptTableAndCountEntries(arg0);
        CopyRecord(((void *)arg0) + 8, (s32 *) ((M2C_FIELD(arg0, s32 *, 0xD4) * 0x44) + M2C_FIELD(arg0, s32 *, 4)));
        return;
    }
    PopScriptCallStack(arg0);
}

