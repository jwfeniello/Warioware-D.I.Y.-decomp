#include "generated/prompt_positions.h"
#include "wwdiy/music_editor.h"

extern "C" {
extern MemberCallbackRecord gArrangementCallbacks[];
extern short gArrangementLayoutX[]; /* layout x, see ArrangementLayout */
extern const ArrangementLayout gArrangementLayout[];
extern MusicSong *gMusicSong;
extern int gEditLock;
void ReturnMessageBar(ArrangementScene *), StopSoundEffect(MusicSound *, int),
    PlaySoundEffect(MusicSound *, int), SetArrangementMode(ArrangementScene *, int),
    SelectArrangementSlot(ArrangementScene *, int slot, int),
    MoveDisplayObjectTo(MusicWidget *, short x, short y, unsigned short time, int curve);
int IsArrangementHighlighting(ArrangementScene *), IsArrangementBarEditable(ArrangementScene *, int slot);
short GetArrangementBarY(ArrangementScene *, int slot), GetDisplayObjectX(MusicWidget *),
    GetDisplayObjectY(MusicWidget *);
}

#define SOUND_DROP 51
/* Entries of gArrangementCallbacks. */
#define ARRANGEMENT_CB_PATTERN_RETURNED 106 /* ResetSoundControlState */
#define ARRANGEMENT_CB_PATTERN_DROPPED 107  /* MoveArrangementPattern */
#define SLIDE_TIME 6
#define SLIDE_CURVE 4
/* Frames the bar takes to return to its slot, and pixels per frame. */
#define MIN_RETURN_TIME 2
#define MAX_RETURN_TIME 8
#define RETURN_SPEED 32

/* Bar of a slot, and the x of its place. */
#define BAR(slot) (&scene->widgets[(slot) + ARRANGE_SLOT_WIDGETS])
#define BAR_X(slot) gArrangementLayoutX[((slot) + ARRANGE_SLOT_WIDGETS) * ARRANGE_LAYOUT_SHORTS]
/* The bar's priority and callback, written as byte arithmetic from the scene:
 * the member form folds the 25 into the offset and compiles differently. The
 * loops over all bars fold it. */
#define BAR_BYTES(slot) ((u8 *)scene + ((slot) + ARRANGE_SLOT_WIDGETS) * (int)sizeof(MusicWidget) + 0xE66C)
#define BAR_PRIORITY(slot) BAR_BYTES(slot)[0xDE]
#define BAR_CALLBACK(slot) (*(MemberCallbackRecord *)(BAR_BYTES(slot) + 0xB4))
#define ALL_BARS_CALLBACK(slot) (*(MemberCallbackRecord *)&(&scene->widgets[ARRANGE_SLOT_WIDGETS])[slot].callback)

/* Drop handler of a pattern's bar: ends the drag and resets the priorities
 * DragArrangementPattern raised. Dropped on another slot, the bar slides there
 * and every bar it passes moves one slot over (MoveArrangementPattern then
 * moves the pattern itself); if one of those slots can't be edited nothing
 * moves. Else the bar returns to its slot, in more frames the farther away it
 * is, and the slot is selected again. */
