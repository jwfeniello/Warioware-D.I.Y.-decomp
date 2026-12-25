#include "wwdiy/display.h"
#include "wwdiy/microgame_editor.h"
#include "wwdiy/microgame_engine.h"
#include "wwdiy/widget.h"

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;

/* The scene as the receiver of its callbacks: its control base, at 0x38. */
struct SceneHead {
  u8 pad[0x38];
};
struct SceneControlBase {
  u8 entry;
};
struct EditorScene : SceneHead, SceneControlBase {};
typedef void (SceneControlBase::*ControlStep)();
typedef void (EditorScene::*EditorStep)();
#define SET_STEP(field, index) \
  (*(ControlStep *)&(field) = static_cast<ControlStep>(((EditorStep *)gMicrogameEditorCallbacks)[index]))
#define UPDATE_EXAMPLE 74 /* UpdateEditorExample, which types the caption */

#define ROAM_PATH_TICKS 180

extern "C" {
int RandomRangeInclusive_01ff80b4(void *random, int low, int high);
void PushShownMotionKeyframe(void *motion, u16 time, short animation, short x, short y, u8 curve);
void PushMotionKeyframe(void *motion, u16 time, short animation, short x, short y, u8 curve, u8 flags);
void ClearMotion(void *motion);
void SetControlVisibility(EditorControl *, u8 visible);
extern u8 gRandom[];
/* Where the object is (x, y) at each tick of the four roam examples, in
 * pixels from the middle: [enum RoamStyle][tick]. */
extern const s8 gRoamExamplePaths[][ROAM_PATH_TICKS][2];
extern u8 gMicrogameEditorCallbacks[];
}

/* The five example sprites. Their animations are in GTCET.NANR (0x94-0xa9),
 * not looked at; the roles are read from how they move. */
#define PLACE (&editor->exampleControls[0])        /* the location or other object of the example */
#define PATH (&editor->exampleControls[1])         /* probably the arrow along the path */
#define OBJECT (&editor->exampleControls[2])       /* the object itself */
#define PLACE_LABEL (&editor->exampleControls[3])  /* probably the labels, shown for 80 ticks */
#define OBJECT_LABEL (&editor->exampleControls[4])

/* The script of a sprite: START shows it and drops its old keyframes. Each
 * keyframe has a time in ticks, an animation (SAME keeps the one before) and
 * a position from the middle of the screen. MOVE goes on to the next one
 * along a curve; the KEY forms jump there. */
#define SAME (-1)
#define HIDE(sprite) SetControlVisibility(sprite, 0)
#define START(sprite)              \
  SetControlVisibility(sprite, 1); \
  ClearMotion((sprite)->animation)
