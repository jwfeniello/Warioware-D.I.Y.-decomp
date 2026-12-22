typedef unsigned char u8;
typedef unsigned int u32;

#include "wwdiy/decls/main_data.h"
extern "C" {
extern u8 gTouchInput[];
/* Counters of something the menus count (ov012 and ov013 call this; ov012
 * with index 0); meaning unknown. */
extern u32 IncrementCounter_bss_021a59d4[];
}

/* A word of gTouchInput the check reads; 0x2A30 is 10800, three minutes
 * of frames at 60 per second, so probably a frame counter. */
#define TOUCH_WORD_818(input) (*(u32 *)((input) + 0x818))
#define COUNTER_TIME_LIMIT 0x2a30

/* Adds one to counter `index` (stopping at 0xFFFFFFFF), unless gEditLock is
 * set or the word at gTouchInput + 0x818 has reached 0x2A30. `self` is not
 * used. */
extern "C" void IncrementCounter(void *self, int index) {
    if (gEditLock != 0)
        return;
    if (TOUCH_WORD_818(gTouchInput) < COUNTER_TIME_LIMIT) {
        if (IncrementCounter_bss_021a59d4[index] < 0xffffffffu) IncrementCounter_bss_021a59d4[index]++;
    }
}
