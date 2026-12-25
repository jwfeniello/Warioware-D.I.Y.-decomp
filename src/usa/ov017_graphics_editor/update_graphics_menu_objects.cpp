#include "generated/member_callback.h"
#include "wwdiy/graphics_editor.h"
#include "wwdiy/save.h"
#include "wwdiy/save_access.h"
#include "wwdiy/saved_microgame.h"

typedef signed char s8;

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

extern "C" {
int GetObjectArtRate(u8 *game, int object, int art);
int GetObjectArtFrameCount(u8 *game, int object, int art);
void SetControlVisibility(void *control, int visible);
void SetSpriteAnimationIndex(u8 *image, short animation);
void SetSpriteAnimationIfChanged(u8 *image, short animation);
void SetMotionOffset(GraphicsWidgetList *, short x, short y);
void PlaceDisplayObject(GraphicsWidget *, short x, short y);
void MoveDisplayObjectTo(void *, short x, short y, int frames, int curve);
extern int gGraphicsEditTarget, gGraphicsEditObject, gGraphicsEditAnimation, gGraphicsEditFrame;
extern u8 gPaintScreenCallbacks[];
extern MemberCallbackRecord gNoCallback;
}

#define EDITED_GAME gSaveManager.EditedGameSlot()
#define STEP(field) (*(ControlStep *)&(field))
#define STEP_ANIMATION_PLAYER 21 /* StepAnimationPlayer */

/* What the player shows. The first two stay false on the background. */
#define PLAYING (editor->animationPlaying && !editor->backgroundShown)
#define SIDE_BY_SIDE (!editor->animationPlaying && !editor->backgroundShown)
#define YES_NO(condition) ((condition) ? 1 : 0)

/* Animations of the top screen's sprites; `size` is the object's (0-3). */
#define SPRITE_SPEED 0xc5          /* + speed */
#define SPRITE_NUMBER 0x3b         /* + cel, as the next four */
#define SPRITE_NUMBER_UNUSED 0x43
#define SPRITE_LABEL 0x88
#define SPRITE_LABEL_EDITED 0x8c
#define SPRITE_LABEL_UNUSED 0x90
#define SPRITE_CURSOR 0x6d         /* + size, as the next three */
#define SPRITE_BORDER_ON_STAGE 0x72
#define SPRITE_BORDER 0x76
#define SPRITE_BORDER_UNUSED 0x7e

/* Positions on the top screen. */
#define CENTER_X 128
#define CENTER_Y 96
#define CEL_X(cel) ((cel) % 2 * 100 + 88)
#define CEL_Y(cel) ((cel) / 2 * 70 + 61)

#define FRAMES 8
#define CURVE 4 /* MOTION_CURVE_EASE_OUT */

static inline void SetAnimation(GraphicsWidget *widget, short animation) {
  SetSpriteAnimationIndex(widget->image, animation);
}

/* The record of the object being edited. The enums only tell the compiler to
 * keep both values as variables of their own, as the original does; plain
 * ones are put into the address directly and give other registers. */
enum GameAddress { GAME_ADDRESS_MAX = 0x7fffffff };
enum ObjectNumber { OBJECT_NUMBER_MAX = 0x7fffffff };
static inline SavedObject *EditedObject() {
  GameAddress game = (GameAddress)(int)EDITED_GAME;
  ObjectNumber object = (ObjectNumber)gGraphicsEditObject;
  return &((SavedMicrogame *)game)->objects[object];
}

/* Lays out the object's cels on the top screen: the four side by side, one
 * in the middle while the animation plays, or in its place on the
 * background. Hidden unless a whole object is edited. `immediate` places
 * them without sliding. */
