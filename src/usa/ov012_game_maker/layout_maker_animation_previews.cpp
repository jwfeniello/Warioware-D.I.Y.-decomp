#include "generated/member_callback.h"
typedef unsigned char u8;
typedef unsigned short u16;
#include "wwdiy/microgame_maker.h"
#include "wwdiy/save_access.h"

/* The scene as a class whose second base is its control at 0x38. */
struct SceneFirstBase { u8 pad[0x38]; };
struct SceneControlBase { u8 x; };
struct SceneBases : SceneFirstBase, SceneControlBase {};

extern "C" {
extern const int target_021ea1b4[];       /* timer units per frame for each animation speed */
extern MemberCallbackRecord gMakerCallbacks[];
int GetObjectSize(u8 *, int), GetObjectArtFrameCount(u8 *, int, int), GetObjectArtRate(u8 *, int, int);
void SetControlVisibility(void *, int), SetSpriteAnimationIndex(u8 *image, short animation), ClearMotion(u8 *motion),
    PushMotionKeyframe(u8 *motion, u16 time, int animation, int x, int y, int, int flags);
}
#define EDITED_GAME ((u8 *)gSaveManager.writeRecord)
#define CALLBACK_PREVIEW_MOTION_END 96
#define ICON_FRAME 0xde      /* + frame; + 8 for a frame that is not used */
#define ICON_FIRST_FRAME 0xe2
#define ICON_OBJECT_SIZE 0x8d /* + object size */

#pragma always_inline on
static inline void MoveListTo(MakerList *list, long x, long y) {
    list->x = x;
    list->y = y;
}

static inline void SetAnimation(MakerWidget *widget, short animation) {
    SetSpriteAnimationIndex(widget->image, animation);
}

/* Lays out the previews of the animations of `object` (its one to four
 * arts): one in the middle, two side by side, three or four in two rows, each
 * playing at its own speed with marks for its frames. With `chosenOnly` set it
 * shows only the animations chosen for an import; object -1 hides them all. */
extern "C" void LayoutMakerAnimationPreviews(MicrogameMaker *scene, int object, int chosenOnly) {
    if (object == -1) {
        SetControlVisibility(&scene->animationPanel, 0);
        return;
    }
    SetControlVisibility(&scene->animationPanel, 1);
    int count = 0;
    for (int i = 0; i < MAKER_ANIMATIONS; i++) {
        SetControlVisibility(&scene->animationRows[i], 0);
        if (GetObjectArtFrameCount(EDITED_GAME, object, i))
            count++;
    }
    int size = GetObjectSize(EDITED_GAME, object);
    int i = 0;
    int shown = 0;
    for (; i < MAKER_ANIMATIONS; i++) {
        if (GetObjectArtFrameCount(EDITED_GAME, object, i) == 0)
            continue;
        if (chosenOnly && !scene->importAnimations[i])
            continue;
        short x = (count >= 2 ? shown % 2 * 81 - 40 : 0) + 100;
        short y = (count >= 3 ? shown / 2 * 69 - 34 : 0) + 94;
        MoveListTo(&scene->animationRows[i], x, y);
        SetControlVisibility(&scene->animationRows[i], 1);

        MakerWidget *preview = &scene->animationPreviews[i];
        preview->flags2C |= 2;
        ClearMotion(preview->motion);
        preview->motionSpeed =
            0x1000000 / target_021ea1b4[GetObjectArtRate(EDITED_GAME, object, i)];
        PushMotionKeyframe(preview->motion, 0, -1, 0, 0, 0, 1);
        PushMotionKeyframe(preview->motion, 1, -1, 0, 0, 0, 9);
        scene->animationPreviews[i].receiver = static_cast<SceneControlBase *>((SceneBases *)scene);
        MemberCallbackRecord motionEnd = gMakerCallbacks[CALLBACK_PREVIEW_MOTION_END];
        motionEnd.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
        *(MemberCallbackRecord *)&scene->animationPreviews[i].callbackA4 = motionEnd;
        scene->animationPreviews[i].id = i;
        SetAnimation(&scene->widgetsE784[i], size + ICON_OBJECT_SIZE);

        int frames = GetObjectArtFrameCount(EDITED_GAME, object, i);
        MakerWidget *marks = scene->frameMarks[i];
        SetSpriteAnimationIndex(marks->image, ICON_FIRST_FRAME);
        for (int j = 1; j < MAKER_FRAMES; j++)
            SetSpriteAnimationIndex(marks[j].image, j < frames ? j + ICON_FRAME : j + ICON_FRAME + 8);
        scene->previewFrame[i] = 0;
        shown++;
    }
}
