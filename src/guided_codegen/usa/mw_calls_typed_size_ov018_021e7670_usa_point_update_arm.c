/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StopPlaybackAndShowControl ov018_021e7670_usa_point_update
#define NNS_SndPlayerStopSeqByPlayerNo target_0208c240
#define PlaySoundEffect target_02005ba4
#define StopSoundHandle_02005be0 target_02005be0
#define ShowControlWithParams target_02012198
#define IsAnimationFinished target_02047940
#define _s32_div_f target_020b3f68
#define DynamicCast target_020b6384
#define GetMessageString target_0200c3cc_a4
#define UpdateAnimationTimer target_0200d814_a2
#define SetControlVisibility target_0200ea20_a4
#define SelectNodeEntry target_02011cc8_a3
#define InitTempoTiming target_020346e8_a4
#define SetWidgetTextFromTable target_02037c78_a4
#define ResetEditorIdleTimer target_02039d3c_a4
#define StartPanelScrollTracks target_021e01e4_a3
#define ConfigureScoreTouchRegion target_021ea214_a4
#define UpdateSoundPanelSelectionFlag target_021eb4fc_a4
#define GetEntryAt target_0201168c
#define ToggleSoundSubPanel target_021e68f0
#define SetMasterVolume target_0200620c
#define CopyTilemapRectangle target_0200906c
#define SetSpriteAnimationIndex target_0200aa2c
#define StartWidgetMotionDefault target_0200d75c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetEntryAnimation target_02011960
#define StartSoundStreamIfInactive target_020183a4
#define StopSoundStreamIfActive target_020183dc
#define ActivateButtonAndPlaySound target_02037bd4
#define SetPromptTextFromTable target_02037cb4
#define AnimatePromptTextFromTable target_02037cf8
#define ConfigurePromptPositions_02038a28 target_02038a28
#define AnimatePromptText target_0203956c
#define SetPromptTextImmediate target_02039814
#define HideEditorPanelWithMotion target_02039864
#define CopySoundTrackIcon target_021dee6c
#define UploadDrumPreviewTiles target_021def24
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define CopyTrackSettingsFromEditor target_021e973c
#define PlaySoundEditorOpenCloseSound target_021e9834
#define PasteSelectedNotes target_021e9dac
#define RevertPendingScoreEdit target_021e9fbc
#define DrawScoreGridTiles target_021ea40c
#define DrawPromptWindowFrame target_021ea640
#define RefreshScoreNoteSprites target_021ea7ec
#define UpdateTrackSelectorSprite target_021eadfc
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetMusicSettingSpriteFrame10C target_021eaeac
#define UpdateNoteSelectionHighlight_021eaf3c target_021eaf3c
#define UpdatePlayheadSprites target_021eb160
#define HideScoreControlsWhileBusy target_021eb444
#define ApplyTrackInstrumentToChannel target_021ebce4
#define MuteSoundChannels target_021ebda8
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
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020c975c;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a2b3c;
extern M2C_UNK target_02207820;
extern s32 target_020c0544;
extern s32 target_020c0588;
extern s32 target_020c0b60;
extern s32 target_021a2760;
extern s32 target_021a2bac;
extern s32 target_021a2c24;
extern s32 target_021a2c40;
extern s32 target_021a2c48;
extern s32 target_021a2c50;
s32 IsAnimationFinished(void *);
s32 _s32_div_f(s32, s32);
s32 DynamicCast(s32 *, M2C_UNK *, M2C_UNK *, s32);
s8 *  GetMessageString(M2C_UNK *, s32, s32, s32);
s8 * target_0200c3cc(M2C_UNK *, s32);
void  UpdateAnimationTimer(void *, s32);
void  SetControlVisibility(void *, s32, s32, s32);
void  SelectNodeEntry(void *, s16, s32);
void  InitTempoTiming(void *, s32, s32, s32);
void  SetWidgetTextFromTable(void *, void *, s32, s32);
void  ResetEditorIdleTimer(void *, s32, s32, s32);
void  StartPanelScrollTracks(void *, s32, s32);
void  ConfigureScoreTouchRegion(void *, s32, s32, s32);
void  UpdateSoundPanelSelectionFlag(void *, s32, s32, s32);
void * GetEntryAt(void *, u32);
void * ToggleSoundSubPanel(void *, void *);
void PlaySoundEffect(void *, s32);
void StopSoundHandle_02005be0(void *, s32);
void SetMasterVolume(void *, s32, s32);
void CopyTilemapRectangle(void *, s32, s32, u32, u32, void *, s32, s32);
void SetSpriteAnimationIndex(void *, s16);
void StartWidgetMotionDefault(s16, u8, s32, s32, s32, s32);
void target_0200d814(void *);
void target_0200ea20(void *, s32);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);
void SetEntryAnimation(void *, s32, s32);
void ShowControlWithParams(void *, s32, s32, s32, u8);
void StartSoundStreamIfInactive(void *);
void StopSoundStreamIfActive(void *);
void target_020346e8(void *, s32);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void SetPromptTextFromTable(void *, void *, s32);
void AnimatePromptTextFromTable(void *, void *, s32, s32);
void ConfigurePromptPositions_02038a28(void *, void *, s32, s32, s32, s32, s32, s32, s32, s32);
void AnimatePromptText(void *, s32, s32);
void SetPromptTextImmediate(void *, s32);
void HideEditorPanelWithMotion(void *);
void NNS_SndPlayerStopSeqByPlayerNo(s32, s32);
void CopySoundTrackIcon(void *, void *);
void UploadDrumPreviewTiles(void *);
void target_021e48b0(void *);
void SetSoundEditorPanelFlags_021e6f48(void *, s32);
void target_021e7670(void *);
void CopyTrackSettingsFromEditor(void *);
void PlaySoundEditorOpenCloseSound(void *);
void PasteSelectedNotes(void *);
void RevertPendingScoreEdit(void *);
void DrawScoreGridTiles(void *);
void DrawPromptWindowFrame(void *);
void RefreshScoreNoteSprites(void *);
void target_021eac94(void *);
void UpdateTrackSelectorSprite(void *);
void SetMusicSettingSpriteFrame107(void *, s32);
void SetMusicSettingSpriteFrame10C(void *, s32);
void UpdateNoteSelectionHighlight_021eaf3c(void *);
void UpdatePlayheadSprites(void *);
void HideScoreControlsWhileBusy(void *);
void ApplyTrackInstrumentToChannel(void *, s32);
void MuteSoundChannels(void *);

void StopPlaybackAndShowControl(void *arg0) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    u8 outgoing_0;
    s32 temp_r1;
    s32 var_r5;

    StopSoundHandle_02005be0(arg0 + 0x23484, 0);
    PlaySoundEffect(arg0 + 0x2347C, 0xAE);
    outgoing_0 = 1;
    ShowControlWithParams(arg0 + 0x22B34, 2, 0x10, 1, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_02207820, s32 *, 0x438);
        point.y = VOL_FIELD(&target_02207820, s32 *, 0x43C) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x22BE8)) = point;
    }
    var_r5 = 0;
    do {
        NNS_SndPlayerStopSeqByPlayerNo(var_r5 + 0xB, 0x10);
        var_r5 += 1;
    } while (var_r5 < 4);
    NNS_SndPlayerStopSeqByPlayerNo(0xF, 0x10);
}
