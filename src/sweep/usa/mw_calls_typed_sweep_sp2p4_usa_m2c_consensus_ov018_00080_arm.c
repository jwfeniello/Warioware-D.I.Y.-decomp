/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ComposeAndRefreshMusicTrack_021e794c ov018_021e794c_usa_m2c_consensus_sweep_sp2p4_natural
#define RestoreTrackSettingsFromBackup ov018_021e7a84_usa_m2c_consensus_sweep_sp2p4_natural
#define CopyTrackSettingsFromEditor ov018_021e973c_usa_m2c_consensus_sweep_sp2p4_byte
#define CopyTrackRowToScene2B9A9 ov018_021e977c_usa_m2c_consensus_sweep_sp2p4_byte
#define CopyTrackSettingsFromEditorAlt ov018_021e97b8_usa_m2c_consensus_sweep_sp2p4_byte
#define CopyTrackRowToScene2BABD ov018_021e97f8_usa_m2c_consensus_sweep_sp2p4_byte
#define CopySceneTrackRowToSave ov018_021e98dc_usa_m2c_consensus_sweep_sp2p4_byte
#define MemCopyAsm target_020956d8
#define CopySoundTrackIcon target_021dee6c
#define UploadDrumPreviewTiles target_021def24
#define ConfigureScoreTouchRegion target_021ea214
#define RefreshScoreNoteSprites target_021ea7ec
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetMusicSettingSpriteFrame10C target_021eaeac
#define UpdateTrackIndicatorSprite target_021eb0cc
#define SetControlVisibility target_0200ea20
#define InitTrackEntries target_0202e688
#define InitTempoTiming target_020346e8
#define HideEditorPanelWithMotion target_02039864
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define UpdateTrackSelectorSprite target_021eadfc
#define ComposeSongWithCurrentSettings target_021f865c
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
extern s32 target_021a2bac;
extern s32 target_021a2c50;
void SetControlVisibility(void *, s32);
void InitTrackEntries(void *);
void InitTempoTiming(void *, s32);
void HideEditorPanelWithMotion(void *);
void MemCopyAsm(void *, u32, u32);
void CopySoundTrackIcon(void *, void *);
void UploadDrumPreviewTiles(void *);
void SetSoundEditorPanelFlags_021e6f48(void *, s32);
void ConfigureScoreTouchRegion(void *);
void RefreshScoreNoteSprites(void *);
void target_021eac94(void *);
void UpdateTrackSelectorSprite(void *);
void SetMusicSettingSpriteFrame107(void *, s32);
void SetMusicSettingSpriteFrame10C(void *, s32);
void UpdateTrackIndicatorSprite(void *);
void ComposeSongWithCurrentSettings(void *, s32, s32);

void ComposeAndRefreshMusicTrack_021e794c(void *arg0) {
    UpdateTrackIndicatorSprite(arg0);
    InitTempoTiming(arg0 + 0x2BE4C, 0);
    M2C_FIELD(arg0, s32 *, 0x2B740) = 1;
    InitTrackEntries((void *) ((target_021a2bac * 0x114) + (target_021a2c50 + 7)));
    ComposeSongWithCurrentSettings(arg0 + 0x2CFB4, (target_021a2bac * 0x114) + (target_021a2c50 + 7), 1);
    ConfigureScoreTouchRegion(arg0);
    CopySoundTrackIcon(arg0 + 0x234B4, arg0 + 0x359C);
    UploadDrumPreviewTiles(arg0 + 0x234B4);
    RefreshScoreNoteSprites(arg0);
    target_021eac94(arg0);
    SetMusicSettingSpriteFrame107(arg0, 0);
    SetMusicSettingSpriteFrame10C(arg0, 0);
}

void RestoreTrackSettingsFromBackup(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x2BE68) = 0;
    SetSoundEditorPanelFlags_021e6f48(arg0, 0);
    SetControlVisibility(arg0 + 0x4924, 1);
    MemCopyAsm(arg0 + 0x2BBD1, (target_021a2bac * 0x114) + (target_021a2c50 + 7), 0x114U);
    ConfigureScoreTouchRegion(arg0);
    CopySoundTrackIcon(arg0 + 0x234B4, arg0 + 0x359C);
    UploadDrumPreviewTiles(arg0 + 0x234B4);
    RefreshScoreNoteSprites(arg0);
    target_021eac94(arg0);
    UpdateTrackSelectorSprite(arg0);
    SetMusicSettingSpriteFrame107(arg0, 0);
    SetMusicSettingSpriteFrame10C(arg0, 0);
    UpdateTrackIndicatorSprite(arg0);
    HideEditorPanelWithMotion(arg0);
}

void CopyTrackSettingsFromEditor(void *arg0) {
    MemCopyAsm((void *) ((target_021a2bac * 0x114) + (target_021a2c50 + 7)), (u32) (((void *)arg0) + 0x2B9A9), 0x114U);
}

void CopyTrackRowToScene2B9A9(void *arg0) {
    MemCopyAsm(((void *)arg0) + 0x2B9A9, (target_021a2bac * 0x114) + (target_021a2c50 + 7), 0x114U);
}

void CopyTrackSettingsFromEditorAlt(void *arg0) {
    MemCopyAsm((void *) ((target_021a2bac * 0x114) + (target_021a2c50 + 7)), (u32) (((void *)arg0) + 0x2BABD), 0x114U);
}

void CopyTrackRowToScene2BABD(void *arg0) {
    MemCopyAsm(((void *)arg0) + 0x2BABD, (target_021a2bac * 0x114) + (target_021a2c50 + 7), 0x114U);
}

void CopySceneTrackRowToSave(void *arg0) {
    MemCopyAsm((void *) ((target_021a2bac * 0x114) + (target_021a2c50 + 7)), (u32) (((void *)arg0) + 0x2BCE5), 0x114U);
}

