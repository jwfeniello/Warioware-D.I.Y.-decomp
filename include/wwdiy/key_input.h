/* The button input (gKeyInput, data_020c975c, 0x7C bytes): built by
 * ConstructKeyInput (0x02004df4) and updated after every VBlank by
 * UpdateKeyInput (0x02004e3c). Plain C types, C and C++ compatible. */
#ifndef WWDIY_KEY_INPUT_H
#define WWDIY_KEY_INPUT_H

#define KEY_INPUT_BUTTONS 12
typedef struct KeyInput {
    int held;                      /* 0x00 PAD_BUTTON_* bits */
    int pressed;                   /* 0x04 went down this frame */
    int repeated;                  /* 0x08 pressed, or due again while held */
    int released;                  /* 0x0C went up this frame */
    int repeatTimers[KEY_INPUT_BUTTONS]; /* 0x10 frames to the next repeat, per button */
    int repeatCounts[KEY_INPUT_BUTTONS]; /* 0x40 repeats since the press */
    int repeatDelay;               /* 0x70 frames before the first repeat, 16 */
    int repeatInterval;            /* 0x74 frames between repeats, 1 */
    /* 0x78 readers ignore the buttons while it is 0: StartTutorialFile clears
     * it for as long as a tutorial script runs, StopTutorialScript sets it. */
    unsigned char enabled;
    unsigned char pad79[3];
} KeyInput;
typedef char KeyInputSizeCheck[sizeof(KeyInput) == 0x7C ? 1 : -1];

/* The button registers: A, B, SELECT, START, the D-pad, R and L in
 * KEYINPUT; X and Y (and bit 13) in the word the ARM7 keeps in shared
 * memory. A bit is 0 while its button is down. Bit 12 is never reported. */
#define REG_KEYINPUT (*(unsigned short *)0x04000130)
#define SHARED_KEYS (*(unsigned short *)0x027FFFA8)
#define KEY_MASK 0x2FFF

#endif