extern "C" void UpdateGraphicsMenuObjects(GraphicsEditor *editor, int immediate) {
  if (!(!editor->subEdit && gGraphicsEditTarget == GRAPHICS_EDIT_OBJECT)) {
    SetControlVisibility(&editor->playerList, 0);
    return;
  }
  SetControlVisibility(&editor->playerList, 1);
  int speed = GetObjectArtRate(EDITED_GAME, gGraphicsEditObject, gGraphicsEditAnimation);
  SetAnimation(&editor->playerWidgets[PLAYER_SPEED], speed + SPRITE_SPEED);
  editor->playerWidgets[PLAYER_SPEED].imageTimer = 0;
  SetControlVisibility(&editor->playerWidgets[PLAYER_SPEED], !editor->backgroundShown);
  SetControlVisibility(&editor->playerWidgets[PLAYER_PLAYING], YES_NO(PLAYING));

  int count = GetObjectArtFrameCount(EDITED_GAME, gGraphicsEditObject, gGraphicsEditAnimation);
  for (int i = 0; i < MICROGAME_ART_FRAMES; i++) {
    SetControlVisibility(&editor->playerNumbers[i], YES_NO(PLAYING));
    SetAnimation(&editor->playerNumbers[i], i < count ? i + SPRITE_NUMBER : i + SPRITE_NUMBER_UNUSED);
  }
  for (int i = 0; i < MICROGAME_ART_FRAMES; i++) {
    SetAnimation(&editor->frameNumbers[i], i + (i == gGraphicsEditFrame ? SPRITE_LABEL_EDITED
                                                : i < count             ? SPRITE_LABEL
                                                                        : SPRITE_LABEL_UNUSED));
    SetControlVisibility(&editor->frameNumbers[i], YES_NO(SIDE_BY_SIDE));
  }
  for (int i = 0; i < MICROGAME_ART_FRAMES; i++) {
    if (editor->backgroundShown)
      SetAnimation(&editor->frameBorders[i], editor->objectSize + SPRITE_BORDER_ON_STAGE);
    else
      SetAnimation(&editor->frameBorders[i], editor->objectSize + SPRITE_BORDER);
    SetSpriteAnimationIfChanged(editor->playerWidgets[PLAYER_CURSOR].image, editor->objectSize + SPRITE_CURSOR);
  }

  /* `long` for its registers: with int, i and sprite swap theirs. */
  for (long i = 0; i < MICROGAME_ART_FRAMES; i++) {
    GraphicsWidget *back = &editor->backdropSprites[i];
    back->imagePriority = 0;
    GraphicsWidget *sprite = &editor->objectFrameSprites[i];
    sprite->imagePriority = 0;
    GraphicsWidget *border = &editor->frameBorders[i];
    border->imagePriority = 0;
    short x, y;
    if (SIDE_BY_SIDE) {
      x = CEL_X(i);
      y = CEL_Y(i);
    } else if (!editor->backgroundShown) {
      x = CENTER_X;
      y = CENTER_Y;
    } else {
      SavedObject *object = EditedObject();
      x = (s8)object->stageOffsetX + CENTER_X;
      y = (s8)object->stageOffsetY + CENTER_Y;
      back->imagePriority = 2;
      sprite->imagePriority = 2;
      border->imagePriority = 2;
    }
    if (immediate)
      SetMotionOffset(&editor->playerFrames[i], x, y);
    else
      MoveDisplayObjectTo(&editor->playerFrames[i], x, y, FRAMES, CURVE);
    SetControlVisibility(back, !editor->backgroundShown);
    SetControlVisibility(sprite, 1);
  }
  for (; count < MICROGAME_ART_FRAMES; count++) { /* the cels not used */
    SetControlVisibility(&editor->backdropSprites[count], 0);
    SetControlVisibility(&editor->objectFrameSprites[count], 0);
    SetAnimation(&editor->frameBorders[count], editor->objectSize + SPRITE_BORDER_UNUSED);
  }

  SetControlVisibility(&editor->playerWidgets[PLAYER_CURSOR], YES_NO(!editor->animationPlaying || editor->backgroundShown));
  SetControlVisibility(&editor->playerWidgets[PLAYER_EDITED_MARK], YES_NO(SIDE_BY_SIDE));
  if (editor->backgroundShown) {
    SavedObject *object = EditedObject();
    PlaceDisplayObject(&editor->playerWidgets[PLAYER_CURSOR], (s8)object->stageOffsetX + CENTER_X,
                       (s8)object->stageOffsetY + CENTER_Y);
    editor->playerWidgets[PLAYER_CURSOR].imagePriority = 2;
  } else {
    int cel = gGraphicsEditFrame;
    short x = CEL_X(cel), y = CEL_Y(cel);
    if (immediate)
      PlaceDisplayObject(&editor->playerWidgets[PLAYER_CURSOR], x, y);
    else
      MoveDisplayObjectTo(&editor->playerWidgets[PLAYER_CURSOR], x, y, FRAMES, CURVE);
    editor->playerWidgets[PLAYER_EDITED_MARK].x = x - (editor->objectSize + 1) * 8 - 12;
    editor->playerWidgets[PLAYER_EDITED_MARK].y = y + 16;
    editor->playerWidgets[PLAYER_CURSOR].imagePriority = 0;
  }
  SetControlVisibility(&editor->playerWidgets[PLAYER_SPEED], YES_NO(PLAYING));
  SetControlVisibility(&editor->playerWidgets[PLAYER_PLAYING], YES_NO(PLAYING));

  /* The player runs while there is one cel to show in turn. */
  if (editor->animationPlaying || editor->backgroundShown) {
    ControlStep running = STEP(editor->playerList.updateCallback);
    if (running)
      return;
    editor->playerList.timer = -0x8000;
    STEP(editor->playerList.updateCallback) =
        static_cast<ControlStep>(((EditorStep *)gPaintScreenCallbacks)[STEP_ANIMATION_PLAYER]);
  } else {
    for (int i = 0; i < MICROGAME_ART_FRAMES; i++)
      SetControlVisibility(&editor->playerFrames[i], 1);
    *(MemberCallbackRecord *)&editor->playerList.updateCallback = gNoCallback;
  }
}
