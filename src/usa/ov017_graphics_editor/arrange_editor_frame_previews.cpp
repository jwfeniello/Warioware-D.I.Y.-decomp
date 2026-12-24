typedef unsigned char u8;
typedef unsigned short u16;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/save_access.h"

struct SceneControl;
typedef void (SceneControl::*SceneCallback)();

/* The scene as a class whose second base is its control at 0x38. */
struct SceneFirstBase { u8 pad[0x38]; };
struct SceneControlBase { u8 x; };
struct SceneBases : SceneFirstBase, SceneControlBase {};

extern "C" {
extern int gGraphicsSelectorObject;       /* object shown in the animation selector */
extern GraphicsCallback gNoCallback, target_02205524[]; /* the object screen's callback table */
extern int target_022010b8[];             /* timer units per frame for each animation speed */
int GetObjectSize(u8 *, int), CountObjectArts(u8 *, int), GetObjectArtFrameCount(u8 *, int, int),
    GetObjectArtRate(u8 *, int, int);
void SetControlVisibility(void *, int), SetSpriteAnimationIndex(u8 *image, short animation),
    ClearMotion(u8 *motion),
    PushMotionKeyframe(u8 *motion, u16 time, int animation, int x, int y, int, int flags);
}

#define EDITED_GAME ((u8 *)gSaveManager.writeRecord)
#define CALLBACK_PREVIEW_MOTION_END 103
#define ICON_FRAME 0x86      /* + frame; + 8 for a frame that is not used */
#define ICON_FIRST_FRAME 0x8a
#define ICON_OBJECT_SIZE 0x52 /* + object size */

#pragma always_inline on
static inline void MoveListTo(GraphicsWidgetList *list, long x, long y) {
    list->x = x;
    list->y = y;
}

static inline void SetAnimation(GraphicsWidget *widget, short animation) {
    SetSpriteAnimationIndex(widget->image, animation);
}

/* Places a moving preview of each used animation of the object on the top
 * screen, one to four of them centred, each with the marks of its cels and
 * played at its own speed. */
extern "C" void ArrangeEditorFramePreviews(GraphicsObjectMenu *menu) {
    if (gGraphicsSelectorObject == -1) {
        SetControlVisibility(&menu->listC3B8, 0);
        return;
    }
    SetControlVisibility(&menu->listC3B8, 1);
    int size = GetObjectSize(EDITED_GAME, gGraphicsSelectorObject);
    int count = CountObjectArts(EDITED_GAME, gGraphicsSelectorObject);
    int i = 0;
    int shown = 0;
    for (; i < 4; i++) {
        GraphicsWidgetList *panel = &menu->listsC490[i];
        GraphicsWidget *label = &menu->widgetsCDB0[i];
        GraphicsWidget *preview = &menu->animationPreviewSprites[i];
        GraphicsWidget *marks = ((GraphicsWidget(*)[4])menu->frameMarks)[i];
        SetControlVisibility(panel, 0);
        *(SceneCallback *)&preview->callbackA4 = *(SceneCallback *)&gNoCallback;
        int frames = GetObjectArtFrameCount(EDITED_GAME, gGraphicsSelectorObject, i);
        if (frames == 0)
            continue;

        SetAnimation(marks, ICON_FIRST_FRAME);
        for (int j = 1; j < 4; j++)
            SetAnimation(&marks[j], j + ICON_FRAME + (j < frames ? 0 : 8));
        SetControlVisibility(panel, 1);
        short x = (count >= 2 ? shown % 2 * 81 - 40 : 0) + 100;
        short y = (count >= 3 ? shown / 2 * 69 - 34 : 0) + 94;
        MoveListTo(panel, x, y);
        SetAnimation(label, size + ICON_OBJECT_SIZE);
        preview->id = i;
        preview->timer = 0;
        ClearMotion(preview->motion);
        GRAPHICS_WIDGET_ACTIVE_BYTE(preview) |= 2;
        preview->motionSpeed =
            0x1000000 / target_022010b8[GetObjectArtRate(EDITED_GAME, gGraphicsSelectorObject, i)];
        PushMotionKeyframe(preview->motion, 0, -1, 0, 0, 0, 1);
        for (int j = 0; j < frames; j++)
            PushMotionKeyframe(preview->motion, j + 1, -1, 0, 0, 0, 9);
        preview->receiver = static_cast<SceneControlBase *>((SceneBases *)menu);
        GraphicsCallback motionEnd = target_02205524[CALLBACK_PREVIEW_MOTION_END];
        motionEnd.thisAdjust -= 112;
        preview->callbackA4 = motionEnd;
        shown++;
    }
}
