/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeStaffRollResources ov011_021e0324_usa_cppvirtual
#define FreeHeapLocked target_0200274c
#define gMessageBank target_021a2760
#define FreeResourceSlot target_0200c390
#define DestroySceneWidgetResources target_02035ad4
/* NAMES END */
#include "wwdiy/staff_roll.h"

/* The scene's control (SceneBase.control), a widget list: its virtual
 * slot 9 releases the attached controls. */
struct StaffControl {
  virtual void method_0();
  virtual void method_1();
  virtual void method_2();
  virtual void method_3();
  virtual void method_4();
  virtual void method_5();
  virtual void method_6();
  virtual void method_7();
  virtual void method_8();
  virtual void ReleaseControls();
};
extern "C" unsigned char gMessageBank[];
extern "C" void FreeHeapLocked(void *);
extern "C" void FreeResourceSlot(unsigned char *, int);
extern "C" void DestroySceneWidgetResources(StaffRoll *);

/* Frees what the set-up loaded: the scene base's resources, the controls
 * attached to the scene's control, the two Staffroll files, the font
 * file and message bank STAFF_MESSAGE_BANK. Also run before the set-up. */
extern "C" void FreeStaffRollResources(StaffRoll *scene) {
  DestroySceneWidgetResources(scene);
  ((StaffControl *)&scene->base.control)->ReleaseControls();
  if (scene->sprites.files[0] != 0) {
    FreeHeapLocked(scene->sprites.files[0]);
    scene->sprites.files[0] = 0;
  }
  if (scene->sprites.files[1] != 0) {
    FreeHeapLocked(scene->sprites.files[1]);
    scene->sprites.files[1] = 0;
  }
  if (scene->fontFile != 0) {
    FreeHeapLocked(scene->fontFile);
    scene->fontFile = 0;
  }
  FreeResourceSlot(gMessageBank, STAFF_MESSAGE_BANK);
}
