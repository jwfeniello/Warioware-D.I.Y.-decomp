typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
#include "generated/member_callback.h"
#include "wwdiy/microgame_editor.h"
#include "wwdiy/save_access.h"
#include "wwdiy/scene.h"

/* EditorControl.attr164 as bit fields. */
struct SpriteAttributes {
  unsigned short tile : 12, palette : 4;
};
struct ControlBits {
  u8 visible : 1;
};
extern "C" {
extern MemberCallbackRecord gMicrogameEditorCallbacks[];
extern u8 gMicrogameEditorFolder[], str_GTCEPri1_NSCR[];
u8 *GetObjectName(u8 *game, int object);
int CountActiveMicrogameObjects(u8 *game);
void PlaySoundEffect(void *, int), SetSpriteAnimationIndex(u8 *image, short animation), SetControlVisibility(void *, int),
    MoveMotionIntoPosition(EditorControl *), PlaceDisplayObject(EditorControl *, short x, short y),
    PlaceDisplayObjectAt(EditorControl *, EditorControl *other), PositionObjectSelectionCursor(MicrogameEditor *),
    LoadEditorBackgrounds(MicrogameEditor *, int),
    DrawObjectLabelText(MicrogameEditor *, int object, EditorControl *, u8 *name, int color),
    ShowObjectInfoPanel(MicrogameEditor *), PositionEditorPanel_02204278(MicrogameEditor *, MemberCallbackRecord),
    SetRomDirectory(u8 *folder), LoadScreenTilemap(BgLayer *, u8 *name, int, int),
    FillTilemapSequence(BgLayer *, int, int, int, int, int);
}
#define CALLBACK_PANEL_IN_PLACE 173
#pragma always_inline on
static inline void SetPalette(EditorControl *control, int palette) {
  ((SpriteAttributes *)&control->attr164)->palette = palette;
}

static inline void RefreshLabels(MicrogameEditor *editor) {
  int count;
  EditorControl *icon;
  EditorControl *label;
  int place;
  EditorControl *plate;
  int id;
  int i;
  count = CountActiveMicrogameObjects(gSaveManager.EditedGameSlot());
  for (place = 0; place < count; place++) {
    if (editor->object == editor->objectOrder[place])
      break;
  }
  for (i = 0; i < count; i++) {
    id = editor->objectOrder[i];
    if (i == place) {
      EditorControl *control = &editor->controls21828[id];
      control->drawOrder = 0;
      SetPalette(control, 0);
      plate = &editor->controls24870[id];
      SetSpriteAnimationIndex(plate->image, 0xdb);
      plate->drawOrder = 0;
      icon = &editor->controls232E0[id];
      icon->drawOrder = 0;
      label = &editor->controls25E00[id];
      SetPalette(label, 0);
      label->drawOrder = 0;
      PlaceDisplayObjectAt(&editor->control22DB8, control);
      editor->control22DB8.drawOrder = 0;
    } else {
      EditorControl *control = &editor->controls21828[id];
      SetPalette(control, 2);
      control->drawOrder = i + 1;
      plate = &editor->controls24870[id];
      plate->drawOrder = i + 1;
      icon = &editor->controls232E0[id];
      icon->drawOrder = i + 1;
      label = &editor->controls25E00[id];
      SetPalette(label, 2);
      label->drawOrder = i + 1;
      SetSpriteAnimationIndex(plate->image, 0xda);
    }
    int step = i - place;
    short x = step + 93;
    short y = 74 - (step + 1) * 14;
    PlaceDisplayObject(plate, x, y);
    PlaceDisplayObject(icon, x, y);
    PlaceDisplayObject(label, x - 46, y);
    DrawObjectLabelText(editor, id, label, GetObjectName(gSaveManager.EditedGameSlot(), id), i <= place ? 0xe : 0xc);
  }
}

/* Press handler of an object's card in the layer order view: selects the
 * object, shows its name panel, brings its card and label to the front and
 * spreads the labels of the others around it. */
extern "C" void PressEditorOrderObject(MicrogameEditor *editor, EditorControl *card) {
  ((ControlBits *)&editor->panel22F28.flags40)->visible = 1;
  SetControlVisibility(&editor->panel22F28, 1);
  SetRomDirectory(gMicrogameEditorFolder);
  LoadScreenTilemap(gBgLayers, str_GTCEPri1_NSCR, 0, 0);
  FillTilemapSequence(&gMainBg3, 3, 4, 0x1e1, 0x20, 5);
  PlaceDisplayObjectAt(&editor->control22DB8, &editor->controls21828[editor->object]);
  int object = card->id;
  if (editor->object != object) {
    editor->object = object;
    editor->chosenObject = object;
    ShowObjectInfoPanel(editor);
    MemberCallbackRecord callback = gMicrogameEditorCallbacks[CALLBACK_PANEL_IN_PLACE];
    callback.encodedThisAdjustment -= 0x70;
    PositionEditorPanel_02204278(editor, callback);
  }
  MoveMotionIntoPosition(&editor->controls21828[editor->object]);
  RefreshLabels(editor);
  PositionObjectSelectionCursor(editor);
  LoadEditorBackgrounds(editor, 0);
  PlaySoundEffect(editor->soundEffects, 0xd4);
}
