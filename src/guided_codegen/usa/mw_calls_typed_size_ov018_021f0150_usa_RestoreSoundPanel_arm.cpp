/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreSoundPanel ov018_021f0150_usa_RestoreSoundPanel
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetSoundEditorMode target_021f66a4
#define InitSongArrangementScene target_021ed9a0
#define InitScorePlaybackView target_021f5fec
#define SelectSoundPattern target_021f6550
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
extern "C" {
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
extern MemberCallbackRecord target_020bfc00;
extern int target_021a2bfc;
void SetSoundEditorMode(u8 *, int), InitSongArrangementScene(u8 *), InitScorePlaybackView(u8 *),
    SelectSoundPattern(u8 *, int), SelectArrangementSlot(u8 *, int, int),
    UpdateSongLengthTimeDigits(u8 *), UpdateTempoIndexDigits(u8 *),
    ShowControlWithParams(u8 *, int, int, int, int),
    SizePromptToText(u8 *, u8 *, int, int, int, int, int, int),
    ConfigurePromptWindow_02038514(u8 *, MemberCallbackRecord, MemberCallbackRecord),
    PlaySoundEffect(u8 *, int), UpdateAnimationTimer(u8 *),
    SetSpriteAnimationIndex(u8 *, int);
}
extern "C" void RestoreSoundPanel(u8 *editor) {
  SetSoundEditorMode(editor, 0);
  InitSongArrangementScene(editor);
  InitScorePlaybackView(editor);
  SelectSoundPattern(editor, target_021a2bfc);
  SelectArrangementSlot(editor, target_021a2bfc, 1);
  UpdateSongLengthTimeDigits(editor);
  UpdateTempoIndexDigits(editor);
  *(int *)(editor + 0x1c600) = *(int *)(editor + 0x1c5f8);
  ShowControlWithParams(editor + 0x1bc84, 1, 16, 1, 1);
  SizePromptToText(editor, editor + 0x2500,
                  GetMessageString(gMessageBank, 0x160002), 544, 1, 11, 12,
                  20);
  MemberCallbackRecord p = target_0220a244[56];
  p.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_02038514(editor, p, target_020bfc00);
  editor[0xa854] |= 0x80;
  PlaySoundEffect(editor + 0x25a0, 35);
  UpdateAnimationTimer(editor + 0xcb00);
  SetSpriteAnimationIndex(editor + 0xcba4, 402);
}