#define MOVE(sprite, time, animationIndex, x, y, curve) \
  PushShownMotionKeyframe((sprite)->animation, time, animationIndex, x, y, MOTION_CURVE_##curve)
#define KEY_SHOWN(sprite, time, animationIndex, x, y) \
  PushMotionKeyframe((sprite)->animation, time, animationIndex, x, y, MOTION_CURVE_HOLD, MOTION_KEY_SHOWN)
#define KEY_HIDDEN(sprite, time, animationIndex, x, y) \
  PushMotionKeyframe((sprite)->animation, time, animationIndex, x, y, MOTION_CURVE_HOLD, 0)
#define SHOW_LABEL(label, animationIndex, x)    \
  START(label);                                 \
  KEY_HIDDEN(label, 0, animationIndex, x, 0);   \
  KEY_SHOWN(label, 30, SAME, x, 0);             \
  KEY_HIDDEN(label, 110, SAME, x, 0)

#define ONE_TICK 0x1000 /* 20.12 */

/* Starts the animated example of a travel setting on the top screen ("This
 * object travels toward another object."). The travel type, the direction
 * kind and the roam style pick `example` from the option under the stylus;
 * in other states it stays what it was. In each example the object and the
 * place slide in during the first 30 ticks, the labels name them, and then
 * the object moves. A random direction is one of three; a roaming object
 * follows a recorded path. */
extern "C" void StartEditorExample(MicrogameEditor *editor) {
  int i, direction; /* 0 right, 1 up, 2 up and left */
  switch (editor->state.current) {
  case EDITOR_TRAVEL_TYPE:
    editor->example = editor->pickedOption;
    break;
  case EDITOR_GO_DIRECTION_KIND:
    editor->example = editor->pickedValue + EXAMPLE_GO_DIRECTION;
    break;
  case EDITOR_ROAM_STYLE:
    editor->example = editor->pickedOption + EXAMPLE_WIGGLE;
    break;
  }

  switch (editor->example) {
  case EXAMPLE_GO:
  case EXAMPLE_GO_DIRECTION:
  case EXAMPLE_GO_RANDOM:
    direction = RandomRangeInclusive_01ff80b4(gRandom, 0, 2);
    START(OBJECT);
    MOVE(OBJECT, 0, SAME, 0, -96, EASE_OUT);
    MOVE(OBJECT, 30, SAME, 0, 0, EASE_OUT);
    switch (editor->example) {
    case EXAMPLE_GO:
      MOVE(OBJECT, 230, SAME, 0, 0, LINEAR);
      MOVE(OBJECT, 358, SAME, 128, 0, HOLD);
      break;
    case EXAMPLE_GO_DIRECTION:
      MOVE(OBJECT, 230, SAME, 0, 0, LINEAR);
      MOVE(OBJECT, 366, SAME, 96, -96, HOLD);
      break;
    case EXAMPLE_GO_RANDOM:
      switch (direction) {
      case 0:
        MOVE(OBJECT, 240, SAME, 0, 0, LINEAR);
        MOVE(OBJECT, 368, SAME, 128, 0, HOLD);
        break;
      case 1:
        MOVE(OBJECT, 240, SAME, 0, 0, LINEAR);
        MOVE(OBJECT, 336, SAME, 0, -96, HOLD);
        break;
      case 2:
        MOVE(OBJECT, 240, SAME, 0, 0, LINEAR);
        MOVE(OBJECT, 376, SAME, -96, -96, HOLD);
        break;
      }
      break;
    }
    int placeAnimation = editor->example == EXAMPLE_GO ? 0x95 : 0x98;
    START(PLACE);
    MOVE(PLACE, 0, placeAnimation, -128, 0, EASE_OUT);
    MOVE(PLACE, 30, SAME, 0, 0, EASE_OUT);
    SHOW_LABEL(OBJECT_LABEL, 0x99, 0);
    if (editor->example == EXAMPLE_GO) {
      SHOW_LABEL(PLACE_LABEL, 0x9c, 0);
    } else {
      HIDE(PLACE_LABEL);
    }
    START(PATH);
    switch (editor->example) {
    case EXAMPLE_GO:
      KEY_HIDDEN(PATH, 0, SAME, 0, 0);
      KEY_SHOWN(PATH, 140, 0xa3, 0, 0);
      break;
    case EXAMPLE_STOP:
    case EXAMPLE_JUMP:
    case EXAMPLE_SWAP:
    case EXAMPLE_ROAM:
    case EXAMPLE_TARGET:
      break;
    case EXAMPLE_GO_DIRECTION:
      KEY_HIDDEN(PATH, 0, 0xa1, 0, 0);
      KEY_SHOWN(PATH, 140, 0xa2, 0, 0);
      break;
    case EXAMPLE_GO_RANDOM:
      KEY_HIDDEN(PATH, 0, SAME, 0, 0);
      KEY_SHOWN(PATH, 140, direction + 0xa4, 0, 0);
      break;
    case EXAMPLE_GO_TO: /* never here: it has a case of its own below */
      HIDE(PATH);
      break;
    }
    break;
  case EXAMPLE_GO_TO:
    START(OBJECT);
    MOVE(OBJECT, 0, SAME, -120, 0, EASE_OUT);
    MOVE(OBJECT, 30, SAME, -56, 0, HOLD);
    MOVE(OBJECT, 140, SAME, -56, 0, LINEAR);
    MOVE(OBJECT, 252, SAME, 56, 0, HOLD);
    START(PLACE);
    MOVE(PLACE, 0, 0x95, 128, 0, EASE_OUT);
    MOVE(PLACE, 30, SAME, 56, 0, EASE_OUT);
    SHOW_LABEL(OBJECT_LABEL, 0x9a, -56);
    SHOW_LABEL(PLACE_LABEL, 0x9f, 56);
    HIDE(PATH);
    break;
  case EXAMPLE_STOP:
    START(OBJECT);
    MOVE(OBJECT, 0, SAME, -120, 0, LINEAR);
    MOVE(OBJECT, 60, SAME, -120, 0, LINEAR);
    MOVE(OBJECT, 180, SAME, 0, 0, HOLD);
    HIDE(PLACE);
    ClearMotion(PLACE->animation);
    KEY_HIDDEN(PLACE, 0, SAME, 0, 0);
    HIDE(OBJECT_LABEL);
    HIDE(PLACE_LABEL);
    START(PATH);
    KEY_HIDDEN(PATH, 0, SAME, 0, 0);
    KEY_SHOWN(PATH, 180, 0xa7, 0, 0);
    break;
  case EXAMPLE_JUMP:
    START(OBJECT);
    MOVE(OBJECT, 0, SAME, -120, 0, EASE_OUT);
    MOVE(OBJECT, 30, SAME, -56, 0, HOLD);
    MOVE(OBJECT, 140, SAME, 56, 0, HOLD);
    START(PLACE);
    MOVE(PLACE, 0, 0x95, 128, 0, EASE_OUT);
    MOVE(PLACE, 30, SAME, 56, 0, EASE_OUT);
    SHOW_LABEL(OBJECT_LABEL, 0x9a, -56);
    SHOW_LABEL(PLACE_LABEL, 0x9d, 56);
    START(PATH);
    KEY_HIDDEN(PATH, 0, SAME, 0, 0);
    KEY_SHOWN(PATH, 140, 0xa8, -56, 0);
    break;
  case EXAMPLE_SWAP:
    START(OBJECT);
    MOVE(OBJECT, 0, SAME, -128, 0, EASE_OUT);
    MOVE(OBJECT, 30, SAME, -56, 0, HOLD);
    MOVE(OBJECT, 170, SAME, 56, 0, HOLD);
    START(PLACE);
    MOVE(PLACE, 0, 0x94, 128, 0, EASE_OUT);
    MOVE(PLACE, 30, SAME, 56, 0, HOLD);
    MOVE(PLACE, 170, SAME, -56, 0, HOLD);
    SHOW_LABEL(OBJECT_LABEL, 0x9a, -56);
    SHOW_LABEL(PLACE_LABEL, 0x9b, 56);
    START(PATH);
    KEY_HIDDEN(PATH, 0, SAME, 0, 0);
    KEY_SHOWN(PATH, 140, 0xa9, 0, 0);
    KEY_HIDDEN(PATH, 200, 0xa9, 0, 0);
    break;
  case EXAMPLE_ROAM:
  case EXAMPLE_WIGGLE:
  case EXAMPLE_INSECT:
  case EXAMPLE_REFLECT:
  case EXAMPLE_BOUNCE:
    START(OBJECT);
    MOVE(OBJECT, 0, SAME, 0, -96, EASE_OUT);
    MOVE(OBJECT, 30, SAME, 0, 0, HOLD);
    for (i = 0; i < ROAM_PATH_TICKS; i++) {
      int style = editor->example == EXAMPLE_ROAM ? ROAM_INSECT : editor->example - EXAMPLE_WIGGLE;
      MOVE(OBJECT, i + 120, SAME, gRoamExamplePaths[style][i][0], gRoamExamplePaths[style][i][1] + 1, HOLD);
    }
    START(PLACE);
    MOVE(PLACE, 0, 0x97, -128, 0, EASE_OUT);
    MOVE(PLACE, 30, SAME, 0, 0, EASE_OUT);
    SHOW_LABEL(OBJECT_LABEL, 0x99, 0);
    SHOW_LABEL(PLACE_LABEL, 0x9e, 8);
    HIDE(PATH);
    break;
  case EXAMPLE_TARGET:
    START(OBJECT);
    MOVE(OBJECT, 0, SAME, -128, 0, EASE_OUT);
    MOVE(OBJECT, 30, SAME, -56, 0, HOLD);
    MOVE(OBJECT, 155, SAME, -56, 0, LINEAR);
    MOVE(OBJECT, 255, SAME, 44, 0, HOLD);
    START(PLACE);
    MOVE(PLACE, 0, 0x94, 128, 0, EASE_OUT);
    MOVE(PLACE, 30, SAME, 56, 0, EASE_OUT);
    SHOW_LABEL(OBJECT_LABEL, 0x9a, -56);
    SHOW_LABEL(PLACE_LABEL, 0x9b, 56);
    START(PATH);
    KEY_HIDDEN(PATH, 0, SAME, 0, 0);
    KEY_SHOWN(PATH, 140, 0xa0, 0, 0);
    break;
  }

  editor->examplePanel.time = 0;
  SET_STEP(editor->examplePanel.onUpdate, UPDATE_EXAMPLE);
  DISPLAY_VIRTUAL(&editor->examplePanel)->RunFrame(ONE_TICK);
}
