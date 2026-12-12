/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectMenuMessageOption0 ov004_021e735c_usa_m2c_consensus_sweep_sp2p4_natural_s
#define SelectMenuMessageOption1 ov004_021e73f8_usa_m2c_consensus_sweep_sp2p4_natural_s
#define MenuStorageSelectButtonHandler ov004_021e7494_usa_m2c_consensus_sweep_sp2p4_natural_s
#define GetMessageString target_0200c3cc
#define PlaySoundEffect target_02005ba4
#define MoveSpriteToObjectPos target_0200f144
#define ActivateButtonAndPlaySound target_02037bd4
#define SetMenuMessageTextExpanded target_02043ae4
#define HandleMenuButtonAction target_021e5594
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
extern u8 target_021a2b73;
s8 * GetMessageString(M2C_UNK *, s32);
void PlaySoundEffect(void *, s32);
void MoveSpriteToObjectPos(void *, void *, u16, s32);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void SetMenuMessageTextExpanded(void *, s32);
void HandleMenuButtonAction(void *, u8);

void SelectMenuMessageOption0(void *arg0, void *arg1) {
    if (target_021a2b73 != 0) {
        MoveSpriteToObjectPos(arg0 + 0x16690, arg1, 8U, 4);
        ActivateButtonAndPlaySound(arg0, arg0 + 0x16690, 0U, 0, 0);
        target_021a2b73 = 0;
        HandleMenuButtonAction(arg0, 0U);
        SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&target_021a2760, 0x80190));
        PlaySoundEffect(arg0 + 0x120, 0xE);
    }
}

void SelectMenuMessageOption1(void *arg0, void *arg1) {
    if (target_021a2b73 != 1) {
        MoveSpriteToObjectPos(arg0 + 0x16690, arg1, 8U, 4);
        ActivateButtonAndPlaySound(arg0, arg0 + 0x16690, 0U, 0, 0);
        target_021a2b73 = 1;
        HandleMenuButtonAction(arg0, 1U);
        SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&target_021a2760, 0x80192));
        PlaySoundEffect(arg0 + 0x120, 0xE);
    }
}

void MenuStorageSelectButtonHandler(void *arg0, void *arg1) {
    if (target_021a2b73 != 2) {
        MoveSpriteToObjectPos(arg0 + 0x16690, arg1, 8U, 4);
        ActivateButtonAndPlaySound(arg0, arg0 + 0x16690, 0U, 0, 0);
        target_021a2b73 = 2;
        HandleMenuButtonAction(arg0, 2U);
        SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&target_021a2760, 0x80191));
        PlaySoundEffect(arg0 + 0x120, 0xE);
    }
}

