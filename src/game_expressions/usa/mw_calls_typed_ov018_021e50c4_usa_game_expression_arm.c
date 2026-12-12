/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectSoundPanelEntry_021e50c4 ov018_021e50c4_usa_game_expression
#define SetControlVisibility target_0200ea20
#define SelectNodeEntry target_02011cc8
#define ActivateButtonAndPlaySound target_02037bd4
#define HideEditorPanelWithMotion target_02039864
#define StartPanelScrollTracks target_021e01e4
#define RevertPendingScoreEdit target_021e9fbc
#define HideScoreControlsWhileBusy target_021eb444
#define UpdateSoundPanelSelectionFlag target_021eb4fc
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


M2C_UNK SetControlVisibility();
M2C_UNK SelectNodeEntry();
M2C_UNK ActivateButtonAndPlaySound();
M2C_UNK HideEditorPanelWithMotion();
M2C_UNK StartPanelScrollTracks();
M2C_UNK RevertPendingScoreEdit();
M2C_UNK HideScoreControlsWhileBusy();
M2C_UNK UpdateSoundPanelSelectionFlag();
extern M2C_UNK target_020c94f4;
extern s32 target_021e48b0();

void SelectSoundPanelEntry_021e50c4(void *arg0, void *arg1) {
    struct StatusBit { unsigned char enabled:1; };
    unsigned char temp_r3;
    s32 var_r1;

    SelectNodeEntry(arg0 + 0x25EC, M2C_FIELD(arg0, s16 *, 0x2B748));
    target_021e48b0(arg0);
    RevertPendingScoreEdit(arg0);
    HideEditorPanelWithMotion(arg0);
    M2C_FIELD(arg0, s32 *, 0x2B744) = 0;
    ActivateButtonAndPlaySound(arg0, arg1, 0U, 1, 0);
    M2C_FIELD(arg0, u8 *, 0x2618) = (u8) ((M2C_FIELD(arg0, u8 *, 0x2618) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0x2CD0) = (u8) (M2C_FIELD(arg0, u8 *, 0x2CD0) & ~1);
    if (M2C_FIELD(arg0, u8 *, 0x2B779) == 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    M2C_FIELD(arg0, u8 *, 0x32E8) = (u8) ((M2C_FIELD(arg0, u8 *, 0x32E8) & ~1) | (var_r1 & 1));
    M2C_FIELD(arg0, u8 *, 0x3458) = (u8) (M2C_FIELD(arg0, u8 *, 0x3458) & ~1);
    M2C_FIELD(arg0, u8 *, 0x3A18) = (u8) ((M2C_FIELD(arg0, u8 *, 0x3A18) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0x3B88) = (u8) ((M2C_FIELD(arg0, u8 *, 0x3B88) & ~1) | 1);
    SetControlVisibility(arg0 + 0x2B30, 1);
    temp_r3 = ((struct StatusBit *)((u8 *)arg0 + 0x4b98))->enabled;
    ((struct StatusBit *)((u8 *)arg0 + 0x35C8))->enabled = temp_r3;
    ((struct StatusBit *)((u8 *)arg0 + 0x3738))->enabled = temp_r3;
    ((struct StatusBit *)((u8 *)arg0 + 0x38A8))->enabled = temp_r3;
    UpdateSoundPanelSelectionFlag(arg0);
    M2C_FIELD(&target_020c94f4, s32 *, 0x1FC) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x200) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x204) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x208) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x20C) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x210) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x214) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x218) = 0;
    M2C_FIELD(arg0, s32 *, 0x2B774) = 0;
    StartPanelScrollTracks(arg0);
    HideScoreControlsWhileBusy(arg0);
}

