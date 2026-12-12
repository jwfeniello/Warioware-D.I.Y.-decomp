/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreScoreScreenGraphics ov018_021ec314_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ApplySoundControlAndRefresh ov018_021ef1c8_usa_m2c_consensus_sweep_sp2p4_aggregate
#define SetControlVisibility target_0200ea20
#define GetCurrentSoundSelectionByte target_021f78a0
#define PlaySoundEffect target_02005ba4
#define CopyGraphicsDataToVram target_02008f1c
#define SetEntryAnimation target_02011960
#define HideEditorPanelWithMotion target_02039864
#define SaveSongUndoSnapshotFromSource target_021f46b4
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
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_021a0ad0;
u8 GetCurrentSoundSelectionByte(void *);
void PlaySoundEffect(void *, s32);
void CopyGraphicsDataToVram(void *, s32, void *, s32, u32);
void SetControlVisibility(void *, s32);
void SetEntryAnimation(void *, s32, s32);
void HideEditorPanelWithMotion(void *);
void SaveSongUndoSnapshotFromSource(void *);

void RestoreScoreScreenGraphics(void *arg0) {
    CopyGraphicsDataToVram(&target_021a0ad0, 0, M2C_FIELD(arg0, void **, 0x2528), 0, (u32) M2C_FIELD(arg0, u16 *, 0x252C));
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
    M2C_FIELD(arg0, Copy2 *, 0x94) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg0, Copy2 *, 0xec) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    SetControlVisibility(arg0 + 0x1CF5C, 1);
    SetControlVisibility(arg0 + 0x1F424, 0);
}

void ApplySoundControlAndRefresh(void *arg0, void *arg1) {
    HideEditorPanelWithMotion(arg0);
    M2C_FIELD(arg1, Copy2 *, 0x74) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg1, Copy2 *, 0x5c) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    SetEntryAnimation(arg0 + 0xB6D4, 0, 0);
    if (M2C_FIELD(arg0, u8 *, 0x20A48) != GetCurrentSoundSelectionByte(arg0)) {
        SaveSongUndoSnapshotFromSource(arg0);
    }
    PlaySoundEffect(arg0 + 0x25A0, 0x39);
}

