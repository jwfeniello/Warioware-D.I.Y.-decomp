/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveFactorySettings ov006_021e044c_usa_CommitProfileSettings_v0
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define gSaveFlags target_021a5850
#define gSaveRecord2000 target_021a4d24
#define WriteSaveAndWait target_0202c25c
/* NAMES END */
#include "wwdiy/save.h"
#include "wwdiy/factory_settings.h"

extern "C" {
extern u8 gSaveManager[], gSaveRecord2000[];
extern SaveManagerHigh gSaveManagerHigh;
extern unsigned gSaveFlags; /* SaveRecord.flags */
void WriteSaveAndWait(u8 *manager);
}

/* The flags again, read through another symbol as the retail code does. */
#define SAVED_FLAGS                                                                                \
    (*(unsigned *)(gSaveRecord2000 + (OFFSET_OF(SaveRecord, flags) - SAVE_RECORD_2000)))

/* Saves the factory's settings: copies the player's name, the brand name and
 * the sound mode into the save record and writes the save if any of them
 * changed. The names are read as (scene + i)[offset], as the retail code
 * does. */
extern "C" void SaveFactorySettings(FactoryScene *scene) {
    int changed = 0;
    {
        u8 *saved = gSaveManager + OFFSET_OF(SaveRecord, playerName);
        if (saved)
            for (int i = 0; i < SAVE_NAME_BYTES; i++) {
                u8 next = ((u8 *)scene + i)[OFFSET_OF(FactoryScene, name)], old = *saved;
                *saved++ = next;
                if (old != next)
                    changed = 1;
            }
    }
    {
        u8 *saved = gSaveManager + OFFSET_OF(SaveRecord, brand);
        if (saved)
            for (int i = 0; i < SAVE_NAME_BYTES; i++) {
                u8 next = ((u8 *)scene + i)[OFFSET_OF(FactoryScene, brand)], old = *saved;
                *saved++ = next;
                if (old != next)
                    changed = 1;
            }
    }
    u8 soundMode = scene->savedSoundMode;
    if (soundMode != ((SAVED_FLAGS & SAVE_FLAG_SOUND_MODE) != 0)) {
        gSaveFlags = (gSaveFlags & ~SAVE_FLAG_SOUND_MODE) | soundMode;
        changed = 1;
    }
    gSaveManagerHigh.dirty = changed;
    if (gSaveManagerHigh.dirty)
        WriteSaveAndWait(gSaveManager);
}
