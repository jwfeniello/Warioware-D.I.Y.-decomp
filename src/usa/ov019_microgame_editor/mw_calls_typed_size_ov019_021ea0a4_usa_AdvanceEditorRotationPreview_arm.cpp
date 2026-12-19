/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceEditorRotationPreview ov019_021ea0a4_usa_AdvanceEditorRotationPreview
#define ClampUnsigned_021e389c target_021e389c
#define ReadRuleBits target_0202d690
#define gMicrogameEditorCallbacks target_0220b5e0
#define gRandom target_01ffe200
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
/* NAMES END */
typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
typedef unsigned u32;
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
extern u8 gRandom[];      /* probably a random generator (RandomState) */
int ClampUnsigned_021e389c(int, int, int), ReadRuleBits(u8 *, int, int),
    RandomRangeInclusive_01ff80b4(u8 *, int, int);
}

/* Bits of the action being edited read here: a 2-bit direction mode at
 * bit 36 and a 4-bit direction (0-7) at bit 58. */
#define DIRECTION_MODE_BIT 0x24
#define DIRECTION_BIT 0x3A
enum DirectionMode { DIRECTION_FIXED = 0, DIRECTION_RANDOM = 1, DIRECTION_NONE = 2 };
/* Direction d (0-7) as a 16-bit angle: d x 1/8 turn, starting at 3/4 turn. */
#define DIRECTION_ANGLE(d) ((u16)(((d) << 0xD) + 0xC000))

/* Preview step run from panelF370's onUpdate: clears spriteF5B8's elapsed;
 * once the panel's time reaches 36 ticks (20.12) it restarts the motion
 * preview. State 55 sets angle 0, spriteF6D0's started and clears its
 * elapsed; state 40 sets angle from the action's direction mode (fixed: the
 * stored direction, random: a random one of 8, none: 0). Then resets the
 * time, makes callback 38 the next step and calls the panel's slot 3. */
extern "C" void AdvanceEditorRotationPreview(MicrogameEditor *editor) {
  s32 state;
  u32 mode;

  editor->spriteF5B8.elapsed = 0;
  if (editor->panelF370.time >= 0x24000) {
    state = editor->state.current;
    switch (state) {
    case EDITOR_TARGET_SPEED:
      editor->angle = 0;
      editor->spriteF6D0.started = 1;
      editor->spriteF6D0.elapsed = 0;
      break;
    case EDITOR_GO_SPEED:
      mode = ClampUnsigned_021e389c(
          ReadRuleBits(editor->editingRule.actions[editor->actionIndex].bits,
                       DIRECTION_MODE_BIT, 2),
          0U, 2U);
      switch (mode) {
      case DIRECTION_NONE:
        editor->angle = 0;
        break;
      case DIRECTION_FIXED:
        editor->angle = DIRECTION_ANGLE(ClampUnsigned_021e389c(
            ReadRuleBits(editor->editingRule.actions[editor->actionIndex].bits,
                         DIRECTION_BIT, 4),
            0U, 7U));
        break;
      case DIRECTION_RANDOM:
        editor->angle = DIRECTION_ANGLE(RandomRangeInclusive_01ff80b4(gRandom, 0, 7));
        break;
      }
      break;
    }
    editor->panelF370.time = 0;
    *(Callback *)&editor->panelF370.onUpdate = static_cast<Callback>(gMicrogameEditorCallbacks[38]);
    ((PanelObject *)&editor->panelF370)->slot3(0);
  }
}