extern "C" void DropArrangementPattern(ArrangementScene *scene, MusicWidget *bar) {
    ReturnMessageBar(scene);
    *(MemberCallbackRecord *)&bar->callback74 = gNoCallback;
    *(MemberCallbackRecord *)&bar->callback5C = gNoCallback;
    StopSoundEffect(&scene->soundEffects, 1);
    PlaySoundEffect(&scene->soundEffects, SOUND_DROP);
    scene->widgets[ARRANGE_PLAYHEAD].priority = 0;
    scene->widgetsA90C[0].priority = 0;
    scene->widgetsA90C[1].priority = 0;
    scene->widgetsCADC[0].priority = 0;
    scene->widgetsCADC[1].priority = 0;
    for (int slot = 0; slot < (u8)gMusicSong->pattern_slots; ++slot) {
        BAR_PRIORITY(slot) = 0;
        scene->widgets[slot].priority = 0;
    }
    scene->widgetsC1FC[2].priority = 0;
    scene->widgets[ARRANGE_DROP_MARKER].priority = 0;

    int allowed = 1;
    if (gEditLock == MUSIC_EDIT_LOCKED)
        allowed = 0;
    /* Dropped before its own slot or the one after it, the pattern stays. */
    int to = scene->dropSlot;
    if (to != -1 && scene->dragSlot != to && scene->dragSlot != to - 1) {
        if (scene->dragSlot < to) {
            for (int slot = scene->dragSlot + 1; slot < scene->dropSlot; ++slot)
                if (!IsArrangementBarEditable(scene, slot))
                    allowed = 0;
        } else {
            for (int slot = to; slot < scene->dragSlot; ++slot)
                if (!IsArrangementBarEditable(scene, slot))
                    allowed = 0;
        }
    }
    if (!allowed) {
        SetArrangementMode(scene, ARRANGE_NORMAL);
        return;
    }
    if (IsArrangementHighlighting(scene))
        return;

    to = scene->dropSlot;
    if (to != -1 && scene->dragSlot != to && scene->dragSlot != to - 1) {
        if (scene->dragSlot < to) {
            short x = BAR_X(to - 1);
            short y = GetArrangementBarY(scene, to - 1);
            MoveDisplayObjectTo(BAR(scene->dragSlot), x, y, SLIDE_TIME, SLIDE_CURVE);
            for (int slot = scene->dragSlot + 1; slot < scene->dropSlot; ++slot) {
                short y = GetArrangementBarY(scene, slot - 1);
                MoveDisplayObjectTo(BAR(slot), gArrangementLayout[slot - 1 + ARRANGE_SLOT_WIDGETS].x, y, SLIDE_TIME,
                                    SLIDE_CURVE);
            }
        } else {
            short y = GetArrangementBarY(scene, to);
            short x = BAR_X(to);
            MoveDisplayObjectTo(BAR(scene->dragSlot), x, y, SLIDE_TIME, SLIDE_CURVE);
            for (int slot = scene->dropSlot; slot < scene->dragSlot; ++slot) {
                short y = GetArrangementBarY(scene, slot + 1);
                MoveDisplayObjectTo(BAR(slot), gArrangementLayout[slot + 1 + ARRANGE_SLOT_WIDGETS].x, y, SLIDE_TIME,
                                    SLIDE_CURVE);
            }
        }
        for (int slot = 0; slot < MUSIC_PATTERNS; ++slot)
            ALL_BARS_CALLBACK(slot) = gNoCallback;
        MemberCallbackRecord callback = gArrangementCallbacks[ARRANGEMENT_CB_PATTERN_DROPPED];
        callback.encodedThisAdjustment -= 112;
        BAR_CALLBACK(scene->dragSlot) = callback;
        scene->flags58 |= 128;
        return;
    }

    short y;
    short x = BAR_X(scene->dragSlot);
    y = GetArrangementBarY(scene, scene->dragSlot);
    int fromX = GetDisplayObjectX(BAR(scene->dragSlot));
    int fromY = GetDisplayObjectY(BAR(scene->dragSlot));
    unsigned short time;
    for (time = MIN_RETURN_TIME; time <= MAX_RETURN_TIME; ++time) {
        int dx = x - fromX;
        int dy = y - fromY;
        int reach = time * RETURN_SPEED;
        if (dx * dx + dy * dy < reach * reach)
            break;
    }
    MoveDisplayObjectTo(BAR(scene->dragSlot), x, y, time, SLIDE_CURVE);
    for (int slot = 0; slot < MUSIC_PATTERNS; ++slot)
        ALL_BARS_CALLBACK(slot) = gNoCallback;
    MemberCallbackRecord callback = gArrangementCallbacks[ARRANGEMENT_CB_PATTERN_RETURNED];
    callback.encodedThisAdjustment -= 112;
    BAR_CALLBACK(scene->dragSlot) = callback;
    scene->flags58 |= 128;
    SelectArrangementSlot(scene, scene->dragSlot, 0);
}
