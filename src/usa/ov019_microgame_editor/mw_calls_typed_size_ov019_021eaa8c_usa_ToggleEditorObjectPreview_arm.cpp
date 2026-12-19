/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleEditorObjectPreview ov019_021eaa8c_usa_ToggleEditorObjectPreview
#define SetDisplaySpriteStartArt target_02032fd8
#define ReadRuleBits target_0202d690
#define gMicrogameEditorCallbacks target_0220b5e0
#define gSaveManagerHigh target_021cad24
#define ClampUnsigned_021e389c target_021e389c
#define FillTileRect_02008ec0 target_02008ec0
#define SetEntryAnimation target_02011960
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
typedef int s32;
#include "wwdiy/microgame_editor.h"

/* The layout that gives the callback table its type: the scene's own
 * control (Parent) sits at 0x38 = 56, so casting a scene member function
 * to a member of the control adjusts `this` by 56. */
struct Receiver {
  u8 base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Callback)();
/* An EditorPanel seen through its vtable; slot 3 is called with 0 when a
 * preview step restarts (meaning unknown). */
struct PanelObject {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3(int);
};
extern "C" {
extern Action gMicrogameEditorCallbacks[];  /* the editor's member callbacks */
extern u8 gSaveManagerHigh[];
extern u8 target_021a0b20[];      /* a tile layer, probably on the sub screen */
int ClampUnsigned_021e389c(int, int, int), ReadRuleBits(u8 *, int, int);
void SetDisplaySpriteStartArt(EditorSprite *, u8 *game, int object),
    FillTileRect_02008ec0(u8 *, int, int, int, int, int),
    SetEntryAnimation(EditorControl *, int, int), SetControlVisibility(EditorPanel *, int);
}

/* The game being edited (data_021cad24 + 0xB2C, CurrentGame). */
#define EDITED_GAME (*(u8 **)(gSaveManagerHigh + 0xb2c))
/* Bits 12-15 of a condition and bits 4-7 of a win condition: the object
 * the condition is about. */
#define CONDITION_OBJECT_BIT 0xC
#define WIN_CONDITION_OBJECT_BIT 4

/* Preview step run from panelF7E8's onUpdate: every 30 ticks (20.12) it
 * shows on spriteFD10 the object the item is about (state 24: the
 * object of the condition being edited; 56: the selected object; 67: the
 * object of the win condition being edited), clears the 24 x 16 tile
 * area at (4, 7) of the layer, flips spriteFD10's switchOn and sets the
 * animation of controlsF8C0[2] to match, shows panelF7E8, resets its
 * time, makes callback 84 the next step and calls the panel's slot 3. */
extern "C" void ToggleEditorObjectPreview(MicrogameEditor *editor) {
  s32 state;
  u8 *game;
  s32 animation;
  u8 on;

  if (editor->panelF7E8.time >= 0x1E000) {
    state = editor->state.current;
    switch (state) {
    case EDITOR_SWITCH_TEST:
      game = EDITED_GAME;
      SetDisplaySpriteStartArt(
          &editor->spriteFD10, game,
          ClampUnsigned_021e389c(
              ReadRuleBits(editor->editingRule.conditions[editor->conditionIndex].bits,
                           CONDITION_OBJECT_BIT, 4),
              0U, 0xEU));
      break;
    case EDITOR_SWITCH_ACTION:
      SetDisplaySpriteStartArt(&editor->spriteFD10, EDITED_GAME, editor->object);
      break;
    case EDITOR_WIN_SWITCH_TEST:
      SetDisplaySpriteStartArt(
          &editor->spriteFD10, EDITED_GAME,
          ReadRuleBits(&editor->editingWinGroup.conditions[editor->conditionIndex].bits,
                       WIN_CONDITION_OBJECT_BIT, 4));
      break;
    }
    FillTileRect_02008ec0(target_021a0b20, 4, 7, 0x18U, 0x10U, 0);
    if (editor->spriteFD10.switchOn == 0) {
      on = 1;
    } else {
      on = 0;
    }
    editor->spriteFD10.switchOn = on;
    if (!(on & 0xFF)) {
      animation = 1;
    } else {
      animation = 0;
    }
    SetEntryAnimation(&editor->controlsF8C0[2], 0, animation);
    SetControlVisibility(&editor->panelF7E8, 1);
    editor->panelF7E8.time = 0;
    *(Callback *)&editor->panelF7E8.onUpdate = static_cast<Callback>(gMicrogameEditorCallbacks[84]);
    ((PanelObject *)&editor->panelF7E8)->slot3(0);
  }
}
