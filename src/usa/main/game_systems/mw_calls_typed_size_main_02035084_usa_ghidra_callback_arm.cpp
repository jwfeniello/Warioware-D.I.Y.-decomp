/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructSceneBase main_02035084_usa_ghidra_callback
#define ConstructSpriteB target_02011758_a1
#define ConstructDisplayObjectB target_0200dcd0_a1
#define ConstructSceneObjectBase target_02028464_a2
#define ConstructSoundPlayer target_02005b54_a1
#define ConstructImageBuffer target_01ff81c4_a1
#define ConstructDisplayContainer target_0200fe84_a1
#define vtable_IMenuBase_020c19f8 target_020c19f8
#define ConstructDisplayContainerB target_0200feb4_a1
#define InitMessageWindow target_020435b8_a1
#define ConstructTutorialBalloon target_02043d54_a1
#define ConstructTilemap target_02008c18_a1
#define InitHelpText target_02016fac_a1
/* NAMES END */
#include "wwdiy/scene.h"
typedef unsigned int u32;
typedef unsigned char u8;

class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
// Clears a callback field. It is stored through a pointer-to-member type,
// as the retail code was compiled; SceneCallback is plain words.
#define CLEAR_CALLBACK(field) (*(Callback *)&(field) = 0)

// The table of vtables a derived class passes in: [0] the scene's vtable,
// [1..4] go to the stream base (ConstructSceneObjectBase), [5] the
// vtable of the virtual base, which sits at the offset in vtable[-3].
struct SceneVtables {
    u32 scene;
    u32 streamBase[4];
    u32 virtualBase;
};

extern "C" void *ConstructDisplayObjectB(void *);
extern "C" int ConstructDisplayContainer(int);
extern "C" u8 vtable_IMenuBase_020c19f8[];   // the scene control's vtable
extern "C" void *ConstructSoundPlayer(void *);
extern "C" void *ConstructDisplayContainerB(void *);
extern "C" void *ConstructSpriteB(void *);
extern "C" void *InitMessageWindow(void *);
extern "C" void *ConstructTutorialBalloon(void *);
extern "C" void ConstructImageBuffer(void *);
extern "C" void ConstructTilemap(void *);
extern "C" void InitHelpText(void *);
extern "C" void ConstructSceneObjectBase(void *, void *);

// Constructs the scene base (SceneBase in wwdiy/scene.h): the stream base
// and the control, the vtables from `vtables`, then every member object,
// and clears or presets the plain fields; `receiver` points at the control.
extern "C" void * ConstructSceneBase(SceneBase *scene, SceneVtables *vtables)

{
  u32 vtable;
  SceneBase *control;

  ConstructSceneObjectBase(scene, vtables->streamBase);
  ConstructDisplayContainer((int)&scene->control);
  vtable = vtables->scene;
  scene->vtable = (void *)vtable;
  // the virtual base's vtable pointer, at the offset in vtable[-3]
  *(u32 *)((u8 *)scene + *(int *)(vtable - 0xc)) = vtables->virtualBase;
  scene->control.vtable = vtable_IMenuBase_020c19f8;
  ConstructSoundPlayer(scene->sounds[0]);
  ConstructSoundPlayer(scene->sounds[1]);
  ConstructDisplayContainerB(&scene->promptList);
  ConstructSpriteB(&scene->promptButtons[0]);
  ConstructSpriteB(&scene->promptButtons[1]);
  ConstructSpriteB(&scene->promptButtons[2]);
  ConstructSpriteB(&scene->promptButtons[3]);
  ConstructSpriteB(&scene->promptButtons[4]);
  ConstructSpriteB(&scene->promptButtons[5]);
  ConstructSpriteB(&scene->promptButtons[6]);
  ConstructDisplayObjectB(&scene->widgets[0]);
  ConstructDisplayObjectB(&scene->widgets[1]);
  ConstructDisplayObjectB(&scene->widgets[2]);
  ConstructTutorialBalloon(scene->panel);
  InitHelpText(scene->helpText);
  ConstructImageBuffer(&scene->barImages[0]);
  ConstructImageBuffer(&scene->barImages[1]);
  ConstructTilemap(scene->barTilemap);
  InitMessageWindow(scene->messageWindow);
  scene->sprites.files[0] = 0;
  scene->sprites.files[1] = 0;
  scene->sprites.cells = 0;
  scene->sprites.animations = 0;
  scene->promptX = 0;
  scene->promptY = 0;
  scene->promptWidth = 0;
  scene->promptHeight = 0;
  scene->textX = 0;
  scene->textY = 0;
  scene->textWidth = 0;
  scene->textHeight = 0;
  scene->promptTiles = 0;
  scene->promptMessage = 0;
  scene->textFirstTile = 0;
  scene->textTop = 0;
  scene->promptControl = 0;
  // the implicit conversion to the control base: null stays null
  control = scene;
  if (scene != 0) {
    control = (SceneBase *)&scene->control;
  }
  scene->receiver = control;
  CLEAR_CALLBACK(scene->onFirst);
  CLEAR_CALLBACK(scene->onSecond);
  CLEAR_CALLBACK(scene->onThird);
  CLEAR_CALLBACK(scene->onOpen);
  CLEAR_CALLBACK(scene->confirmFirst);
  CLEAR_CALLBACK(scene->confirmOther);
  scene->closeSound = 12;
  scene->openSound = 11;
  scene->unknown198 = 1;
  scene->paletteCycleTime = 0;
  scene->unknown2338 = 0;
  scene->barMessage = 0;
  scene->barShownMessage = 0;
  scene->barDefaultMessage = 0;
  scene->barPendingMessage = 0;
  scene->barText = 0;
  scene->barPenX = 2;
  scene->barPenY = 2;
  scene->barColor = 14;
  scene->barAlternate = 1;
  scene->barTextAllowed = 1;
  scene->editorIdleTimer = 0;
  scene->unknown24C4 = 0;
  scene->unknown24C5 = 0;
  return scene;
}
