/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadFactorySettings ov006_021e1278_usa_LoadSceneProfileNames
#define gSaveManager target_021a2d24
/* NAMES END */
#include "wwdiy/factory_settings.h"
#include "wwdiy/save.h"
typedef unsigned char u8;
extern "C" SaveManager gSaveManager;
extern "C" u8 gSaveRecord2000[];

/* Copies the name and the brand from the save record into the scene, and
 * the saved sound mode (SAVE_FLAG_SOUND_MODE). */
extern "C" void LoadFactorySettings(FactoryScene *scene) {
  {
    u8 *input = gSaveManager.record.playerName;    /* the name */
    if (input) {
      for (int i = 0; i < FACTORY_NAME_SIZE; i++) {
        scene->name[i] = *input++;
      }
    }
  }
  {
    u8 *input = gSaveManager.record.brand;    /* the brand */
    if (input) {
      for (int i = 0; i < FACTORY_NAME_SIZE; i++) {
        scene->brand[i] = *input++;
      }
    }
  }
  scene->savedSoundMode = (*(int *)(gSaveRecord2000 + FACTORY_SAVE_FLAGS) & 1) ? 1 : 0;
}
