typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;
#include "wwdiy/canvas.h"
#include "wwdiy/microgame_editor.h"
#include "wwdiy/save_access.h"
#include "wwdiy/scene.h"

/* The scene as the receiver of its callbacks: its control base, at 0x38. */
struct SceneHead {
    u8 pad[0x38];
};
struct SceneControlBase {
    u8 entry;
};
struct EditorScene : SceneHead, SceneControlBase {};
typedef void (EditorScene::*EditorStep)();
typedef void (SceneControlBase::*ControlStep)();
/* Entry `index` of gMicrogameEditorCallbacks as a callback of the control base. */
#define EDITOR_CALLBACK(index) static_cast<ControlStep>(((EditorStep *)gMicrogameEditorCallbacks)[index])
#define SET_CALLBACK(slot, index) (*(ControlStep *)&(slot) = EDITOR_CALLBACK(index))
#define EDITOR_CB_SHOW_LAYER_ORDER 27   /* ShowEditorLayerOrder */
#define EDITOR_CB_SHOW_ITEM_LIST 132    /* ShowEditorItemList */

extern "C" {
void ShowButtonStateAndPlaySound(MicrogameEditor *, EditorControl *, u8 state, int animationOffset, int soundOffset);
void SetControlVisibility(void *control, u8 visible);
void MoveDisplayObjectTo(void *control, short x, int y, u16 frames, u8 curve);
void ShowPassingButtonHint(MicrogameEditor *, const EditorControl *, int index);
void SetMotionReverse(void *control, int reverse);
void FillTilemapRange(BgLayer *, u16 tile);
void RestartMicrogameRuntime(MicrogameRuntime *);
void PositionObjectSpriteOverlays(EditorSprite *);
int CountActiveMicrogameObjects(u8 *game);
s8 GetObjectInOrder(u8 *game, int place);
int IsObjectRuleSlotUsed(u8 *game, int object, int rule);
char *GetObjectName(u8 *game, int object);
void ShowObjectInfoPanel(MicrogameEditor *);
void PositionEditorPanel_02204278(MicrogameEditor *, ControlStep onFinish);
void PlaceDisplayObject(EditorControl *, short x, short y);
void PlaceDisplayObjectAt(EditorControl *, EditorControl *other);
void SetSpriteAnimationIndex(u8 *image, short animation);
void InitCanvasSurface(u8 *surface, int widthTiles, unsigned heightTiles);
void DrawObjectLabelText(MicrogameEditor *, int object, EditorControl *label, const char *text, int color);
void PositionObjectSelectionCursor(MicrogameEditor *);
void ResetEditorIdleTimer(MicrogameEditor *);

extern u8 gMicrogameEditorCallbacks[2048]; /* EditorStep[] */
extern BgLayer gBgLayers[], gMainBg3;
extern ScreenSettings gScreens[2];
}

/* The game being edited. */
#define EDITED_GAME gSaveManager.EditedGameSlot()

/* EditorControl.attr164 as bit fields. */
struct SpriteAttributes {
    unsigned short tile : 12, palette : 4;
};
#define PALETTE_SELECTED 0
#define PALETTE_OTHER 2
#define ANIM_PICTURE_SELECTED 219
#define ANIM_PICTURE_OTHER 218

#pragma always_inline on
static inline void SetPalette(EditorControl *control, int palette) {
    ((SpriteAttributes *)&control->attr164)->palette = palette;
}
/* The three controls of an object's card in the list next to the diagonal, as
 * in UpdateEditorObjectCards: the card, a second sprite on it (probably the
 * object's picture frame) and the object's name. The const versions are a
 * second way to the same controls: with one alone the compiler shares the
 * addresses over the whole loop. */
static inline EditorControl *ListPicture(MicrogameEditor *editor, int object) { return &editor->controls24870[object]; }
static inline EditorControl *ListCard(MicrogameEditor *editor, int object) { return &editor->controls232E0[object]; }
static inline EditorControl *ListName(MicrogameEditor *editor, int object) { return &editor->controls25E00[object]; }
static inline EditorControl *ListPicture(const MicrogameEditor *editor, int object) {
    return (EditorControl *)&editor->controls24870[object];
}
static inline EditorControl *ListCard(const MicrogameEditor *editor, int object) {
    return (EditorControl *)&editor->controls232E0[object];
}
static inline EditorControl *ListName(const MicrogameEditor *editor, int object) {
    return (EditorControl *)&editor->controls25E00[object];
}

/* Press handler of the toolbar's layer order button: sends the object view's
 * buttons away, stops the preview, copies the objects' drawing order into
 * objectOrder for editing and lays the objects' cards out along a diagonal
 * (centred in 15 places), front to back. Next to it a list shows them in the
 * same order, above and below the selected one. Without a selected object the
 * front one is selected. */
