/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneControls_021e95b0 ov018_021e95b0_usa_UpdateSceneControls
#define AnimatePromptTextFromTable target_02037cf8
#define PlaySoundEffect target_02005ba4
#define CopySoundTrackIcon target_021dee6c
#define UploadDrumPreviewTiles target_021def24
#define CopyTrackRowToScene2B9A9 target_021e977c
#define CopyTrackSettingsFromEditorAlt target_021e97b8
#define CopyTrackRowToScene2BABD target_021e97f8
#define RefreshScoreNoteSprites target_021ea7ec
#define SetMusicSettingSpriteFrame107 target_021eae58
#define SetMusicSettingSpriteFrame10C target_021eaeac
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_02207820[];
void PlaySoundEffect(u8 *, int);
void AnimatePromptTextFromTable(u8 *, u8 *, int, int);
void CopySoundTrackIcon(u8 *, u8 *);
void UploadDrumPreviewTiles(u8 *);
void CopyTrackRowToScene2B9A9(u8 *);
void CopyTrackSettingsFromEditorAlt(u8 *);
void CopyTrackRowToScene2BABD(u8 *);
void RefreshScoreNoteSprites(u8 *);
void target_021eac94(u8 *);
void SetMusicSettingSpriteFrame107(u8 *, int);
void SetMusicSettingSpriteFrame10C(u8 *, int);
}
extern "C" void UpdateSceneControls_021e95b0(u8 *editor,
                                                       u8 *control) {
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_02207820 + 0x60);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(control + 0xa4) = callback;
  }
  if (*(u8 *)(editor + 0x2b761) != 0) {
    AnimatePromptTextFromTable(editor, control, 1, 0);
    CopyTrackSettingsFromEditorAlt(editor);
    CopyTrackRowToScene2B9A9(editor);
  } else {
    AnimatePromptTextFromTable(editor, control, 2, 0);
    CopyTrackRowToScene2BABD(editor);
  }
  CopySoundTrackIcon(editor + 0x234b4, editor + 0x359c);
  UploadDrumPreviewTiles(editor + 0x234b4);
  RefreshScoreNoteSprites(editor);
  target_021eac94(editor);
  SetMusicSettingSpriteFrame107(editor, 0);
  SetMusicSettingSpriteFrame10C(editor, 0);
  PlaySoundEffect(editor + 0x2347c, (*(u8 *)(editor + 0x2b761) != 0 ? 15 : 16));
}
