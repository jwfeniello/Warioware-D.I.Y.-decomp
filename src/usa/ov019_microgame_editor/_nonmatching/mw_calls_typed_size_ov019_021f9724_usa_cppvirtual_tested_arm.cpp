/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartEditorExample ov019_021f9724_usa_cppvirtual
#define PushMotionKeyframe target_0200d78c
#define PushShownMotionKeyframe target_0200d75c
#define SetControlVisibility target_0200ea20
#define ClearMotion target_0200d814
#define gRoamExamplePaths target_0220a1bc
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
#define gRandom target_01ffe200
#define gMicrogameEditorCallbacks target_0220b5e0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
#include "wwdiy/microgame_engine.h"
#include "wwdiy/widget.h"

struct DispatchSlot3 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual int method_3(...);
};
extern "C" s32 RandomRangeInclusive_01ff80b4(...);
extern "C" s32 PushShownMotionKeyframe(...);
extern "C" s32 PushMotionKeyframe(...);
extern "C" s32 SetControlVisibility(...);
extern "C" u8 gRandom[];
extern "C" u8 gRoamExamplePaths[];
extern "C" u8 gMicrogameEditorCallbacks[];
extern "C" void ClearMotion(...);
/* Where the object is (x, y) at each tick of the four roam examples, in
 * pixels from the middle: [enum RoamStyle][ROAM_PATH_TICKS][2], signed. */
#define ROAM_PATH_TICKS 180

/* The scene comes as a plain address: with a MicrogameEditor pointer the
 * addresses are computed differently. */
#define AT(member) (scene + (int)&((MicrogameEditor *)0)->member)
#define EXAMPLE (*(int *)AT(example))

/* The five example sprites. Their animations are in GTCET.NANR (0x94-0xa9),
 * not looked at; the roles are read from how they move. */
#define PLACE AT(exampleControls[0])        /* the location or other object of the example */
#define PATH AT(exampleControls[1])         /* probably the arrow along the path */
#define OBJECT AT(exampleControls[2])       /* the object itself */
#define PLACE_LABEL AT(exampleControls[3])  /* probably the labels, shown for 80 ticks */
#define OBJECT_LABEL AT(exampleControls[4])
/* The keyframes of one of them (EditorControl.animation). */
#define MOTION(sprite) ((sprite) + (int)((EditorControl *)0)->animation)

/* Word `word` of entry `index` of the editor's member callback table. Taking
 * 0x70 off the second one makes it a callback of the scene control. */
#define EDITOR_CALLBACK_WORD(index, word) (((s32 *)gMicrogameEditorCallbacks)[(index) * 2 + (word)])

/* Starts the animated example of a travel setting on the top screen ("This
 * object travels toward another object."). The travel type, the direction
 * kind and the roam style pick `example` from the option under the stylus;
 * in other states it stays what it was. Each example sets the keyframes of
 * the five sprites (time in ticks, position from the middle of the screen):
 * the object and the place slide in during the first 30 ticks, then the
 * object moves. A random direction is one of three; a roaming object follows
 * a recorded path. The panel's onUpdate becomes callback 74
 * (UpdateEditorExample), which types its caption. */