extern "C" void OpenEditorObjectOrder(MicrogameEditor *editor, EditorControl *button)
{
    const MicrogameEditor *view = editor;

    ShowButtonStateAndPlaySound(editor, button, 0, 1, 0);
    editor->control.flags |= CONTROL_BUSY;
    SetControlVisibility(&editor->panel21678, 0);
    MoveDisplayObjectTo(&editor->panel21678, 0, 0, 8, 4);
    SET_CALLBACK(editor->panel21678.onFinish, EDITOR_CB_SHOW_LAYER_ORDER);
    SetControlVisibility(&editor->panel22F28, 0);
    ShowPassingButtonHint(editor, button, 0);
    SetMotionReverse(&editor->controls2AC8[TOOLBAR_EXIT], 0);
    SetMotionReverse(&editor->controls2AC8[TOOLBAR_LESSON_EXIT], 0);
    SetMotionReverse(&editor->controls2AC8[TOOLBAR_WIN_CONDITIONS], 0);
    SetMotionReverse(&editor->controls2AC8[TOOLBAR_ORDER_OK], 1);
    SetMotionReverse(&editor->controls2AC8[TOOLBAR_ORDER_CANCEL], 1);
    SetMotionReverse(&editor->controls2AC8[TOOLBAR_LESSON_LEAVE], 0);
    SetMotionReverse(&editor->controls2AC8[TOOLBAR_LESSON_HINT_1], 0);
    SetMotionReverse(&editor->controls2AC8[TOOLBAR_LESSON_HINT_2], 0);
    SetMotionReverse(&editor->panel55E8, 0);
    SetMotionReverse(&editor->panel63B0, 0);
    SetControlVisibility(&editor->controls2AC8[TOOLBAR_TAB_STAGE], 0);
    SetControlVisibility(&editor->controls2AC8[TOOLBAR_TAB_OBJECTS], 0);
    SetControlVisibility(&editor->firstTabPanel, 0);
    SetControlVisibility(&editor->objectPanel, 0);
    gScreens[SCREEN_MAIN].bgPriority[0] = 2;
    gScreens[SCREEN_MAIN].bgPriority[3] = 3;
    FillTilemapRange(&gBgLayers[0], 0);
    FillTilemapRange(&gMainBg3, 0);
    RestartMicrogameRuntime(&editor->runtime);
    for (int i = 0; i < EDITOR_OBJECTS; i++)
        PositionObjectSpriteOverlays(&editor->stageDisplay.sprites[i]);
    SetControlVisibility(&editor->controls6488[6], 0);
    for (int i = 0; i < EDITOR_OBJECTS; i++) {
        SetControlVisibility(&editor->controls21828[i], 0);
        SetControlVisibility(&editor->controls24870[i], 0);
        SetControlVisibility(&editor->controls232E0[i], 0);
        SetControlVisibility(&editor->controls25E00[i], 0);
    }

    for (int i = 0; i < EDITOR_OBJECTS; i++)
        editor->objectOrder[i] = 0;
    for (int i = 0; i < CountActiveMicrogameObjects(EDITED_GAME); i++)
        editor->objectOrder[i] = GetObjectInOrder(EDITED_GAME, i);
    editor->object = -1;
    int count = CountActiveMicrogameObjects(EDITED_GAME);
    if (editor->object == -1 || !IsObjectRuleSlotUsed(EDITED_GAME, editor->object, 0)) {
        editor->chosenObject = editor->object = editor->objectOrder[0];
        ShowObjectInfoPanel(editor);
        PositionEditorPanel_02204278(editor, EDITOR_CALLBACK(EDITOR_CB_SHOW_ITEM_LIST));
    }
    /* pad18[0]: the card's place in the order, EDITOR_OBJECTS without one. */
    for (int i = 0; i < EDITOR_OBJECTS; i++)
        editor->controls21828[i].pad18[0] = EDITOR_OBJECTS;
    for (int i = 0; i < count; i++)
        editor->controls21828[editor->objectOrder[i]].pad18[0] = i;
    int selected;
    for (selected = 0; selected < count; selected++) {
        if (editor->object == editor->objectOrder[selected])
            break;
    }

    int half = (EDITOR_OBJECTS - count) / 2;
    for (int i = 0; i < count; i++) {
        EditorControl *card = &editor->controls21828[editor->objectOrder[i]];
        SetControlVisibility(card, 1);
        card->drawOrder = i + 1;
        int row = i + half;
        if (i == selected)
            SetPalette(card, PALETTE_SELECTED);
        else
            SetPalette(card, PALETTE_OTHER);
        PlaceDisplayObject(card, row * 11 + 54, 135 - row * 5);
    }
    for (int i = 0; i < count; i++) {
        int id = editor->objectOrder[i];
        SetControlVisibility(ListPicture(editor, id), 1);
        SetControlVisibility(ListCard(editor, id), 1);
        SetControlVisibility(ListName(editor, id), 1);
        if (i == selected)
            SetSpriteAnimationIndex(ListPicture(editor, id)->image, ANIM_PICTURE_SELECTED);
        else
            SetSpriteAnimationIndex(ListPicture(editor, id)->image, ANIM_PICTURE_OTHER);
        EditorControl *picture = ListPicture(view, id);
        u8 rank = i + 1;
        picture->drawOrder = rank;
        ListCard(view, id)->drawOrder = rank;
        ListName(view, id)->drawOrder = rank;
        int step = i - selected;
        short x = step + 93;
        short y = 74 - (step + 1) * 14;
        PlaceDisplayObject(picture, x, y);
        PlaceDisplayObject(ListCard(view, id), x, y);
        PlaceDisplayObject(ListName(view, id), x - 46, y);
        InitCanvasSurface(editor->objectImages[id], 8, 2);
        DrawObjectLabelText(editor, id, ListName(view, id), GetObjectName(EDITED_GAME, id), 14);
    }
    editor->control22DB8.drawOrder = selected + 1;
    PositionObjectSelectionCursor(editor);
    PlaceDisplayObjectAt(&editor->control22DB8, &editor->controls21828[editor->object]);
    ResetEditorIdleTimer(editor);
}
