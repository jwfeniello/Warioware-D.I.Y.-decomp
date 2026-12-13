/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateAnimationCostDisplay ov017_021ff0c4_usa_UpdateCounterDisplay
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define gGraphicsSelectorObject target_021a2ba4
#define PlayMotionWithCallback target_0200ee5c
#define gSaveWriteRecord target_021cb850
#define gNoCallback target_020bfc00
#define CountArtBlocks target_02031200
#define GetObjectArtFrameCount target_02031458
#define SetEntryAnimation target_02011960
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SeekControlAnimationToEnd target_0200e360
/* NAMES END */
typedef unsigned char u8;
typedef int s32;
typedef short s16;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern s32 *gSaveWriteRecord;  /* the current game: GraphicsAppState.game of 021cad24 */
extern s32 *gGraphicsSelectorObject;  /* object shown in the animation selector (a number) */
extern GraphicsCallback gNoCallback; /* the empty callback */
/* The tiles and the frame count of animation (object, animation). */
s32 CountArtBlocks(s32 *game, s32 *object, s32 animation);
s32 GetObjectArtFrameCount(s32 *game, s32 *object, s32 animation);
void SetEntryAnimation(void *widget, int frame, int animation);
void SetControlVisibility(void *widget, int on);
void SetSpriteAnimationIndex(void *image, s16 animation);
void SetControlPositionAndRefresh(void *list, int x, int y);
void MoveWidgetToAbsolutePositionAlt(void *list, int x, int y, int a, int b);
void SeekControlAnimationToEnd(void *list);
void PlayMotionWithCallback(void *list, int slot, GraphicsCallback callback);
}

/* GraphicsWidget from its motion member (0x24): originX is at +0x14.
 * Storing originX through a pointer to this compiles like the retail code;
 * a pointer to the widget's own originX is folded differently. */
struct WidgetMotion {
    u8 pad[0x14];
    unsigned short originX;
};

#define ICON_NO_FRAME_COUNT 4 /* costWidgets[0] animation without a frame count */
#define ICON_DIGIT 0xa9       /* + digit */
#define DIGIT_SHIFT 0xb       /* originX of the digits beside a frame count */
#define COUNTER_X 0x48

/* Shows the tile cost of the chosen animation of the selector object in
 * the cost display: costWidgets[0] shows frame count - 1, the digits the
 * animation's tiles (frameCost for an empty one). With `copy` set the
 * frame count icon is 4 and the cost is frameCost x the frame count (the
 * cost of a copy). The digits are shifted 11 px (originX) except for a
 * one-frame animation outside a copy; leading zeros are hidden, and
 * everything is hidden for a cost of 0. With
 * `place` set the display is put at (0, y) and slid to x 0x48. Finally
 * clears the display's callback (PlayMotionWithCallback slot `slot`). */
extern "C" void UpdateAnimationCostDisplay(GraphicsObjectMenu *menu, int y, int place, int slot, int copy)
{
    int copying = copy;
    s32 tiles, frames;

    /* Volatile: the game pointer is loaded again for each call; a plain
     * pointer compiles differently. */
    s32 *volatile *game = &gSaveWriteRecord;
    tiles = CountArtBlocks(*game, gGraphicsSelectorObject, menu->animation);
    frames = GetObjectArtFrameCount(*game, gGraphicsSelectorObject, menu->animation);
    SetEntryAnimation(&menu->costWidgets[COST_FRAME_COUNT], 0,
                      (frames >= 1 && copying == 0) ? frames - 1 : ICON_NO_FRAME_COUNT);
    if (tiles == 0) tiles = menu->frameCost;
    if (copying != 0) tiles = menu->frameCost * frames;
    SetControlVisibility(&menu->costWidgets[0], tiles != 0 ? 1 : 0);
    SetControlVisibility(&menu->costWidgets[1], tiles != 0 ? 1 : 0);
    SetControlVisibility(&menu->costWidgets[2], tiles != 0 ? 1 : 0);
    SetControlVisibility(&menu->costWidgets[3], tiles != 0 ? 1 : 0);
    if (tiles != 0) {
        /* originX is reached through the motion member (see WidgetMotion). */
        WidgetMotion *motion;
        motion = (WidgetMotion *)menu->costWidgets[1].motion;
        motion->originX = (frames == 1 && copying == 0) ? 0 : DIGIT_SHIFT;
        motion = (WidgetMotion *)menu->costWidgets[2].motion;
        motion->originX = (frames == 1 && copying == 0) ? 0 : DIGIT_SHIFT;
        motion = (WidgetMotion *)menu->costWidgets[3].motion;
        motion->originX = (frames == 1 && copying == 0) ? 0 : DIGIT_SHIFT;
        SetSpriteAnimationIndex(menu->costWidgets[1].image, (s16)(tiles % 10 + ICON_DIGIT));
        SetSpriteAnimationIndex(menu->costWidgets[2].image, (s16)(tiles / 10 % 10 + ICON_DIGIT));
        SetSpriteAnimationIndex(menu->costWidgets[3].image, (s16)(tiles / 100 % 10 + ICON_DIGIT));
        SetControlVisibility(&menu->costWidgets[1], 1);
        SetControlVisibility(&menu->costWidgets[2], tiles >= 10);
        SetControlVisibility(&menu->costWidgets[3], tiles >= 100);
    }
    if (place != 0) {
        SetControlPositionAndRefresh(&menu->costList, 0, y);
        MoveWidgetToAbsolutePositionAlt(&menu->costList, COUNTER_X, y, 8, 4);
        SeekControlAnimationToEnd(&menu->costList);
    }
    PlayMotionWithCallback(&menu->costList, slot, gNoCallback);
}
