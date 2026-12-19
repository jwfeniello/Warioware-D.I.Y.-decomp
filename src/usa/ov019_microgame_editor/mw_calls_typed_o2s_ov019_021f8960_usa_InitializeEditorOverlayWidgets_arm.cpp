/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitStageDisplaySprites ov019_021f8960_usa_InitializeEditorOverlayWidgets
#define gMicrogameEditorCallbacks target_0220b5e0
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

/* The scene as a class: its control at 0x38 (MicrogameEditor.control) is a
 * base class, so a scene member pointer converts to a member pointer of the
 * control with static_cast (the this adjustment shrinks by 0x38). */
struct SceneBase {
  u8 base[0x38];
};
struct SceneControl {
  int entry;
};
struct Scene : SceneBase, SceneControl {
};
typedef void (Scene::*Action)();
typedef void (SceneControl::*Callback)();
extern "C" Action gMicrogameEditorCallbacks[];  /* the editor's member callbacks */

/* EditorSprite.flags as bit fields: bit 7 is CONTROL_BUSY. */
struct SpriteFlags {
  unsigned char low : 5, bit5 : 1, unused : 1, busy : 1;
};

#define STAGE_PRESS_CALLBACK 172

/* Prepares the sprites of stageDisplay: each runs on the scene's control,
 * gets editor callback 172 as its press handler (onPress), loses
 * CONTROL_BUSY and gains flag bit 5, and has wordDC set to 1. */
extern "C" void InitStageDisplaySprites(MicrogameEditor *editor) {
  EditorSprite *sprite;
  int i = 0;
  do {
    sprite = editor->stageDisplay.sprites + i;
    /* A derived-to-base conversion, which keeps a null pointer null;
     * &editor->control compiles without that check. */
    sprite->receiver = (SceneControl *)(Scene *)editor;
    *(Callback *)&sprite->onPress = static_cast<Callback>(gMicrogameEditorCallbacks[STAGE_PRESS_CALLBACK]);
    sprite->flags &= ~CONTROL_BUSY;
    ((SpriteFlags *)&sprite->flags)->bit5 = 1;
    sprite->wordDC = 1;
  } while (++i < EDITOR_OBJECTS);
}
