/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectMusicEditorTrack ov018_021eb670_usa_SelectMusicEditorTrack
#define gMusicEditTrack target_021a2c48
#define SetSpriteAnimationIndex target_0200aa2c
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetMusicSettingSpriteFrame10C target_021eaeac
#define PasteSelectedNotes target_021e9dac
#define StartWidgetMotionDefault target_0200d75c
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define UpdateTrackSelectorSprite target_021eadfc
#define ShowTrackSelectionControls target_021ea1b8
#define LoadScoreBackgroundForTrack target_021ea350
#define DrawScoreGridTiles target_021ea40c
#define RefreshScoreNoteSprites target_021ea7ec
#define SetMusicCursorPosition target_021eaf00
#define UpdateNoteSelectionHighlight_021eaf3c target_021eaf3c
#define UpdateTrackIndicatorSprite target_021eb0cc
#define HideScoreControlsWhileBusy target_021eb444
#define NNS_SndPlayerStopSeqByPlayerNo target_0208c240
#define SetControlVisibility target_0200ea20
#define AnimatePromptText target_0203956c
#define UpdateAnimationTimer target_0200d814
#define CopySoundTrackIcon target_021dee6c
#define PlaySoundEffect target_02005ba4
#define gMusicEditSong target_021a2c50
#define gMusicEditPatternIndex target_021a2bac
#define ConfigureScoreTouchRegion target_021ea214
#define SetPromptTextImmediate target_02039814
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define CopyTrackSettingsFromEditor target_021e973c
#define PlaySoundEditorOpenCloseSound target_021e9834
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 *gMusicEditSong;
extern int gMusicEditPatternIndex, gMusicEditTrack;
extern u8 gMessageBank[];
void ConfigureScoreTouchRegion(u8 *), SetMusicSettingSpriteFrame107(u8 *, int),
    SetMusicSettingSpriteFrame10C(u8 *, int), SetPromptTextImmediate(u8 *, int),
    SetSoundEditorPanelFlags_021e6f48(u8 *, int), CopyTrackSettingsFromEditor(u8 *), PlaySoundEditorOpenCloseSound(u8 *);
int GetMessageString(u8 *, int);
}
struct W {
  u8 head[200], image[168];
};
struct F {
  u8 low : 1, middle : 6, high : 1;
};
extern "C" {
extern u8 target_020c0b57;
extern const u8 target_021fb13c[];
void UpdateTrackSelectorSprite(u8 *), ShowTrackSelectionControls(u8 *), LoadScoreBackgroundForTrack(u8 *),
    DrawScoreGridTiles(u8 *), PasteSelectedNotes(u8 *), RefreshScoreNoteSprites(u8 *),
    target_021eaa44(u8 *), target_021eac94(u8 *), SetMusicCursorPosition(u8 *),
    UpdateNoteSelectionHighlight_021eaf3c(u8 *), UpdateTrackIndicatorSprite(u8 *), HideScoreControlsWhileBusy(u8 *),
    NNS_SndPlayerStopSeqByPlayerNo(int, int), SetControlVisibility(void *, int),
    AnimatePromptText(u8 *, int, int), SetSpriteAnimationIndex(u8 *, short),
    UpdateAnimationTimer(u8 *),
    StartWidgetMotionDefault(u8 *, unsigned short, short, short, short, int),
    CopySoundTrackIcon(u8 *, u8 *), SetMusicSettingSpriteFrame107(u8 *, int),
    SetMusicSettingSpriteFrame10C(u8 *, int), PlaySoundEffect(u8 *, int);
}

/* Switches the music editor to `track` (0-3 melodic, 4 rhythm). If
 * target_020c0b57 is set, stops the old track's player (11 + track) and
 * hides five controls. Shows message 0x130070 + track, swaps the keyboard
 * between 14 drum icons (animation 83 + drum) and 25 keys (animation
 * 248 + 2 * target_021fb13c[key]; PlayMelodicTrackNote uses + 249 for a
 * played key), moves the track selector to y = track * 24, then redraws
 * the score for the new track. If a selection exists (editor +0x2bf1c !=
 * +0x2bf20), the selection controls are shown and PasteSelectedNotes runs
 * after the redraw. Plays sound effect 85. */
extern "C" void SelectMusicEditorTrack(u8 *editor, int track) {
  if (track == gMusicEditTrack)
    return;
  if (target_020c0b57) {
    NNS_SndPlayerStopSeqByPlayerNo(gMusicEditTrack + 11, 0);
    for (int i = 0; i < 5; ++i)
      SetControlVisibility(&((W *)(editor + 0x6214))[44 + i], 0);
  }
  AnimatePromptText(editor, GetMessageString(gMessageBank, 0x130070 + track), 0);
  ((F *)(editor + 0x2b5c))->low = track != 4;
  ((F *)(editor + 0x2b50))->high = track == 4;
  if (track == 4 && gMusicEditTrack != 4)
    for (int i = 0; i < 14; ++i)
      SetSpriteAnimationIndex(((W *)(editor + 0x1bb3c))[i].image, i + 83);
  if (track != 4 && gMusicEditTrack == 4)
    for (int i = 0; i < 25; ++i)
      SetSpriteAnimationIndex(((W *)(editor + 0x1d034))[i].image,
                      target_021fb13c[i] * 2 + 248);
  gMusicEditTrack = track;
  UpdateTrackSelectorSprite(editor);
  SetSpriteAnimationIndex(editor + 0x4f14, 273);
  u8 *w = editor + 0x6384; /* track selector */
  UpdateAnimationTimer(w + 36);
  StartWidgetMotionDefault(w + 36, 0, -1, 0, *(short *)(w + 58), 4);
  StartWidgetMotionDefault(w + 36, 16, -1, 0, gMusicEditTrack * 24, 0);
  if (*(int *)(editor + 0x2b744) == 2) {
    ((F *)(editor + 0x3fd8))->low = 1;
    ((F *)(editor + 0x4148))->low = 0;
    ((F *)(editor + 0x42b8))->low = 0;
  }
  int has_selection = *(int *)(editor + 0x2bf1c) != *(int *)(editor + 0x2bf20);
  if (has_selection)
    ShowTrackSelectionControls(editor);
  *(int *)(editor + 0x2b724) = gMusicEditTrack; /* copy of the edited track */
  CopySoundTrackIcon(editor + 0x234b4, editor + 0x359c);
  LoadScoreBackgroundForTrack(editor);
  DrawScoreGridTiles(editor);
  if (has_selection)
    PasteSelectedNotes(editor);
  RefreshScoreNoteSprites(editor);
  target_021eaa44(editor);
  target_021eac94(editor);
  SetMusicSettingSpriteFrame107(editor, 0);
  SetMusicSettingSpriteFrame10C(editor, 0);
  SetMusicCursorPosition(editor);
  UpdateNoteSelectionHighlight_021eaf3c(editor);
  UpdateTrackIndicatorSprite(editor);
  HideScoreControlsWhileBusy(editor);
  PlaySoundEffect(editor + 0x2347c, 85);
}
