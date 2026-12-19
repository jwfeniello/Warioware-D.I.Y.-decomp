/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HideControlAndSetEntryAnimation_021e96cc ov018_021e96cc_usa_ghidra
#define HideControlAndSetEntryAnimation_021e96cc_data_021fb3a0 target_021fb3a0
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

/* 64-byte records per tool (enum NoteTool order, plus a fifth); only the
 * first halfword is used here. Its values 42, 44, 46, 48 for the four
 * tools are sprite animations. */
typedef struct NoteToolInfo {
  short animation;
  unsigned char rest[0x40 - 2];
} NoteToolInfo;
extern NoteToolInfo HideControlAndSetEntryAnimation_021e96cc_data_021fb3a0[];
extern void SetSpriteAnimationIndex();
extern void SetControlVisibility();

/* Hides `control` and shows the selected tool's animation from the tool
 * table on overview[52]. */
void HideControlAndSetEntryAnimation_021e96cc(NoteEditor *editor, MusicWidget *control)
{
  SetControlVisibility(control, 0);
  SetSpriteAnimationIndex(editor->overview[52].image, HideControlAndSetEntryAnimation_021e96cc_data_021fb3a0[editor->toolGroup.selected].animation);
}
