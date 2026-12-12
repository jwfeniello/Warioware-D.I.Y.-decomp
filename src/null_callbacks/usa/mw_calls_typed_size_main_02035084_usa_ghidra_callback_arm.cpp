/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructSceneBase main_02035084_usa_ghidra_callback
#define ConstructWidgetList_02011758 target_02011758_a1
#define ConstructWidget_0200dcd0 target_0200dcd0_a1
#define ConstructStreamBaseVirtual target_02028464_a2
#define InitSoundHandle target_02005b54_a1
#define ConstructImageBuffer target_01ff81c4_a1
#define ConstructMenuControlBase target_0200fe84_a1
#define ConstructMenuControlBaseB target_0200feb4_a1
#define InitMessageWindow target_020435b8_a1
#define ConstructPanel target_02043d54_a1
#define ConstructSceneControlBase target_02008c18_a1
#define InitAudioStreamFields target_02016fac_a1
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
// [1..4] go to the stream base (ConstructStreamBaseVirtual), [5] the
// vtable of the virtual base, which sits at the offset in vtable[-3].
struct SceneVtables {
    u32 scene;
    u32 streamBase[4];
    u32 virtualBase;
};

extern "C" void *ConstructWidget_0200dcd0(void *);
extern "C" int ConstructMenuControlBase(int);
extern "C" u8 target_020c19f8[];   // the scene control's vtable
extern "C" void *InitSoundHandle(void *);
extern "C" void *ConstructMenuControlBaseB(void *);
extern "C" void *ConstructWidgetList_02011758(void *);
extern "C" void *InitMessageWindow(void *);
extern "C" void *ConstructPanel(void *);
extern "C" void ConstructImageBuffer(void *);
extern "C" void ConstructSceneControlBase(void *);
extern "C" void InitAudioStreamFields(void *);
extern "C" void ConstructStreamBaseVirtual(void *, void *);

// Constructs the scene base (SceneBase in wwdiy/scene.h): the stream base
// and the control, the vtables from `vtables`, then every member object,
// and clears or presets the plain fields; `receiver` points at the control.
extern "C" void * ConstructSceneBase(SceneBase *scene, SceneVtables *vtables)

{
  u32 vtable;
  SceneBase *control;

  ConstructStreamBaseVirtual(scene, vtables->streamBase);
  ConstructMenuControlBase((int)&scene->control);
  vtable = vtables->scene;
  scene->vtable = (void *)vtable;
  // the virtual base's vtable pointer, at the offset in vtable[-3]
  *(u32 *)((u8 *)scene + *(int *)(vtable - 0xc)) = vtables->virtualBase;
  scene->control.vtable = target_020c19f8;
  InitSoundHandle(scene->sounds[0]);
  InitSoundHandle(scene->sounds[1]);
  ConstructMenuControlBaseB(&scene->promptList);
  ConstructWidgetList_02011758(&scene->promptButtons[0]);
  ConstructWidgetList_02011758(&scene->promptButtons[1]);
  ConstructWidgetList_02011758(&scene->promptButtons[2]);
  ConstructWidgetList_02011758(&scene->promptButtons[3]);
  ConstructWidgetList_02011758(&scene->promptButtons[4]);
  ConstructWidgetList_02011758(&scene->promptButtons[5]);
  ConstructWidgetList_02011758(&scene->promptButtons[6]);
  ConstructWidget_0200dcd0(&scene->widgets[0]);
  ConstructWidget_0200dcd0(&scene->widgets[1]);
  ConstructWidget_0200dcd0(&scene->widgets[2]);
  ConstructPanel(scene->panel);
  InitAudioStreamFields(scene->audioStream);
  ConstructImageBuffer(&scene->barImages[0]);
  ConstructImageBuffer(&scene->barImages[1]);
  ConstructSceneControlBase(scene->barTilemap);
  InitMessageWindow(scene->messageWindow);
  scene->sprites.files[0] = 0;
  scene->sprites.files[1] = 0;
  scene->sprites.palette = 0;
  scene->sprites.characters = 0;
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
  scene->unknown23DC = 2;
  scene->unknown23E0 = 2;
  scene->unknown23E4 = 14;
  scene->barAlternate = 1;
  scene->unknown23E6 = 1;
  scene->unknown24C0 = 0;
  scene->unknown24C4 = 0;
  scene->unknown24C5 = 0;
  return scene;
}
