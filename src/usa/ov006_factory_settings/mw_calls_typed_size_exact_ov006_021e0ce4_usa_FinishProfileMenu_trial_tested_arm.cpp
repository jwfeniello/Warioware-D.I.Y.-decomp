/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LeaveFactoryForMode32 ov006_021e0ce4_usa_FinishProfileMenu_v0
#define gSaveManagerHigh target_021cad24
#define gSound target_020ca010
#define gSaveManager target_021a2d24
#define WriteSaveAndWait target_0202c25c
#define RequestSceneMode target_02002298
#define StopMusic target_02005f8c
/* NAMES END */
#include "wwdiy/factory_settings.h"
#include "wwdiy/save.h"
typedef unsigned char u8;
extern "C" {
extern u8 gSound[];   /* the sound manager */
extern SaveManager gSaveManager;
extern SaveManagerHigh gSaveManagerHigh;
/* The record from SAVE_RECORD_2000 on, as this function reaches it. */
struct SaveRecord2000 {
  u8 pad[FACTORY_SAVE_PROGRESS_8];
  u8 progress8;                  /* SaveRecord.progressFlags[8] */
};
extern SaveRecord2000 gSaveRecord2000;
void WriteSaveAndWait(SaveManager *);
void RequestSceneMode(void *manager, int mode), StopMusic(u8 *, int);
}
#define SCENE_MODE_32 32

/* Marks the save dirty and writes it. Inlined as in the retail code. */
#pragma always_inline on
/* Sets the flag that the save must be written and, if set, writes it. */
static inline void markChanged(signed char flag) {
  gSaveManagerHigh.dirty = flag;
  if (gSaveManagerHigh.dirty)
    WriteSaveAndWait(&gSaveManager);
}

/* FACTORY_STEP_LEAVE_MODE_32, after the fade of menu item 5: moves save
 * byte progressFlags[8] from 1 to 2 (saving the change) and asks the scene
 * manager for scene mode 32. Probably the item is new while the byte is 1. */
extern "C" void LeaveFactoryForMode32(FactoryScene *scene) {
  if (gSaveRecord2000.progress8 == 1) {
    gSaveRecord2000.progress8 = 2;
    markChanged(1);
  }
  RequestSceneMode(scene->base.manager, SCENE_MODE_32);
  StopMusic(gSound, 16);
}
