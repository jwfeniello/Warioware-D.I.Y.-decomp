/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteShelfRecord main_020401b0_usa_SaveData
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define MIi_CpuCopyFast target_020955c4
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u32;

/* SaveRecord (0x3000 bytes) and SaveManagerHigh.dirty, as offsets. */
#define SAVE_RECORD_BYTES 0x3000
#define SAVE_HIGH_DIRTY 0xb08          /* gSaveManagerHigh + 0xb08 = SaveManager.dirty */

extern "C" {
extern u32 gSaveManager[];
extern u8 gSaveManagerHigh[];
void MIi_CpuCopyFast(const void *src, void *dst, u32 size);
}

/* Copies the shelf's record copy back to the save record in gSaveManager,
 * setting the save manager's dirty flag if any word differs. */
extern "C" void WriteShelfRecord(Shelf *shelf)
{
    u32 *src = (u32 *)shelf->record;
    u32 *dst = gSaveManager;
    for (s32 i = 0; i < SAVE_RECORD_BYTES / sizeof(u32); i++) {
        if (*src++ != *dst++) gSaveManagerHigh[SAVE_HIGH_DIRTY] = 1;
    }

    MIi_CpuCopyFast(shelf->record, gSaveManager, SAVE_RECORD_BYTES);
}
