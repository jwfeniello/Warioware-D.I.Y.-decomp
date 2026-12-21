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
