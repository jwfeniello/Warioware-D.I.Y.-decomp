/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IncrementCounter main_02039d4c_usa_IncrementCounter
#define gTouchInput target_020c97d8
#define gEditLock target_021a2c24
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;

extern "C" {
extern int gEditLock;
extern u8 gTouchInput[];
/* Counters of something the menus count (ov012 and ov013 call this; ov012
 * with index 0); meaning unknown. */
extern u32 target_021a59d4[];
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
        if (target_021a59d4[index] < 0xffffffffu) target_021a59d4[index]++;
    }
}
