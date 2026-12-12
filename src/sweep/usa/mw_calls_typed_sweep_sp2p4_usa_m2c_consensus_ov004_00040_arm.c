/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfirmEntriesState ov004_021e6478_usa_m2c_consensus_sweep_sp2p4_byte
#define SelectMenuStorageOption0 ov004_021e6b4c_usa_m2c_consensus_sweep_sp2p4_natural
#define SelectMenuStorageOption1 ov004_021e6be0_usa_m2c_consensus_sweep_sp2p4_natural
#define SelectMenuStorageOption2 ov004_021e6c74_usa_m2c_consensus_sweep_sp2p4_natural
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define GetMessageString target_0200c3cc
#define PlaySoundEffect target_02005ba4
#define MoveSpriteToObjectPos target_0200f144
#define ActivateButtonAndPlaySound target_02037bd4
#define SetMenuMessageTextExpanded target_02043ae4
#define DrawMenuStorageOptions target_021e42a4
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
extern s32 target_021a2760;
extern u8 target_021a2b5c;
s8 * GetMessageString(M2C_UNK *, s32);
void PlaySoundEffect(void *, s32);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);
void MoveSpriteToObjectPos(void *, void *, u16, s32);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void SetMenuMessageTextExpanded(void *, s32);
void DrawMenuStorageOptions(void *, u8);

void ConfirmEntriesState(void *arg0) {
    s16 temp_r3;

    temp_r3 = M2C_FIELD(arg0, s16 *, 0x23ACE);
    if (((s32) temp_r3 >= 0xC) && ((s32) temp_r3 < 0x1C)) {
        M2C_FIELD(arg0, s32 *, 0x2B54) = 2;
        MoveWidgetToAbsolutePositionAlt(((void *)arg0) + 0x23ABC, 0, 0x1C, 4U, 4U);
        return;
    }
    if (((s32) temp_r3 > -4) && ((s32) temp_r3 < 0xC)) {
        M2C_FIELD(arg0, s32 *, 0x2B54) = 0;
        MoveWidgetToAbsolutePositionAlt(((void *)arg0) + 0x23ABC, 0, -4, 4U, 4U);
        return;
    }
    if (((s32) temp_r3 > -0x14) && ((s32) temp_r3 < -4)) {
        M2C_FIELD(arg0, s32 *, 0x2B54) = 0;
        MoveWidgetToAbsolutePositionAlt(((void *)arg0) + 0x23ABC, 0, -4, 4U, 4U);
        return;
    }
    if ((s32) temp_r3 <= -0x24) {
        return;
    }
    if ((s32) temp_r3 > -0x14) {
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x2B54) = 1;
    MoveWidgetToAbsolutePositionAlt(((void *)arg0) + 0x23ABC, 0, -0x24, 4U, 4U);
}

void SelectMenuStorageOption0(void *arg0, s32 arg1) {
    if (target_021a2b5c == 0) {
        return;
    }
    target_021a2b5c = 0;
    DrawMenuStorageOptions(arg0, 0U);
    ActivateButtonAndPlaySound(arg0, arg0 + 0x10D58, 0U, 0, 0);
    MoveSpriteToObjectPos(arg0 + 0x10D58, (void *) arg1, 8U, 4);
    PlaySoundEffect(arg0 + 0x120, 0xE);
    SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&target_021a2760, 0x8016C));
}

void SelectMenuStorageOption1(void *arg0, s32 arg1) {
    if (target_021a2b5c == 1) {
        return;
    }
    target_021a2b5c = 1;
    DrawMenuStorageOptions(arg0, 1U);
    ActivateButtonAndPlaySound(arg0, arg0 + 0x10D58, 0U, 0, 0);
    MoveSpriteToObjectPos(arg0 + 0x10D58, (void *) arg1, 8U, 4);
    PlaySoundEffect(arg0 + 0x120, 0xE);
    SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&target_021a2760, 0x80167));
}

void SelectMenuStorageOption2(void *arg0, s32 arg1) {
    if (target_021a2b5c == 2) {
        return;
    }
    target_021a2b5c = 2;
    DrawMenuStorageOptions(arg0, 2U);
    ActivateButtonAndPlaySound(arg0, arg0 + 0x10D58, 0U, 1, 0);
    MoveSpriteToObjectPos(arg0 + 0x10D58, (void *) arg1, 8U, 4);
    PlaySoundEffect(arg0 + 0x120, 0xE);
    SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&target_021a2760, 0x80168));
}

