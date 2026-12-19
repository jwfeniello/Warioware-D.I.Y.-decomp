/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartEventScript main_0204ed34_usa_BindSceneScriptControls
#define gEventSceneCallbacks target_020c28d0
#define gEventHandLayout target_020b86d8
#define AddDisplayChild target_02010eb0
#define SetUpSceneBalloon target_02039d9c
#define HideMask target_02045e50
#define SetSpriteAnimParams target_020118bc
#define SetUpEventProcSprite target_02046ca8
#define ResumeTutorialScript target_02046d6c
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "wwdiy/script_commands.h"

/* The picture of the event processor's prompt sprite. */
#define PROMPT_SPRITE_CELL 38
extern "C" {
extern SceneCallback gEventSceneCallbacks[];
extern u8 gEventHandLayout[];
void AddDisplayChild(SceneList *list, EventProc *child);
void SetUpSceneBalloon(EventScene *);
void HideMask(MenuMask *);
void SetSpriteAnimParams(MenuSprite *, int cells, int animations, int);
void SetUpEventProcSprite(EventProc *, int cells, int animations, int, int cell);
int ResumeTutorialScript(EventProc *); /* whether a script is loaded */
}

/* The scene seen as a class whose second base, at 0x38, is its control; the
 * cast keeps a null pointer null, as the retail code does. */
struct SceneStart {
  u8 pad[0x38];
};
struct SceneControl {
  int vtable;
};
struct SceneClass : SceneStart, SceneControl {};
#define CONTROL_OF(scene) ((void *)(SceneControl *)(SceneClass *)(scene))

/* A sprite's virtual slots up to the one that places it by a layout record and
 * sets the object its callbacks run on. */
struct SpriteMethods {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void slot8();
  virtual void slot9();
  virtual void slot10();
  virtual void slot11();
  virtual void slot12();
  virtual void slot13();
  virtual void setUp(const void *layout, void *receiver);
};

/* Lets the tutorial script run the stage, if one is loaded: puts the event
 * processor among the scene's controls and connects it with what it works with, the
 * speech balloon, the spotlight, the pointing hand and the fade, and sets the
 * callbacks for leaving and for changing to another screen. */
extern "C" void StartEventScript(EventScene *scene) {
  AddDisplayChild(&scene->base.control, &scene->script);
  if (ResumeTutorialScript(&scene->script)) {
    SetUpSceneBalloon(scene);
    ((TutorialBalloon *)scene->base.panel)->list.receiver = CONTROL_OF(scene);
    {
      SceneCallback callback = gEventSceneCallbacks[EVENT_CB_MESSAGE_TAG];
      callback.adjust -= SCENE_CALLBACK_ADJUST;
      ((TutorialBalloon *)scene->base.panel)->list.callbackA4 = callback;
    }
    HideMask(&scene->mask);
    scene->mask.receiver = CONTROL_OF(scene);
    SetSpriteAnimParams(&scene->hand, scene->spriteSet.cells, scene->spriteSet.animations, 0);
    ((SpriteMethods *)&scene->hand)->setUp(gEventHandLayout, CONTROL_OF(scene));
    SetControlVisibility(&scene->hand, 0);
    SetUpEventProcSprite(&scene->script, scene->spriteSet.cells, scene->spriteSet.animations, 0,
                         PROMPT_SPRITE_CELL);
    scene->script.list.receiver = CONTROL_OF(scene);
    scene->script.animation = (MenuSprite *)&scene->fade;
    scene->script.control120 = &scene->hand;
    scene->script.balloon = (TutorialBalloon *)scene->base.panel;
    scene->script.mask = &scene->mask;
    scene->script.promptList = (int)&scene->base.promptList;
    {
      SceneCallback callback = gEventSceneCallbacks[EVENT_CB_LEAVE];
      callback.adjust -= SCENE_CALLBACK_ADJUST;
      scene->script.callback2E0 = callback;
    }
    {
      SceneCallback callback = gEventSceneCallbacks[EVENT_CB_REQUEST_SCENE];
      callback.adjust -= SCENE_CALLBACK_ADJUST;
      scene->script.callback2E8 = callback;
    }
    {
      SceneCallback callback = gEventSceneCallbacks[EVENT_CB_REPLACE_SCENE];
      callback.adjust -= SCENE_CALLBACK_ADJUST;
      scene->script.callback2F0 = callback;
    }
  }
}
