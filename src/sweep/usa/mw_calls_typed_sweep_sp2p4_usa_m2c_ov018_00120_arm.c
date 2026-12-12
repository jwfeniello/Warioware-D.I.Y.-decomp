/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowEditorPromptMessage ov018_021ea080_usa_m2c_sweep_sp2p4_byte
#define ClearScoreSelection ov018_021ea0ec_usa_m2c_sweep_sp2p4_byte
#define UpdateTrackSelectorSprite ov018_021eadfc_usa_m2c_sweep_sp2p4_byte
#define UpdatePlayheadSprites ov018_021eb160_usa_m2c_sweep_sp2p4_byte
#define HideScoreControlsWhileBusy ov018_021eb444_usa_m2c_sweep_sp2p4_byte
#define SetSoundEditorFlagAndControlVisibility ov018_021ebfec_usa_m2c_sweep_sp2p4_byte
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define gMusicEditTrack target_021a2c48
#define _s32_div_f target_020b3f68
#define IsSoundSlotEnabled target_021ec084
#define FillBufferRange target_01ff8398
#define PlaySoundEffect target_02005ba4
#define StopSoundHandle_02005be0 target_02005be0
#define SetAnimationActive target_0200ee2c
#define SetEntryAnimation target_02011960
#define GetSpriteTileOffsetForEngine target_020168f8
#define SetPromptTextImmediate target_02039814
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetMusicSettingSpriteFrame10C target_021eaeac
#define UpdateNoteSelectionHighlight_021eaf3c target_021eaf3c
#define UpdateSoundPanelSelectionFlag target_021eb4fc
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
/* NAMES END */
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

FillBufferRange();
PlaySoundEffect();
StopSoundHandle_02005be0();
SetSpriteAnimationIndex();
SetControlVisibility();
SetAnimationActive();
SetEntryAnimation();
GetSpriteTileOffsetForEngine();
SetPromptTextImmediate();
target_021ea0ec();
SetMusicSettingSpriteFrame107();
SetMusicSettingSpriteFrame10C();
UpdateNoteSelectionHighlight_021eaf3c();
UpdateSoundPanelSelectionFlag();
extern M2C_UNK gMessageBank;
extern s32 gMusicEditTrack;
s32 GetMessageString();
s32 _s32_div_f();
s32 IsSoundSlotEnabled();

#define INT_AT(o) (*(s32 *)(editor + (o)))
#define SHORT_AT(o) (*(s16 *)(editor + (o)))
/* Flags byte at +0x2c of the 0x170-byte control at `control`. */
#define CONTROL_FLAGS(control) (*(u8 *)(editor + (control) + 0x2C))

#define SELECTION_TRACK INT_AT(0x2BF18) /* -1 when nothing is selected */
#define SELECTION_START INT_AT(0x2BF1C)
#define SELECTION_END INT_AT(0x2BF20)
#define EDIT_MODE INT_AT(0x2B744)
#define FIRST_VISIBLE_STEP INT_AT(0x2B74C)
/* Playback position: 0x7800 per step, so 0xf0000 per pattern. */
#define PLAY_POSITION INT_AT(0x2BE60)
#define POSITION_PER_STEP 0x7800

/* Plays sound 6, shows message 0x130063, clears the selection and sets the
 * edited track's sprite at 0x51f4. */
void ShowEditorPromptMessage(u8 *editor) {
    PlaySoundEffect(editor + 0x2347C, 6);
    SetPromptTextImmediate(editor, GetMessageString(&gMessageBank, 0x130063));
    target_021ea0ec(editor);
    SetSpriteAnimationIndex(editor + 0x51F4, (s16)((gMusicEditTrack * 3) + 0x114));
}

/* Stops the sound at 0x23484, clears the note selection (no track, empty
 * range), sets or clears bit 0 of the flags of several controls, redraws
 * the selection highlight, resets the buffers at 0x2be78/0x2be6c and sets
 * the edit mode to 4. */
