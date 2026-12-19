/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTimedBarText main_0203956c_usa_AnimatePromptText
#define PushMotionKeyframe target_0200d78c
#define gSceneSteps target_020c1478
#define gNoCallback target_020bfc00
#define CountTextCharacters target_0200b4f0
#define MoveMotionIntoPosition target_0200ee98
#define ClearMotion target_0200d814
#define CopyTilemapRectangle target_0200906c
#define FillTilemapSequence target_02009770
#define SetTilemapRectPalette target_02009578
/* NAMES END */
#include "wwdiy/menu_ui.h"
#include "wwdiy/widget.h"

typedef unsigned short u16;

extern "C" {
extern SceneCallback gNoCallback;
int CountTextCharacters(const char *);
void MoveMotionIntoPosition(MenuWidget *), ClearMotion(unsigned char *motion),
    PushMotionKeyframe(unsigned char *motion, int time, int animation, int x, int y, int curve,
                       int flags),
    CopyTilemapRectangle(BgLayer *, int x, int y, int width, int height, unsigned char *from,
                         int fromX, int fromY),
    FillTilemapSequence(BgLayer *, int x, int y, int tile, int width, int height),
    SetTilemapRectPalette(BgLayer *, int x, int y, int width, int height, int palette);
}

/* gSceneSteps entries with a twin of SCENE_STEP_DRAW_BAR_TEXT (0203724c
 * DrawMessageBarText) and of SCENE_STEP_UPDATE_BAR (02037438
 * UpdateMessageBar). */
#define SCENE_STEP_DRAW_BAR_TEXT_ALT 23
#define SCENE_STEP_UPDATE_BAR_ALT_2 51

#define BAR_MOTION(scene) ((scene)->widgets[MENU_BAR_WIDGET].motion)
/* The bar's motion, y in pixels below its place: 0 up, 31 just out of view
 * (the shown bar), 32 hidden. */
#define BAR_HIDDEN_Y 31
#define BAR_PIXELS_PER_FRAME 4
#define BAR_RISE_FRAMES 16
#define FRAMES_PER_CHARACTER 6
#define BAR_TILE 0xE010            /* tile 0x10, palette 14 */
#define BAR_SHOWN_PALETTE 14

/* Shows `text` in the message bar at the bottom of the sub screen: the
 * bar drops out of view from where it is, its text is redrawn while it is
 * out (DrawMessageBarText, at the keyframe event) and it comes up again.
 * With `hold` >= 0 it stays 6 frames a character plus `hold`, drops again
 * and UpdateMessageBar then brings back the default text; a negative `hold`
 * keeps it up. Does nothing without a text or while barTextAllowed is clear. */
extern "C" void ShowTimedBarText(SceneBase *scene, const char *text, int hold) {
    if (!text || !scene->barTextAllowed)
        return;
    MoveMotionIntoPosition(MENU_BAR_WIDGET_OF(scene));
    scene->barText = text;
    int y = MENU_BAR_WIDGET_OF(scene)->y;
    u16 enter = ((MENU_BAR_REST_Y - y) / BAR_PIXELS_PER_FRAME) / 2;
    if (enter < 1)
        enter = 1;
    int length = CountTextCharacters(text);
    u16 risen = enter + BAR_RISE_FRAMES;
    u16 time = risen + length * FRAMES_PER_CHARACTER + (hold >= 0 ? hold : 0);
    u16 drop = time;
    time = time + BAR_RISE_FRAMES;
    u16 dropped = time;
    time = time + 1;
    int finish = (u16)(time);
    MENU_BAR_WIDGET_OF(scene)->x = 2;
    MENU_BAR_WIDGET_OF(scene)->y = 0;
    ClearMotion(BAR_MOTION(scene));
    PushMotionKeyframe(BAR_MOTION(scene), 0, -1, 0, y, MOTION_CURVE_LINEAR, MOTION_KEY_SHOWN);
    PushMotionKeyframe(BAR_MOTION(scene), enter, -1, 0, BAR_HIDDEN_Y, MOTION_CURVE_LINEAR,
                       MOTION_KEY_SHOWN | MOTION_KEY_EVENT);
    PushMotionKeyframe(BAR_MOTION(scene), risen, -1, 0, 0, MOTION_CURVE_LINEAR,
                       MOTION_KEY_SHOWN | MOTION_KEY_EVENT);
    if (hold < 0) {
        scene->widgets[MENU_BAR_WIDGET].done = gNoCallback;
    } else {
        PushMotionKeyframe(BAR_MOTION(scene), drop, -1, 0, 0, MOTION_CURVE_LINEAR,
                           MOTION_KEY_SHOWN);
        PushMotionKeyframe(BAR_MOTION(scene), dropped, -1, 0, BAR_HIDDEN_Y, MOTION_CURVE_HOLD,
                           MOTION_KEY_SHOWN);
        PushMotionKeyframe(BAR_MOTION(scene), finish, -1, 0, MENU_BAR_REST_Y, MOTION_CURVE_HOLD,
                           MOTION_KEY_SHOWN);
        SceneCallback update = gSceneSteps[SCENE_STEP_UPDATE_BAR_ALT_2];
        update.adjust -= SCENE_CALLBACK_ADJUST;
        scene->widgets[MENU_BAR_WIDGET].done = update;
    }
    SceneCallback draw = gSceneSteps[SCENE_STEP_DRAW_BAR_TEXT_ALT];
    draw.adjust -= SCENE_CALLBACK_ADJUST;
    scene->widgets[MENU_BAR_WIDGET].callbackA4 = draw;
    CopyTilemapRectangle(&gSubBg2, 0, BAR_TOP_ROW, 32, 4, scene->barTilemap, 0, 0);
    FillTilemapSequence(&gSubBg2, 4, BAR_TOP_ROW + 1, BAR_TILE, BAR_COLUMNS, BAR_ROWS);
    SetTilemapRectPalette(&gSubBg2, 3, BAR_TOP_ROW, 29, 4, BAR_SHOWN_PALETTE);
}
