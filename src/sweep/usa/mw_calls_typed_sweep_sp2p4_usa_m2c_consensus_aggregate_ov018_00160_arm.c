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
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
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