void ClearScoreSelection(u8 *editor) {
    StopSoundHandle_02005be0(editor + 0x23484, 0);
    SELECTION_TRACK = -1;
    SELECTION_START = 0;
    SELECTION_END = 0;
    CONTROL_FLAGS(0x2D8C) = (u8)((CONTROL_FLAGS(0x2D8C) & ~1) | 1);
    CONTROL_FLAGS(0x2F00) = (u8)((CONTROL_FLAGS(0x2F00) & ~1) | 1);
    CONTROL_FLAGS(0x3FAC) &= ~1;
    CONTROL_FLAGS(0x411C) &= ~1;
    CONTROL_FLAGS(0x428C) &= ~1;
    CONTROL_FLAGS(0x3E3C) = (u8)((CONTROL_FLAGS(0x3E3C) & ~1) | 1);
    UpdateNoteSelectionHighlight_021eaf3c(editor);
    FillBufferRange(editor + 0x2BE78, 0);
    GetSpriteTileOffsetForEngine(editor + 0x2BE6C);
    EDIT_MODE = 4;
    UpdateSoundPanelSelectionFlag(editor);
}

/* Sets the edited track's sprite at 0x51f4 and moves the halfword at 0x4e62
 * to (track + int at 0x2b774) * 13 - 12. */
void UpdateTrackSelectorSprite(u8 *editor) {
    SetSpriteAnimationIndex(editor + 0x51F4, (s16)((gMusicEditTrack * 3) + 0x114));
    SHORT_AT(0x4E62) = (s16)(((gMusicEditTrack + INT_AT(0x2B774)) * 13) - 12);
}

/* Places the playhead sprites from the playback position: two on the
 * pattern overview (192 pixels per pattern, from x 32) and one on the score
 * (12 pixels per step, relative to the first visible step, from x 24). The
 * control at 0xa884 is shown only while the position is not negative. */
void UpdatePlayheadSprites(u8 *editor) {
    s32 x;
    s32 x2;
    s32 x3;
    s32 visible;

    x = _s32_div_f(PLAY_POSITION * 192, 240);
    SHORT_AT(0x6508) = (s16)((x / 4096) + 32);
    x2 = _s32_div_f(PLAY_POSITION * 192, 240);
    SHORT_AT(0xA898) = (s16)((x2 / 4096) + 32);
    x3 = _s32_div_f((PLAY_POSITION - (FIRST_VISIBLE_STEP * POSITION_PER_STEP)) * 384, 240);
    SHORT_AT(0x5E70) = (s16)((x3 / 4096) + 24);
    if (PLAY_POSITION >= 0) {
        visible = 1;
    } else {
        visible = 0;
    }
    SetControlVisibility((s32)(editor + 0xA884), visible);
}

/* If IsSoundSlotEnabled returns nonzero: hides the lists and controls at
 * 0x25ec, 0x3e3c, 0x39ec and 0x3b5c, sets frame 1 on the entry at 0x359c and
 * on the volume and pan sprites, clears three ints and hides the sprite at
 * 0xad9c and the control at 0xae44. */
void HideScoreControlsWhileBusy(u8 *editor) {
    if (IsSoundSlotEnabled() == 0) {
        return;
    }
    SetControlVisibility(editor + 0x25EC, 0);
    SetControlVisibility(editor + 0x3E3C, 0);
    SetControlVisibility(editor + 0x39EC, 0);
    SetControlVisibility(editor + 0x3B5C, 0);
    SetEntryAnimation(editor + 0x359C, 0U, 1);
    SetMusicSettingSpriteFrame107(editor, 1);
    SetMusicSettingSpriteFrame10C(editor, 1);
    INT_AT(0x3690) = 0;
    INT_AT(0x3800) = 0;
    INT_AT(0x3970) = 0;
    SetSpriteAnimationIndex(editor + 0xAD9C, -1);
    SetControlVisibility((s32)(editor + 0xAE44), 0);
}

/* Stores `flag` at 0x2b779 and makes the control at 0x32bc active only when
 * it is zero. */
void SetSoundEditorFlagAndControlVisibility(u8 *editor, s8 flag) {
    M2C_UNK active;

    editor[0x2B779] = flag;
    if (!(flag & 0xFF)) {
        active = 1;
    } else {
        active = 0;
    }
    SetAnimationActive(editor + 0x32BC, active);
}
