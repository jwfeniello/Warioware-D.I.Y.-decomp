/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawJobTitle ov015_021e0d18_usa_linear
#define gSaveWriteRecord target_021cb850
#define DrawSpriteText_0203753c target_0203753c
#define DrawSpriteText_0203779c target_0203779c
#define gFont target_021a0a38
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/job_editor.h"

/* GraphicsAppState.game: the game being worked on. */
extern u8 gSaveWriteRecord[];
extern void DrawSpriteText_0203753c(SceneSprite *, void *);
extern void DrawSpriteText_0203779c(SceneSprite *, void *, void *, s32, s32, s32);

/* Draws the game's title (cut to 24 bytes) on the title tab and on the
 * title widget shown above both tabs. The game's address is read as an
 * integer, as in the retail code; reading the global as a pointer
 * schedules the loads differently. */
void DrawJobTitle(JobEditor *editor) {
    u32 game = *(u32 *)(u32)gSaveWriteRecord;
    *(u8 *)(game + JOB_TITLE_END) = 0;
    DrawSpriteText_0203779c(&editor->titleTabWidgets[0], (void *)(game + JOB_TITLE), gFont, 18, 2, 3);
    game = *(u32 *)(u32)gSaveWriteRecord;
    *(u8 *)(game + JOB_TITLE_END) = 0;
    DrawSpriteText_0203753c(&editor->titleWidgets[1], (void *)(game + JOB_TITLE));
}
