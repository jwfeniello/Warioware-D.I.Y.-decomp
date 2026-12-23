#include "wwdiy/save_access.h"
#include "wwdiy/factory_settings.h"

extern "C" {
void WriteSaveAndWait(GameSave *);
}

/* Saves the factory's settings: copies the player's name, the brand name and
 * the sound mode into the save record and writes the save if any of them
 * changed. The names are read as (scene + i)[offset], as the retail code
 * does. */
extern "C" void SaveFactorySettings(FactoryScene *scene) {
    int changed = 0;
    {
        u8 *saved = gSaveManager.record.playerName;
        if (saved)
            for (int i = 0; i < SAVE_NAME_BYTES; i++) {
                if (*saved != ((u8 *)scene + i)[OFFSET_OF(FactoryScene, name)])
                    changed = 1;
                *saved++ = ((u8 *)scene + i)[OFFSET_OF(FactoryScene, name)];
            }
    }
    {
        u8 *saved = gSaveManager.record.brand;
        if (saved)
            for (int i = 0; i < SAVE_NAME_BYTES; i++) {
                if (*saved != ((u8 *)scene + i)[OFFSET_OF(FactoryScene, brand)])
                    changed = 1;
                *saved++ = ((u8 *)scene + i)[OFFSET_OF(FactoryScene, brand)];
            }
    }
    u8 soundMode = scene->savedSoundMode;
    if (soundMode != gSaveManager.HasFlag(SAVE_FLAG_SOUND_MODE)) {
        gSaveManager.PutFlag(SAVE_FLAG_SOUND_MODE, soundMode);
        changed = 1;
    }
    gSaveManager.SetDirty(changed);
    if (gSaveManager.IsDirty())
        WriteSaveAndWait(&gSaveManager);
}
