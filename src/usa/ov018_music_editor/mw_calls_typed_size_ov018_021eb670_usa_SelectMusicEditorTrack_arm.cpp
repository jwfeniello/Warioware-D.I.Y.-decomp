/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectMusicEditorTrack ov018_021eb670_usa_SelectMusicEditorTrack
#define gMusicEditTrack target_021a2c48
#define SetSpriteAnimationIndex target_0200aa2c
#define gMusicEditorMode target_020c0b57
#define PushShownMotionKeyframe target_0200d75c
#define gMessageBank target_021a2760
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetMusicSettingSpriteFrame10C target_021eaeac
#define GetMessageString target_0200c3cc
#define gKeyboardKeyShapes target_021fb13c
#define UpdateTrackSelectorSprite target_021eadfc
#define ShowTrackSelectionControls target_021ea1b8
#define LoadScoreBackgroundForTrack target_021ea350
#define DrawScoreGridTiles target_021ea40c
#define PasteSelectedNotes target_021e9dac
#define RefreshScoreNoteSprites target_021ea7ec
#define RefreshReferenceNoteSprites target_021eaa44
#define RefreshPatternOverview target_021eac94
#define PositionOverviewFrame target_021eaf00
#define UpdateNoteSelectionHighlight_021eaf3c target_021eaf3c
#define UpdateTrackIndicatorSprite target_021eb0cc
#define HideScoreControlsWhileBusy target_021eb444
#define NNS_SndPlayerStopSeqByPlayerNo target_0208c240
#define SetControlVisibility target_0200ea20
#define ShowTimedBarText target_0203956c
#define ClearMotion target_0200d814
#define CopySoundTrackIcon target_021dee6c
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
extern "C" {
extern int gMusicEditTrack;
extern u8 gMessageBank[];
void SetMusicSettingSpriteFrame107(NoteEditor *, int), SetMusicSettingSpriteFrame10C(NoteEditor *, int);
int GetMessageString(u8 *, int);
}
/* A flags byte as bit fields: bit 0 and bit 7 are written through this
 * view, as the retail code's bit-field inserts show. */
struct F {
  u8 low : 1, middle : 6, high : 1;
};
extern "C" {
extern u8 gMusicEditorMode;          /* editor mode flag (ToggleSoundEditorMode) */
extern const u8 gKeyboardKeyShapes[];  /* enum KeyShape per note slot */
void UpdateTrackSelectorSprite(NoteEditor *), ShowTrackSelectionControls(NoteEditor *),
    LoadScoreBackgroundForTrack(NoteEditor *), DrawScoreGridTiles(NoteEditor *), PasteSelectedNotes(NoteEditor *),
    RefreshScoreNoteSprites(NoteEditor *), RefreshReferenceNoteSprites(NoteEditor *), RefreshPatternOverview(NoteEditor *),
    PositionOverviewFrame(NoteEditor *), UpdateNoteSelectionHighlight_021eaf3c(NoteEditor *),
    UpdateTrackIndicatorSprite(NoteEditor *), HideScoreControlsWhileBusy(NoteEditor *),
    NNS_SndPlayerStopSeqByPlayerNo(int, int), SetControlVisibility(void *, int),
    ShowTimedBarText(NoteEditor *, int, int), SetSpriteAnimationIndex(u8 *, short),
    ClearMotion(u8 *),
    PushShownMotionKeyframe(u8 *, unsigned short, short, short, short, int),
    CopySoundTrackIcon(MusicInstrumentPicker *, MusicWidget *), PlaySoundEffect(MusicSound *, int);
}

#define FIRST_TRACK_PLAYER 11  /* sequence player of track 0 */
#define DRUM_ANIMATION 83      /* animation of drum 0; drum d is 83 + d */
#define TRACK_MESSAGE 0x130070 /* + track */
#define SOUND_TRACK 85

