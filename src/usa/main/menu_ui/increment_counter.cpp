typedef unsigned char u8;
typedef unsigned int u32;

#include "wwdiy/decls/main_data.h"
extern "C" {
extern u8 gTouchInput[];
/* Frames spent editing, per SAVE_KIND_* (wwdiy/save.h): the editors' frame
 * updates count here, 0 for games, 1 for records, 2 for comics. The start of
 * SaveRecord.editTime (docs/menu_ui.md). */
extern u32 IncrementCounter_bss_021a59d4[];
}

/* TouchInput.untouchedFrames; 0x2A30 is 10800, three minutes at 60 frames
 * per second. */
#define UNTOUCHED_FRAMES(input) (*(u32 *)((input) + 0x818))
#define IDLE_FRAMES 0x2a30

/* Counts a frame of editing a creation of kind `index` (stopping at
 * 0xFFFFFFFF), unless gEditLock is set or the screen was not touched for
 * three minutes. `self` is not used. */
extern "C" void IncrementCounter(void *self, int index) {
    if (gEditLock != 0)
        return;
    if (UNTOUCHED_FRAMES(gTouchInput) < IDLE_FRAMES) {
        if (IncrementCounter_bss_021a59d4[index] < 0xffffffffu) IncrementCounter_bss_021a59d4[index]++;
    }
}
