/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetJobSpritePosition ov015_021dedc4_usa_call
#define ReenterJobEditor ov015_021dedf0_usa_call
#define SwitchJobEditorTab ov015_021dfb78_usa_call
#define FinishJobTitleEntry ov015_021e05a0_usa_call
#define CancelJobTitleEntry ov015_021e06c4_usa_call
#define SetControlVisibility target_0200ea20
#define gJobEditorFolder target_021e3ac4
#define gJobEditorScreenFile target_021e3b00
#define ShowJobEditorTab target_021dfb9c
#define SetRomDirectory target_0200136c
#define LoadScreenTilemap target_02009380
#define CopyWholeTilemap target_02008fac
#define SetUpJobEditorScreens target_021dee74
#define JumpObjectMotionToStart target_0200e47c
#define RestoreJobPartIfEmpty target_021e17d4
#define RefreshJobPartIcons target_021e13f8
#define DrawJobPartPreview target_021e1088
#define UpdateJobDeleteButton target_021e1954
#define DrawJobPartWithLayers target_021e1860
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "wwdiy/job_editor.h"
#include "wwdiy/scene_manager.h"

extern "C" {
extern char gJobEditorFolder[];  /* "Menu/GTB" */
extern char gJobEditorScreenFile[];  /* "GTBG0.NSCR" */
extern int gJobEditorTab;
void SetUpJobEditorScreens(JobEditor *editor);
void ShowJobEditorTab(JobEditor *editor);
void JumpObjectMotionToStart(SceneSprite *);
void RestoreJobPartIfEmpty(JobEditor *editor, int part);
void RefreshJobPartIcons(JobEditor *editor);
void DrawJobPartPreview(JobEditor *editor);
void UpdateJobDeleteButton(JobEditor *editor);
void DrawJobPartWithLayers(JobEditor *editor, int part);
void PlaySoundEffect(unsigned char *, int);
void SetControlVisibility(void *, int);
void SetRomDirectory(const char *directory);
void LoadScreenTilemap(BgLayer *, const char *file, int, int);
void CopyWholeTilemap(BgLayer *, int, void *);
}

#define SWITCH_TAB_SOUND 13

/* Moves a sprite. */
extern "C" void SetJobSpritePosition(volatile SceneSprite *sprite, short x, short y) {
  sprite->x = x;
  sprite->y = y;
}

/* The scene's start, also when it comes back from another scene: builds
 * the screens and shows the tab. Back from the paint screen it restores
 * the parts left empty there and redraws what shows the painted part;
 * the part pictures are drawn every time. */
extern "C" void ReenterJobEditor(JobEditor *editor) {
  SetUpJobEditorScreens(editor);
  ShowJobEditorTab(editor);
  JumpObjectMotionToStart(&editor->widgets130F4[JOB_WIDGET_TAB_TITLE]);
  if (((SceneManager *)editor->base.manager)->previousMode == SCENE_MODE_PAINT) {
    for (int part = 0; part < JOB_PARTS; ++part)
      RestoreJobPartIfEmpty(editor, part);
    RefreshJobPartIcons(editor);
    DrawJobPartPreview(editor);
    UpdateJobDeleteButton(editor);
  }
  for (int part = 0; part < JOB_PARTS; ++part)
    DrawJobPartWithLayers(editor, part);
}

/* Handler of the tab buttons (parts and title): shows the chosen tab. */
extern "C" void SwitchJobEditorTab(JobEditor *editor) {
  PlaySoundEffect(editor->sound, SWITCH_TAB_SOUND);
  ShowJobEditorTab(editor);
}

/* Back from the title keyboard once it has closed: hides it, reloads the
 * backgrounds it covered and shows the tab's controls again. */
extern "C" void FinishJobTitleEntry(JobEditor *editor) {
  SetControlVisibility(&editor->titleEditor, 0);
  SetRomDirectory(gJobEditorFolder);
  LoadScreenTilemap(gBgLayers, gJobEditorScreenFile, 0, 0);
  CopyWholeTilemap(gBgLayers, 0, editor->tabBackgrounds[gJobEditorTab]);
  SetControlVisibility(&editor->tabGroup, 1);
  SetControlVisibility(&editor->menuList, 1);
  SetControlVisibility(&editor->titleTabList, 1);
  SetControlVisibility(&editor->partButtonList, 1);
}

/* The same when the title is cancelled. */
extern "C" void CancelJobTitleEntry(JobEditor *editor) {
  SetControlVisibility(&editor->titleEditor, 0);
  SetRomDirectory(gJobEditorFolder);
  LoadScreenTilemap(gBgLayers, gJobEditorScreenFile, 0, 0);
  CopyWholeTilemap(gBgLayers, 0, editor->tabBackgrounds[gJobEditorTab]);
  SetControlVisibility(&editor->tabGroup, 1);
  SetControlVisibility(&editor->menuList, 1);
  SetControlVisibility(&editor->titleTabList, 1);
  SetControlVisibility(&editor->partButtonList, 1);
}