/* Switches the note editor to `track` (0-3 melodic, 4 rhythm). If
 * gMusicEditorMode is set, stops the old track's player (11 + track) and
 * hides overview[44]-[48]. Shows message 0x130070 + track, enables the
 * microphone tool button only for a melodic track (and hides it for the
 * rhythm track), swaps the keyboard between the 14 drum icons (animation
 * 83 + drum) and the 25 keys (KEY_ANIMATION + 2 * shape), and slides the
 * track selector (overview[1]) to y = track * 24. With a selection
 * shown, only the first selection panel button stays enabled. Then copies
 * the track to picker.track, redraws the track icon, score background,
 * grid and notes for the new track (pasting a selection that exists,
 * selectFirstStep != selectEndStep, after the redraw) and plays sound
 * effect 85. */
extern "C" void SelectMusicEditorTrack(NoteEditor *editor, int track) {
  if (track == gMusicEditTrack)
    return;
  if (gMusicEditorMode) {
    NNS_SndPlayerStopSeqByPlayerNo(gMusicEditTrack + FIRST_TRACK_PLAYER, 0);
    for (int i = 0; i < 5; ++i)
      SetControlVisibility(&editor->overview[44 + i], 0);
  }
  ShowTimedBarText(editor, GetMessageString(gMessageBank, TRACK_MESSAGE + track), 0);
  ((F *)&editor->toolButtons[NOTE_TOOL_MICROPHONE].widget.motionFlags)->low = track != MUSIC_RHYTHM_TRACK;
  ((F *)&editor->toolButtons[NOTE_TOOL_MICROPHONE].widget.flags)->high = track == MUSIC_RHYTHM_TRACK;
  /* The image address is added after indexing; drumIcons[i].image
   * compiles differently. */
  if (track == MUSIC_RHYTHM_TRACK && gMusicEditTrack != MUSIC_RHYTHM_TRACK)
    for (int i = 0; i < MUSIC_DRUM_IDS; ++i)
      SetSpriteAnimationIndex((u8 *)&editor->drumIcons[i] + 0xC8 /* image */, i + DRUM_ANIMATION);
  if (track != MUSIC_RHYTHM_TRACK && gMusicEditTrack == MUSIC_RHYTHM_TRACK)
    for (int i = 0; i < MUSIC_NOTE_SLOTS; ++i)
      SetSpriteAnimationIndex((u8 *)&editor->keys[i] + 0xC8 /* image */,
                      gKeyboardKeyShapes[i] * 2 + KEY_ANIMATION);
  gMusicEditTrack = track;
  UpdateTrackSelectorSprite(editor);
  SetSpriteAnimationIndex(editor->panelWidgets[2].image, 273);
  MusicWidget *selector = &editor->overview[1];
  ClearMotion(selector->motion);
  PushShownMotionKeyframe(selector->motion, 0, -1, 0, selector->motionY, 4);
  PushShownMotionKeyframe(selector->motion, 16, -1, 0, gMusicEditTrack * 24, 0);
  if (editor->selectState == NOTE_SELECT_SELECTED) {
    ((F *)&editor->widgets314C[10].motionFlags)->low = 1;
    ((F *)&editor->widgets314C[11].motionFlags)->low = 0;
    ((F *)&editor->widgets314C[12].motionFlags)->low = 0;
  }
  int has_selection = editor->selectFirstStep != editor->selectEndStep;
  if (has_selection)
    ShowTrackSelectionControls(editor);
  editor->picker.track = gMusicEditTrack;
  CopySoundTrackIcon(&editor->picker, &editor->widgets314C[3]);
  LoadScoreBackgroundForTrack(editor);
  DrawScoreGridTiles(editor);
  if (has_selection)
    PasteSelectedNotes(editor);
  RefreshScoreNoteSprites(editor);
  RefreshReferenceNoteSprites(editor);
  RefreshPatternOverview(editor);
  SetMusicSettingSpriteFrame107(editor, 0);
  SetMusicSettingSpriteFrame10C(editor, 0);
  PositionOverviewFrame(editor);
  UpdateNoteSelectionHighlight_021eaf3c(editor);
  UpdateTrackIndicatorSprite(editor);
  HideScoreControlsWhileBusy(editor);
  PlaySoundEffect(&editor->soundEffects, SOUND_TRACK);
}
