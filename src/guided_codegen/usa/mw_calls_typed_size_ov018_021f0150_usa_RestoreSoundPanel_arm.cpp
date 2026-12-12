/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreSoundPanel ov018_021f0150_usa_RestoreSoundPanel
#define gArrangementSelectedSlot target_021a2bfc
#define InitSongArrangementScene target_021ed9a0
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define gNoCallback target_020bfc00
#define SetArrangementMode target_021f66a4
#define ResetArrangementPlaybackView target_021f5fec
#define MoveArrangementPlaybackToSlot target_021f6550
#define SelectArrangementSlot target_021f6df4
#define UpdateSongLengthTimeDigits target_021f38f0
#define UpdateTempoIndexDigits target_021f3698
#define ShowControlWithParams target_02012198
#define SizePromptToText target_020388fc
#define ConfigurePromptWindow_02038514 target_02038514
#define PlaySoundEffect target_02005ba4
#define UpdateAnimationTimer target_0200d814
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */

#include "src/guided_codegen/usa/ov018_sound_panel.h"
#include "wwdiy/music_editor.h"
extern "C" {
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
extern MemberCallbackRecord gNoCallback; /* empty callback */
extern int gArrangementSelectedSlot;                  /* selected slot */
void SetArrangementMode(ArrangementScene *, int), InitSongArrangementScene(ArrangementScene *),
    ResetArrangementPlaybackView(ArrangementScene *), MoveArrangementPlaybackToSlot(ArrangementScene *, int),
    SelectArrangementSlot(ArrangementScene *, int, int),
    UpdateSongLengthTimeDigits(ArrangementScene *), UpdateTempoIndexDigits(ArrangementScene *),
    ShowControlWithParams(u8 *, int, int, int, int),
    SizePromptToText(ArrangementScene *, MusicImage *, int, int, int, int, int, int),
    ConfigurePromptWindow_02038514(ArrangementScene *, MemberCallbackRecord, MemberCallbackRecord),
    PlaySoundEffect(MusicSound *, int), UpdateAnimationTimer(u8 *),
    SetSpriteAnimationIndex(u8 *, int);
}

#define SOUND_PASTE 35
#define ANIM_UNDO_AVAILABLE 402 /* 0x192, undo button widgetsCADC[0] */

/* Rebuilds the arrangement screen in ARRANGE_NORMAL (InitSongArrangementScene,
 * playback view, selected slot and its pattern, time and tempo digits,
 * shownTime = timing.position), then opens a one-action prompt with
 * message 0x160002 in images[0] and table handler 56, sets bit 7 of
 * listA834's flags, plays sound 35 and lights the undo button
 * (widgetsCADC[0]: motion reset, animation 0x192). Probably runs after a
 * pattern was taken from another record. */
extern "C" void RestoreSoundPanel(ArrangementScene *scene) {
  SetArrangementMode(scene, ARRANGE_NORMAL);
  InitSongArrangementScene(scene);
  ResetArrangementPlaybackView(scene);
  MoveArrangementPlaybackToSlot(scene, gArrangementSelectedSlot);
  SelectArrangementSlot(scene, gArrangementSelectedSlot, 1);
  UpdateSongLengthTimeDigits(scene);
  UpdateTempoIndexDigits(scene);
  scene->shownTime = scene->timing.position;
  ShowControlWithParams(scene->listControl, 1, 16, 1, 1);
  SizePromptToText(scene, &scene->images[0],
                  GetMessageString(gMessageBank, 0x160002), 544, 1, 11, 12,
                  20);
  MemberCallbackRecord p = target_0220a244[56];
  p.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_02038514(scene, p, gNoCallback);
  scene->listA834.flags |= 0x80;
  PlaySoundEffect(&scene->soundEffects, SOUND_PASTE);
  UpdateAnimationTimer(scene->widgetsCADC[0].motion);
  SetSpriteAnimationIndex(scene->widgetsCADC[0].image, ANIM_UNDO_AVAILABLE);
}
