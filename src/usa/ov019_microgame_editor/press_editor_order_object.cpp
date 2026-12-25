typedef unsigned char u8;
typedef unsigned short u16;
typedef signed char s8;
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
#define EDITOR_CB_PANEL_IN_PLACE 173

extern "C" {
void SetControlVisibility(EditorPanel *, u8 visible);
void SetRomDirectory(const char *folder);
void LoadScreenTilemap(BgLayer *, const char *name, int, int);
void FillTilemapSequence(BgLayer *, int x, int y, int tile, int width, int height);
void PlaceDisplayObject(EditorControl *, short x, short y);
void PlaceDisplayObjectAt(EditorControl *, EditorControl *other);
void MoveMotionIntoPosition(EditorControl *);
void SetSpriteAnimationIndex(u8 *image, short animation);
void ShowObjectInfoPanel(MicrogameEditor *);
void PositionEditorPanel_02204278(MicrogameEditor *, ControlStep onFinish);
int CountActiveMicrogameObjects(u8 *game);
char *GetObjectName(u8 *game, int object);
void DrawObjectLabelText(MicrogameEditor *, int object, EditorControl *label, const char *text, int color);
void PositionObjectSelectionCursor(MicrogameEditor *);
void LoadEditorBackgrounds(MicrogameEditor *, int);
void PlaySoundEffect(void *sounds, int sound);

extern u8 gMicrogameEditorCallbacks[2048]; /* EditorStep[] */
extern const char gMicrogameEditorFolder[], str_GTCEPri1_NSCR[];
extern BgLayer gBgLayers[], gMainBg3;
}

/* The game being edited. */
#define EDITED_GAME gSaveManager.EditedGameSlot()

/* EditorControl.attr164 as bit fields. */
struct SpriteAttributes {
    unsigned short tile : 12, palette : 4;
};
/* EditorPanel.flags40 */
struct PanelBits {
    u8 bit0 : 1;
};
#define PALETTE_SELECTED 0
#define PALETTE_OTHER 2
#define ANIM_PICTURE_SELECTED 219
#define ANIM_PICTURE_OTHER 218
/* Text colours of the names up to the selected one and after it. */
#define TEXT_UP_TO_SELECTED 14
#define TEXT_AFTER_SELECTED 12
#define SOUND_SELECT 0xD4

#pragma always_inline on
static inline void SetPalette(EditorControl *control, int palette) {
    ((SpriteAttributes *)&control->attr164)->palette = palette;
}
static inline void SetDrawOrder(EditorControl *control, int order) { control->drawOrder = order; }

/* The four controls of an object in the layer order view: its card on the
 * diagonal and, in the list next to it, the card, a second sprite on it
 * (probably the object's picture frame) and the object's name
 * (OpenEditorObjectOrder). */
static inline EditorControl *DiagonalCard(MicrogameEditor *editor, int object) { return &editor->controls21828[object]; }
static inline EditorControl *ListPicture(MicrogameEditor *editor, int object) { return &editor->controls24870[object]; }
static inline EditorControl *ListCard(MicrogameEditor *editor, int object) { return &editor->controls232E0[object]; }
static inline EditorControl *ListName(MicrogameEditor *editor, int object) { return &editor->controls25E00[object]; }

/* Brings the selected object's controls to the front, dims the others and lays
 * the list out again around the selected object's place. */
static inline void LayOutObjectList(MicrogameEditor *editor) {
    short x, y;
    int id;
    int i;
    int selected;
    int count = CountActiveMicrogameObjects(EDITED_GAME);

    for (selected = 0; selected < count; selected++) {
        if (editor->object == editor->objectOrder[selected])
            break;
    }
    for (i = 0; i < count; i++) {
        id = editor->objectOrder[i];
        if (i == selected) {
            SetDrawOrder(DiagonalCard(editor, id), 0);
            SetPalette(DiagonalCard(editor, id), PALETTE_SELECTED);
            SetSpriteAnimationIndex(ListPicture(editor, id)->image, ANIM_PICTURE_SELECTED);
            SetDrawOrder(ListPicture(editor, id), 0);
            SetDrawOrder(ListCard(editor, id), 0);
            SetPalette(ListName(editor, id), PALETTE_SELECTED);
            SetDrawOrder(ListName(editor, id), 0);
            PlaceDisplayObjectAt(&editor->control22DB8, DiagonalCard(editor, id));
            editor->control22DB8.drawOrder = 0;
        } else {
            SetPalette(DiagonalCard(editor, id), PALETTE_OTHER);
            SetDrawOrder(DiagonalCard(editor, id), i + 1);
            SetDrawOrder(ListPicture(editor, id), i + 1);
            SetDrawOrder(ListCard(editor, id), i + 1);
            SetPalette(ListName(editor, id), PALETTE_OTHER);
            SetDrawOrder(ListName(editor, id), i + 1);
            SetSpriteAnimationIndex(ListPicture(editor, id)->image, ANIM_PICTURE_OTHER);
        }
        int step = i - selected;
        x = step + 93;
        y = 74 - (step + 1) * 14;
        PlaceDisplayObject(ListPicture(editor, id), x, y);
        PlaceDisplayObject(ListCard(editor, id), x, y);
        PlaceDisplayObject(ListName(editor, id), x - 46, y);
        DrawObjectLabelText(editor, id, ListName(editor, id), GetObjectName(EDITED_GAME, id),
                            i <= selected ? TEXT_UP_TO_SELECTED : TEXT_AFTER_SELECTED);
    }
}

/* Press handler of an object's card in the layer order view: selects the
 * object, shows its name panel, brings its card and label to the front and
 * spreads the labels of the others around it. */
extern "C" void PressEditorOrderObject(MicrogameEditor *editor, EditorControl *card)
{
    ((PanelBits *)&editor->panel22F28.flags40)->bit0 = 1;
    SetControlVisibility(&editor->panel22F28, 1);
    SetRomDirectory(gMicrogameEditorFolder);
    LoadScreenTilemap(gBgLayers, str_GTCEPri1_NSCR, 0, 0);
    FillTilemapSequence(&gMainBg3, 3, 4, 481, 32, 5);
    PlaceDisplayObjectAt(&editor->control22DB8, &editor->controls21828[editor->object]);
    int object = card->id;
    if (editor->object != object) {
        editor->object = object;
        editor->chosenObject = object;
        ShowObjectInfoPanel(editor);
        PositionEditorPanel_02204278(editor, EDITOR_CALLBACK(EDITOR_CB_PANEL_IN_PLACE));
    }
    MoveMotionIntoPosition(&editor->controls21828[editor->object]);
    LayOutObjectList(editor);
    PositionObjectSelectionCursor(editor);
    LoadEditorBackgrounds(editor, 0);
    PlaySoundEffect(editor->soundEffects, SOUND_SELECT);
}
