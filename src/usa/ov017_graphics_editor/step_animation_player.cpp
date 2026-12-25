typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/save_access.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"

extern "C" {
extern int gGraphicsEditObject, gGraphicsEditAnimation, gGraphicsEditFrame;
extern int target_021ff900[]; /* timer units per frame for each animation speed */
}

/* Icons of playerNumbers[i]. */
#define FRAME_NUMBER_ICON 59       /* + i: a frame of the animation */
#define FRAME_NUMBER_SHOWN_ICON 63 /* + i: the frame shown */
#define FRAME_NUMBER_NONE_ICON 67  /* + i: no such frame */
#define PLAYER_SPEED_ICON 197      /* + speed */
#define PLAYER_START_DELAY -0x8000 /* playerList.timer before the animation starts */

/* The cast makes the compiler add the array's offset to the editor first. */
#define PLAYER_FRAMES ((GraphicsWidgetList *)editor->playerFrames)

#pragma always_inline on
static inline void SetWidgetIcon(GraphicsWidget *widget, int icon) {
    SetSpriteAnimationIndex(widget->image, (short)icon);
}

/* Callback of the paint editor's animation player on the top screen (entry
 * 21 of gPaintScreenCallbacks): wraps the timer into one loop of the
 * animation (frame count x the time per frame of its speed), shows the
 * speed and which frame numbers exist, and then either the frame the timer
 * has reached, with its number highlighted, or, while the animation stands
 * still over the background, the frame being edited. */
extern "C" void StepAnimationPlayer(GraphicsEditor *editor) {
    int time = editor->playerList.timer;
    if (time < 0 && time >= PLAYER_START_DELAY)
        return;
    int count = GetObjectArtFrameCount(gSaveManager.EditedGame(), gGraphicsEditObject,
                                       gGraphicsEditAnimation);
    int duration = target_021ff900[GetObjectArtRate(
        gSaveManager.EditedGame(), gGraphicsEditObject, gGraphicsEditAnimation)];
    unsigned wrapped = (unsigned)time % (duration * count);
    editor->playerList.timer = wrapped;

    SetWidgetIcon(&editor->playerWidgets[PLAYER_SPEED],
                  GetObjectArtRate(gSaveManager.EditedGame(), gGraphicsEditObject,
                                   gGraphicsEditAnimation) +
                      PLAYER_SPEED_ICON);
    editor->playerWidgets[PLAYER_SPEED].imageTimer = 0;
    SetControlVisibility(&editor->playerWidgets[PLAYER_SPEED], !editor->backgroundShown);
    SetControlVisibility(&editor->playerWidgets[PLAYER_PLAYING],
                         editor->animationPlaying && !editor->backgroundShown);
    for (int i = 0; i < 4; i++) {
        GraphicsWidget *number = &editor->playerNumbers[i];
        SetControlVisibility(number, !editor->backgroundShown);
        SetWidgetIcon(number, i < count ? FRAME_NUMBER_ICON + i : FRAME_NUMBER_NONE_ICON + i);
    }

    /* The four frames are hidden once they lie at different places. */
    bool together = true;
    for (int i = 0; i < 3; i++) {
        int next = i + 1;
        if (PLAYER_FRAMES[i].originX != PLAYER_FRAMES[next].originX &&
            PLAYER_FRAMES[i].originY != PLAYER_FRAMES[next].originY)
            together = false;
    }
    for (int i = 0; i < 4; i++)
        SetControlVisibility(&PLAYER_FRAMES[i], !together);
    if (editor->animationPlaying || !editor->backgroundShown) {
        int frame = wrapped / duration % count;
        SetControlVisibility(&PLAYER_FRAMES[frame], 1);
        SetWidgetIcon(&editor->playerNumbers[frame], FRAME_NUMBER_SHOWN_ICON + frame);
    } else {
        SetControlVisibility(&PLAYER_FRAMES[gGraphicsEditFrame], 1);
    }
}