extern "C" void StartEditorExample(int scene)
{
  /* one variable: the state, the random direction, the tick and a callback
   * word share a register in the draft */
  int value;
  int example;
  short placeAnimation;

  value = *(int *)AT(state.current);
  if (value == EDITOR_TRAVEL_TYPE) {
    EXAMPLE = *(int *)AT(pickedOption);
  }
  else if (value == EDITOR_GO_DIRECTION_KIND) {
    EXAMPLE = *(int *)AT(pickedValue) + EXAMPLE_GO_DIRECTION;
  }
  else if (value == EDITOR_ROAM_STYLE) {
    EXAMPLE = *(int *)AT(pickedOption) + EXAMPLE_WIGGLE;
  }
  switch (EXAMPLE) {
  case EXAMPLE_GO:
    goto start_from_place;
  case EXAMPLE_STOP:
    SetControlVisibility(OBJECT, 1);
    ClearMotion(MOTION(OBJECT));
    PushShownMotionKeyframe(MOTION(OBJECT), 0, -1, -120, 0, MOTION_CURVE_LINEAR);
    PushShownMotionKeyframe(MOTION(OBJECT), 60, -1, -120, 0, MOTION_CURVE_LINEAR);
    PushShownMotionKeyframe(MOTION(OBJECT), 180, -1, 0, 0, MOTION_CURVE_HOLD);
    SetControlVisibility(PLACE, 0);
    ClearMotion(MOTION(PLACE));
    PushMotionKeyframe(MOTION(PLACE), 0, -1, 0, 0, MOTION_CURVE_HOLD, 0);
    SetControlVisibility(OBJECT_LABEL, 0);
    SetControlVisibility(PLACE_LABEL, 0);
    SetControlVisibility(PATH, 1);
    ClearMotion(MOTION(PATH));
    PushMotionKeyframe(MOTION(PATH), 0, -1, 0, 0, MOTION_CURVE_HOLD, 0);
    PushMotionKeyframe(MOTION(PATH), 180, 0xa7, 0, 0, MOTION_CURVE_HOLD, MOTION_KEY_SHOWN);
    break;
  case EXAMPLE_JUMP:
    SetControlVisibility(OBJECT, 1);
    ClearMotion(MOTION(OBJECT));
    PushShownMotionKeyframe(MOTION(OBJECT), 0, -1, -120, 0, MOTION_CURVE_EASE_OUT);
    PushShownMotionKeyframe(MOTION(OBJECT), 30, -1, -56, 0, MOTION_CURVE_HOLD);
    PushShownMotionKeyframe(MOTION(OBJECT), 140, -1, 56, 0, MOTION_CURVE_HOLD);
    SetControlVisibility(PLACE, 1);
    ClearMotion(MOTION(PLACE));
    PushShownMotionKeyframe(MOTION(PLACE), 0, 0x95, 128, 0, MOTION_CURVE_EASE_OUT);
    PushShownMotionKeyframe(MOTION(PLACE), 30, -1, 56, 0, MOTION_CURVE_EASE_OUT);
    SetControlVisibility(OBJECT_LABEL, 1);
    ClearMotion(MOTION(OBJECT_LABEL));
    PushMotionKeyframe(MOTION(OBJECT_LABEL), 0, 0x9a, -56, 0, MOTION_CURVE_HOLD, 0);
    PushMotionKeyframe(MOTION(OBJECT_LABEL), 30, -1, -56, 0, MOTION_CURVE_HOLD, MOTION_KEY_SHOWN);
    PushMotionKeyframe(MOTION(OBJECT_LABEL), 110, -1, -56, 0, MOTION_CURVE_HOLD, 0);
    SetControlVisibility(PLACE_LABEL, 1);
    ClearMotion(MOTION(PLACE_LABEL));
    PushMotionKeyframe(MOTION(PLACE_LABEL), 0, 0x9d, 56, 0, MOTION_CURVE_HOLD, 0);
    PushMotionKeyframe(MOTION(PLACE_LABEL), 30, -1, 56, 0, MOTION_CURVE_HOLD, MOTION_KEY_SHOWN);
    PushMotionKeyframe(MOTION(PLACE_LABEL), 110, -1, 56, 0, MOTION_CURVE_HOLD, 0);
    SetControlVisibility(PATH, 1);
    ClearMotion(MOTION(PATH));
    PushMotionKeyframe(MOTION(PATH), 0, -1, 0, 0, MOTION_CURVE_HOLD, 0);
    PushMotionKeyframe(MOTION(PATH), 140, 0xa8, -56, 0, MOTION_CURVE_HOLD, MOTION_KEY_SHOWN);
    break;
  case EXAMPLE_SWAP:
    SetControlVisibility(OBJECT, 1);
    ClearMotion(MOTION(OBJECT));
    PushShownMotionKeyframe(MOTION(OBJECT), 0, -1, -128, 0, MOTION_CURVE_EASE_OUT);
    PushShownMotionKeyframe(MOTION(OBJECT), 30, -1, -56, 0, MOTION_CURVE_HOLD);
    PushShownMotionKeyframe(MOTION(OBJECT), 170, -1, 56, 0, MOTION_CURVE_HOLD);
    SetControlVisibility(PLACE, 1);
    ClearMotion(MOTION(PLACE));
    PushShownMotionKeyframe(MOTION(PLACE), 0, 0x94, 128, 0, MOTION_CURVE_EASE_OUT);
    PushShownMotionKeyframe(MOTION(PLACE), 30, -1, 56, 0, MOTION_CURVE_HOLD);
    PushShownMotionKeyframe(MOTION(PLACE), 170, -1, -56, 0, MOTION_CURVE_HOLD);
    SetControlVisibility(OBJECT_LABEL, 1);
    ClearMotion(MOTION(OBJECT_LABEL));
    PushMotionKeyframe(MOTION(OBJECT_LABEL), 0, 0x9a, -56, 0, MOTION_CURVE_HOLD, 0);
    PushMotionKeyframe(MOTION(OBJECT_LABEL), 30, -1, -56, 0, MOTION_CURVE_HOLD, MOTION_KEY_SHOWN);
    PushMotionKeyframe(MOTION(OBJECT_LABEL), 110, -1, -56, 0, MOTION_CURVE_HOLD, 0);
    SetControlVisibility(PLACE_LABEL, 1);
    ClearMotion(MOTION(PLACE_LABEL));
    PushMotionKeyframe(MOTION(PLACE_LABEL), 0, 0x9b, 56, 0, MOTION_CURVE_HOLD, 0);
    PushMotionKeyframe(MOTION(PLACE_LABEL), 30, -1, 56, 0, MOTION_CURVE_HOLD, MOTION_KEY_SHOWN);
    PushMotionKeyframe(MOTION(PLACE_LABEL), 110, -1, 56, 0, MOTION_CURVE_HOLD, 0);
    SetControlVisibility(PATH, 1);
    ClearMotion(MOTION(PATH));
    PushMotionKeyframe(MOTION(PATH), 0, -1, 0, 0, MOTION_CURVE_HOLD, 0);
    PushMotionKeyframe(MOTION(PATH), 140, 0xa9, 0, 0, MOTION_CURVE_HOLD, MOTION_KEY_SHOWN);
    PushMotionKeyframe(MOTION(PATH), 200, 0xa9, 0, 0, MOTION_CURVE_HOLD, 0);
    break;
  case EXAMPLE_ROAM:
    goto roam;
  case EXAMPLE_TARGET:
    SetControlVisibility(OBJECT, 1);
    ClearMotion(MOTION(OBJECT));
    PushShownMotionKeyframe(MOTION(OBJECT), 0, -1, -128, 0, MOTION_CURVE_EASE_OUT);
    PushShownMotionKeyframe(MOTION(OBJECT), 30, -1, -56, 0, MOTION_CURVE_HOLD);
    PushShownMotionKeyframe(MOTION(OBJECT), 155, -1, -56, 0, MOTION_CURVE_LINEAR);
    PushShownMotionKeyframe(MOTION(OBJECT), 255, -1, 44, 0, MOTION_CURVE_HOLD);
    SetControlVisibility(PLACE, 1);
    ClearMotion(MOTION(PLACE));
    PushShownMotionKeyframe(MOTION(PLACE), 0, 0x94, 128, 0, MOTION_CURVE_EASE_OUT);
    PushShownMotionKeyframe(MOTION(PLACE), 30, -1, 56, 0, MOTION_CURVE_EASE_OUT);
    SetControlVisibility(OBJECT_LABEL, 1);
    ClearMotion(MOTION(OBJECT_LABEL));
    PushMotionKeyframe(MOTION(OBJECT_LABEL), 0, 0x9a, -56, 0, MOTION_CURVE_HOLD, 0);
    PushMotionKeyframe(MOTION(OBJECT_LABEL), 30, -1, -56, 0, MOTION_CURVE_HOLD, MOTION_KEY_SHOWN);
    PushMotionKeyframe(MOTION(OBJECT_LABEL), 110, -1, -56, 0, MOTION_CURVE_HOLD, 0);
    SetControlVisibility(PLACE_LABEL, 1);
    ClearMotion(MOTION(PLACE_LABEL));
    PushMotionKeyframe(MOTION(PLACE_LABEL), 0, 0x9b, 56, 0, MOTION_CURVE_HOLD, 0);
    PushMotionKeyframe(MOTION(PLACE_LABEL), 30, -1, 56, 0, MOTION_CURVE_HOLD, MOTION_KEY_SHOWN);
    PushMotionKeyframe(MOTION(PLACE_LABEL), 110, -1, 56, 0, MOTION_CURVE_HOLD, 0);
    SetControlVisibility(PATH, 1);
    ClearMotion(MOTION(PATH));
    PushMotionKeyframe(MOTION(PATH), 0, -1, 0, 0, MOTION_CURVE_HOLD, 0);
    PushMotionKeyframe(MOTION(PATH), 140, 0xa0, 0, 0, MOTION_CURVE_HOLD, MOTION_KEY_SHOWN);
    break;
  case EXAMPLE_GO_DIRECTION:
    goto start_from_place;
  case EXAMPLE_GO_RANDOM:
start_from_place:
    value = RandomRangeInclusive_01ff80b4(gRandom, 0, 2);
    SetControlVisibility(OBJECT, 1);
    ClearMotion(MOTION(OBJECT));
    PushShownMotionKeyframe(MOTION(OBJECT), 0, -1, 0, -96, MOTION_CURVE_EASE_OUT);
    PushShownMotionKeyframe(MOTION(OBJECT), 30, -1, 0, 0, MOTION_CURVE_EASE_OUT);
    example = EXAMPLE;
    if (example == EXAMPLE_GO) {
      PushShownMotionKeyframe(MOTION(OBJECT), 230, -1, 0, 0, MOTION_CURVE_LINEAR);
      PushShownMotionKeyframe(MOTION(OBJECT), 358, -1, 128, 0, MOTION_CURVE_HOLD);
    }
    else if (example == EXAMPLE_GO_DIRECTION) {
      PushShownMotionKeyframe(MOTION(OBJECT), 230, -1, 0, 0, MOTION_CURVE_LINEAR);
      PushShownMotionKeyframe(MOTION(OBJECT), 366, -1, 96, -96, MOTION_CURVE_HOLD);
    }
    else if (example == EXAMPLE_GO_RANDOM) {
      if (value == 0) {
        PushShownMotionKeyframe(MOTION(OBJECT), 240, -1, 0, 0, MOTION_CURVE_LINEAR);
        PushShownMotionKeyframe(MOTION(OBJECT), 368, -1, 128, 0, MOTION_CURVE_HOLD);
      }
      else if (value == 1) {
        PushShownMotionKeyframe(MOTION(OBJECT), 240, -1, 0, 0, MOTION_CURVE_LINEAR);
        PushShownMotionKeyframe(MOTION(OBJECT), 336, -1, 0, -96, MOTION_CURVE_HOLD);
      }
      else if (value == 2) {
        PushShownMotionKeyframe(MOTION(OBJECT), 240, -1, 0, 0, MOTION_CURVE_LINEAR);
        PushShownMotionKeyframe(MOTION(OBJECT), 376, -1, -96, -96, MOTION_CURVE_HOLD);
      }
    }
    if (EXAMPLE == EXAMPLE_GO) {
      placeAnimation = 0x95;
    }
    else {
      placeAnimation = 0x98;
    }
    SetControlVisibility(PLACE, 1);
    ClearMotion(MOTION(PLACE));
    PushShownMotionKeyframe(MOTION(PLACE), 0, placeAnimation, -128, 0, MOTION_CURVE_EASE_OUT);
    PushShownMotionKeyframe(MOTION(PLACE), 30, -1, 0, 0, MOTION_CURVE_EASE_OUT);
    SetControlVisibility(OBJECT_LABEL, 1);
    ClearMotion(MOTION(OBJECT_LABEL));
    PushMotionKeyframe(MOTION(OBJECT_LABEL), 0, 0x99, 0, 0, MOTION_CURVE_HOLD, 0);
    PushMotionKeyframe(MOTION(OBJECT_LABEL), 30, -1, 0, 0, MOTION_CURVE_HOLD, MOTION_KEY_SHOWN);
    PushMotionKeyframe(MOTION(OBJECT_LABEL), 110, -1, 0, 0, MOTION_CURVE_HOLD, 0);
    if (EXAMPLE == EXAMPLE_GO) {
      SetControlVisibility(PLACE_LABEL, 1);
      ClearMotion(MOTION(PLACE_LABEL));
      PushMotionKeyframe(MOTION(PLACE_LABEL), 0, 0x9c, 0, 0, MOTION_CURVE_HOLD, 0);
      PushMotionKeyframe(MOTION(PLACE_LABEL), 30, -1, 0, 0, MOTION_CURVE_HOLD, MOTION_KEY_SHOWN);
      PushMotionKeyframe(MOTION(PLACE_LABEL), 110, -1, 0, 0, MOTION_CURVE_HOLD, 0);
    }
    else {
      SetControlVisibility(PLACE_LABEL, 0);
    }
    SetControlVisibility(PATH, 1);
    ClearMotion(MOTION(PATH));
    switch (EXAMPLE) {
    case EXAMPLE_GO:
      PushMotionKeyframe(MOTION(PATH), 0, -1, 0, 0, MOTION_CURVE_HOLD, 0);
      PushMotionKeyframe(MOTION(PATH), 140, 0xa3, 0, 0, MOTION_CURVE_HOLD, MOTION_KEY_SHOWN);
      break;
    case EXAMPLE_STOP:
      break;
    case EXAMPLE_JUMP:
      break;
    case EXAMPLE_SWAP:
      break;
    case EXAMPLE_ROAM:
      break;
    case EXAMPLE_TARGET:
      break;
    case EXAMPLE_GO_DIRECTION:
      PushMotionKeyframe(MOTION(PATH), 0, 0xa1, 0, 0, MOTION_CURVE_HOLD, 0);
      PushMotionKeyframe(MOTION(PATH), 140, 0xa2, 0, 0, MOTION_CURVE_HOLD, MOTION_KEY_SHOWN);
      break;
    case EXAMPLE_GO_RANDOM:
      PushMotionKeyframe(MOTION(PATH), 0, -1, 0, 0, MOTION_CURVE_HOLD, 0);
      /* the shift pair keeps the retail code */
      PushMotionKeyframe(MOTION(PATH), 140, (short)((u32)((value + 0xa4) * 0x10000) >> 16), 0, 0,
                    MOTION_CURVE_HOLD, MOTION_KEY_SHOWN);
      break;
    case EXAMPLE_GO_TO:
      SetControlVisibility(PATH, 0);
    }
    break;
  case EXAMPLE_GO_TO:
    SetControlVisibility(OBJECT, 1);
    ClearMotion(MOTION(OBJECT));
    PushShownMotionKeyframe(MOTION(OBJECT), 0, -1, -120, 0, MOTION_CURVE_EASE_OUT);
    PushShownMotionKeyframe(MOTION(OBJECT), 30, -1, -56, 0, MOTION_CURVE_HOLD);
    PushShownMotionKeyframe(MOTION(OBJECT), 140, -1, -56, 0, MOTION_CURVE_LINEAR);
    PushShownMotionKeyframe(MOTION(OBJECT), 252, -1, 56, 0, MOTION_CURVE_HOLD);
    SetControlVisibility(PLACE, 1);
    ClearMotion(MOTION(PLACE));
    PushShownMotionKeyframe(MOTION(PLACE), 0, 0x95, 128, 0, MOTION_CURVE_EASE_OUT);
    PushShownMotionKeyframe(MOTION(PLACE), 30, -1, 56, 0, MOTION_CURVE_EASE_OUT);
    SetControlVisibility(OBJECT_LABEL, 1);
    ClearMotion(MOTION(OBJECT_LABEL));
    PushMotionKeyframe(MOTION(OBJECT_LABEL), 0, 0x9a, -56, 0, MOTION_CURVE_HOLD, 0);
    PushMotionKeyframe(MOTION(OBJECT_LABEL), 30, -1, -56, 0, MOTION_CURVE_HOLD, MOTION_KEY_SHOWN);
    PushMotionKeyframe(MOTION(OBJECT_LABEL), 110, -1, -56, 0, MOTION_CURVE_HOLD, 0);
    SetControlVisibility(PLACE_LABEL, 1);
    ClearMotion(MOTION(PLACE_LABEL));
    PushMotionKeyframe(MOTION(PLACE_LABEL), 0, 0x9f, 56, 0, MOTION_CURVE_HOLD, 0);
    PushMotionKeyframe(MOTION(PLACE_LABEL), 30, -1, 56, 0, MOTION_CURVE_HOLD, MOTION_KEY_SHOWN);
    PushMotionKeyframe(MOTION(PLACE_LABEL), 110, -1, 56, 0, MOTION_CURVE_HOLD, 0);
    SetControlVisibility(PATH, 0);
    break;
  case EXAMPLE_WIGGLE:
    goto roam;
  case EXAMPLE_INSECT:
    goto roam;
  case EXAMPLE_REFLECT:
    goto roam;
  case EXAMPLE_BOUNCE:
roam:
    SetControlVisibility(OBJECT, 1);
    ClearMotion(MOTION(OBJECT));
    PushShownMotionKeyframe(MOTION(OBJECT), 0, -1, 0, -96, MOTION_CURVE_EASE_OUT);
    PushShownMotionKeyframe(MOTION(OBJECT), 30, -1, 0, 0, MOTION_CURVE_HOLD);
    value = 0;
    do {
      if (EXAMPLE == EXAMPLE_ROAM) {
        example = ROAM_INSECT;
      }
      else {
        example = EXAMPLE - EXAMPLE_WIGGLE;
      }
      PushShownMotionKeyframe(MOTION(OBJECT), (short)value + 120, -1,
                    (short)(char)gRoamExamplePaths[value * 2 + example * (ROAM_PATH_TICKS * 2)],
                    (char)gRoamExamplePaths[value * 2 + example * (ROAM_PATH_TICKS * 2) + 1] + 1,
                    MOTION_CURVE_HOLD);
      value = value + 1;
    } while (value < ROAM_PATH_TICKS);
    SetControlVisibility(PLACE, 1);
    ClearMotion(MOTION(PLACE));
    PushShownMotionKeyframe(MOTION(PLACE), 0, 0x97, -128, 0, MOTION_CURVE_EASE_OUT);
    PushShownMotionKeyframe(MOTION(PLACE), 30, -1, 0, 0, MOTION_CURVE_EASE_OUT);
    SetControlVisibility(OBJECT_LABEL, 1);
    ClearMotion(MOTION(OBJECT_LABEL));
    PushMotionKeyframe(MOTION(OBJECT_LABEL), 0, 0x99, 0, 0, MOTION_CURVE_HOLD, 0);
    PushMotionKeyframe(MOTION(OBJECT_LABEL), 30, -1, 0, 0, MOTION_CURVE_HOLD, MOTION_KEY_SHOWN);
    PushMotionKeyframe(MOTION(OBJECT_LABEL), 110, -1, 0, 0, MOTION_CURVE_HOLD, 0);
    SetControlVisibility(PLACE_LABEL, 1);
    ClearMotion(MOTION(PLACE_LABEL));
    PushMotionKeyframe(MOTION(PLACE_LABEL), 0, 0x9e, 8, 0, MOTION_CURVE_HOLD, 0);
    PushMotionKeyframe(MOTION(PLACE_LABEL), 30, -1, 8, 0, MOTION_CURVE_HOLD, MOTION_KEY_SHOWN);
    PushMotionKeyframe(MOTION(PLACE_LABEL), 110, -1, 8, 0, MOTION_CURVE_HOLD, 0);
    SetControlVisibility(PATH, 0);
  }
  *(u32 *)AT(examplePanel.time) = 0;
  value = EDITOR_CALLBACK_WORD(74, 1) - 0x70;
  *(u32 *)AT(examplePanel.onUpdate.words[0]) = EDITOR_CALLBACK_WORD(74, 0);
  *(int *)AT(examplePanel.onUpdate.words[1]) = value;
  /* advances the panel by one tick (20.12) */
  ((DispatchSlot3 *)AT(examplePanel))->method_3((int *)AT(examplePanel), 0x1000);
}
