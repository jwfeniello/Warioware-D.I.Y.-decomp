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
#define IsEditedPatternLocked target_021ec084
#define FillCanvas target_01ff8398
#define PlaySoundEffect target_02005ba4
#define StopSoundHandle_02005be0 target_02005be0
#define SetMotionReverse target_0200ee2c
#define SetEntryAnimation target_02011960
#define GetSpriteTileOffsetForEngine target_020168f8
#define SetPromptTextImmediate target_02039814
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetMusicSettingSpriteFrame10C target_021eaeac
#define UpdateNoteSelectionHighlight_021eaf3c target_021eaf3c
#define UpdateScoreBlendStep target_021eb4fc
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
/* NAMES END */
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#include "wwdiy/music_editor.h"

FillCanvas();
PlaySoundEffect();
StopSoundHandle_02005be0();
SetSpriteAnimationIndex();
SetControlVisibility();
SetMotionReverse();
SetEntryAnimation();
GetSpriteTileOffsetForEngine();
SetPromptTextImmediate();
target_021ea0ec();
SetMusicSettingSpriteFrame107();
SetMusicSettingSpriteFrame10C();
UpdateNoteSelectionHighlight_021eaf3c();
UpdateScoreBlendStep();
extern M2C_UNK gMessageBank;
extern s32 gMusicEditTrack;
s32 GetMessageString();
s32 _s32_div_f();
s32 IsEditedPatternLocked();

/* Plays sound 6, shows message 0x130063, clears the selection and sets the
 * edited track's icon (panelWidgets[4]). */
void ShowEditorPromptMessage(NoteEditor *editor) {
    PlaySoundEffect(&editor->soundEffects, 6);
    SetPromptTextImmediate(editor, GetMessageString(&gMessageBank, 0x130063));
    target_021ea0ec(editor);
    SetSpriteAnimationIndex(editor->panelWidgets[4].image, (s16)((gMusicEditTrack * 3) + 0x114));
}

/* Stops sound23484, clears the note selection (no track, empty range),
 * sets bit 0 of motionFlags on the two buttons at 0x2D8C and on selection
 * button widgets314C[9] and clears it on [10]-[12], redraws the selection
 * highlight, resets imageBuffer and object2BE6C and sets the selection state
 * to NOTE_SELECT_CLEARED. */
void ClearScoreSelection(NoteEditor *editor) {
    StopSoundHandle_02005be0(&editor->sound23484, 0);
    editor->selectTrack = -1;
    editor->selectFirstStep = 0;
    editor->selectEndStep = 0;
    editor->buttons2D8C[0].widget.motionFlags = (u8)((editor->buttons2D8C[0].widget.motionFlags & ~1) | 1);
    editor->buttons2D8C[1].widget.motionFlags = (u8)((editor->buttons2D8C[1].widget.motionFlags & ~1) | 1);
    editor->widgets314C[10].motionFlags &= ~1;
    editor->widgets314C[11].motionFlags &= ~1;
    editor->widgets314C[12].motionFlags &= ~1;
    editor->widgets314C[9].motionFlags = (u8)((editor->widgets314C[9].motionFlags & ~1) | 1);
    UpdateNoteSelectionHighlight_021eaf3c(editor);
    FillCanvas(editor->imageBuffer, 0);
    GetSpriteTileOffsetForEngine(editor->object2BE6C);
    editor->selectState = NOTE_SELECT_CLEARED;
    UpdateScoreBlendStep(editor);
}

/* Sets the edited track's icon (panelWidgets[4]) and moves panelWidgets[2]
 * to y = (track + trackListShift) * 13 - 12. */
void UpdateTrackSelectorSprite(NoteEditor *editor) {
    SetSpriteAnimationIndex(editor->panelWidgets[4].image, (s16)((gMusicEditTrack * 3) + 0x114));
    editor->panelWidgets[2].y = (s16)(((gMusicEditTrack + editor->trackListShift) * 13) - 12);
}

/* Places the playhead sprites from the playback position: two on the
 * pattern overview (192 pixels per pattern, from x 32) and one on the score
 * (12 pixels per step, relative to the first visible step, from x 24). The
 * second overview sprite, overview[49], is shown only while the position
 * is not negative. */
void UpdatePlayheadSprites(NoteEditor *editor) {
    s32 x;
    s32 x2;
    s32 x3;
    s32 visible;

    x = _s32_div_f(editor->timing.position * 192, 240);
    editor->overview[2].x = (s16)((x / 4096) + 32);
    x2 = _s32_div_f(editor->timing.position * 192, 240);
    editor->overview[49].x = (s16)((x2 / 4096) + 32);
    x3 = _s32_div_f((editor->timing.position - (editor->firstVisibleStep * MUSIC_STEP_TIME)) * 384, 240);
    editor->widgets5E5C[0].x = (s16)((x3 / 4096) + 24);
    if (editor->timing.position >= 0) {
        visible = 1;
    } else {
        visible = 0;
    }
    SetControlVisibility((s32)&editor->overview[49], visible);
}

/* If the edited pattern is locked (IsEditedPatternLocked): hides the tool
 * group and widgets314C[9], [6] and [7], sets frame 1 on widgets314C[3] and
 * on the volume and pan sprites, clears imageF4 of widgets314C[3]-[5],
 * clears the sprite of overview[52] and hides overview[53]. */
/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_ov018_usa_60_1_arm.c. */
void HideScoreControlsWhileBusy(NoteEditor *editor) {
    if (IsEditedPatternLocked() == 0) {
        return;
    }
    SetControlVisibility(&editor->toolGroup, 0);
    SetControlVisibility(&editor->widgets314C[9], 0);
    SetControlVisibility(&editor->widgets314C[6], 0);
    SetControlVisibility(&editor->widgets314C[7], 0);
    SetEntryAnimation(&editor->widgets314C[3], 0U, 1);
    SetMusicSettingSpriteFrame107(editor, 1);
    SetMusicSettingSpriteFrame10C(editor, 1);
    editor->widgets314C[3].imageF4 = 0;
    editor->widgets314C[4].imageF4 = 0;
    editor->widgets314C[5].imageF4 = 0;
    SetSpriteAnimationIndex(editor->overview[52].image, -1);
    SetControlVisibility((s32)&editor->overview[53], 0);
}

/* Stores `flag` in flag2B779 and makes widgets314C[1] active only when it
 * is zero. */
void SetSoundEditorFlagAndControlVisibility(NoteEditor *editor, s8 flag) {
    M2C_UNK active;

    editor->flag2B779 = flag;
    if (!(flag & 0xFF)) {
        active = 1;
    } else {
        active = 0;
    }
    SetMotionReverse(&editor->widgets314C[1], active);
}
