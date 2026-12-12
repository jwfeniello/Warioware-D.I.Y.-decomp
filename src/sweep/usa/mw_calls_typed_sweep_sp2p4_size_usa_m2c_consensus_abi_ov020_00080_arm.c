/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectNextRoundEntry ov020_021e4e28_usa_m2c_consensus_abi_sweep_sp2p4_natural_s
#define SelectMixedRoundEntry target_021e7234
#define ClampInt_021e4fac target_021e4fac
#define SelectIntroductoryPresetRound target_021e50ac
#define SelectRoundEntry target_021e54ac
#define SelectPresetRoundEntry_021e582c target_021e582c
#define SelectPresetRoundEntry_021e5bf8 target_021e5bf8
#define SelectPresetRoundEntry_021e5fc4 target_021e5fc4
#define SelectBankRoundEntry target_021e6390
#define SelectAllPresetRoundEntry target_021e667c
#define SelectPresetRoundEntry_021e6e74 target_021e6e74
#define SelectUnlockedRoundEntry target_021e6f9c
#define SelectFastRoundEntry target_021e70f8
#define SelectMixedPresetEntry target_021e7480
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
extern s32 target_020c0b70;
extern u32 target_021a2c38;
extern u32 target_021a2c78;
void ClampInt_021e4fac(s32 *, s32, s32);
void SelectIntroductoryPresetRound(void *);
void SelectRoundEntry(void *);
void SelectPresetRoundEntry_021e582c(void *);
void SelectPresetRoundEntry_021e5bf8(void *);
void SelectPresetRoundEntry_021e5fc4(void *);
void SelectBankRoundEntry(void *);
void SelectAllPresetRoundEntry(void *);
void SelectPresetRoundEntry_021e6e74(void *);
void SelectUnlockedRoundEntry(void *);
void SelectFastRoundEntry(void *);
void SelectMixedRoundEntry(void *);
void SelectMixedPresetEntry(void *);

void SelectNextRoundEntry(void *arg0) {
    void *temp_r2;

    M2C_FIELD(arg0, s8 *, 4) = 0;
    M2C_FIELD(arg0, s8 *, 5) = 0;
    M2C_FIELD(arg0, s8 *, 6) = 0;
    temp_r2 = M2C_FIELD(arg0, void **, 0);
    if (temp_r2 == NULL) {
        return;
    }
    switch ((s32) target_021a2c38) {
    case 10:
    case 2:
        switch (target_021a2c78) {
        default:
            break;
        case 0:
            SelectIntroductoryPresetRound(arg0);
            break;
        case 1:
            SelectRoundEntry(arg0);
            break;
        case 2:
            SelectPresetRoundEntry_021e582c(arg0);
            break;
        case 3:
            SelectPresetRoundEntry_021e5bf8(arg0);
            break;
        case 4:
            SelectPresetRoundEntry_021e5fc4(arg0);
            break;
        case 5:
            SelectAllPresetRoundEntry(arg0);
            break;
        case 6:
            SelectPresetRoundEntry_021e6e74(arg0);
            break;
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            SelectBankRoundEntry(arg0);
            break;
        case 14:
            SelectUnlockedRoundEntry(arg0);
            break;
        case 15:
            SelectFastRoundEntry(arg0);
            break;
        case 18:
            SelectMixedRoundEntry(arg0);
            break;
        case 19:
            SelectMixedPresetEntry(arg0);
            break;
        case 20:
            SelectMixedRoundEntry(arg0);
            break;
        }
        break;
    case 3:
        if (M2C_FIELD(temp_r2, s32 *, 0x411F8) != 0) {
            target_020c0b70 += 0x3C;
        }
        break;
    case 0:
        if (M2C_FIELD(temp_r2, s32 *, 0x411F8) != 0) {
            target_020c0b70 += 5;
        }
        break;
    }
    ClampInt_021e4fac(&target_020c0b70, 0x78, 0x12C);
}

