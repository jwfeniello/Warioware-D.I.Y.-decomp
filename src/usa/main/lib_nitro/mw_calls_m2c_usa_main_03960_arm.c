/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SNDi_UnlockMutex main_0209633c_usa_m2c
#define SND_Init main_020962f0_usa_m2c
#define SND_SetMasterVolume main_020961f4_usa_m2c
#define SNDi_LockMutex main_02096328_usa_m2c
#define SND_SetChannelVolume main_02096120_usa_m2c
#define SND_StartTimer main_02095fd4_usa_m2c
#define SNDi_SetSurroundDecay main_0209628c_usa_m2c
#define SNDi_SetTrackParam main_02096264_usa_m2c
#define SND_SetOutputSelector main_02096214_usa_m2c
#define SNDi_SetPlayerParam main_0209623c_usa_m2c
#define SND_SetupAlarm main_020960a0_usa_m2c
#define PushCommand_impl target_020962ac
#define gSndMutex target_021d4a04
#define gSndInitialized target_021d4a00
#define OS_InitMutex target_02093bcc
#define OS_LockMutex target_02093be4
#define OS_UnlockMutex target_02093c68
#define SND_CommandInit target_02096350
#define SND_AlarmInit target_02096a60
#define SNDi_SetAlarmHandler target_02096ab0
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern void OS_InitMutex(OSMutex *mutex);
extern void OS_LockMutex(OSMutex *mutex);
extern void OS_UnlockMutex(OSMutex *mutex);
extern void SND_CommandInit(void);
extern void SND_AlarmInit(void);
extern int SNDi_SetAlarmHandler(int alarm, void *handler, void *arg);
extern void PushCommand_impl(int command, u32 value0, u32 value1, u32 value2, u32 value3);
extern BOOL gSndInitialized;
extern OSMutex gSndMutex;          /* guards the wave and bank tables */

void SNDi_UnlockMutex(void) {
    OS_UnlockMutex(&gSndMutex);
}

/* Starts the sound driver of the SDK, once. */
void SND_Init(void) {
    if (gSndInitialized) {
        return;
    }
    gSndInitialized = TRUE;
    OS_InitMutex(&gSndMutex);
    SND_CommandInit();
    SND_AlarmInit();
}

/* The functions below put one command each into the list that
 * SND_FlushCommand sends to the ARM7. */

/* Volume of everything, 0 to 127. */
void SND_SetMasterVolume(int volume) {
    PushCommand_impl(SND_COMMAND_MASTER_VOLUME, volume, 0, 0, 0);
}

void SNDi_LockMutex(void) {
    OS_LockMutex(&gSndMutex);
}

/* Volume of single hardware channels; `shift` divides it by 1, 2, 4 or 16. */
void SND_SetChannelVolume(u32 channels, int volume, int shift) {
    PushCommand_impl(SND_COMMAND_CHANNEL_VOLUME, channels, volume, shift, 0);
}

/* Starts hardware channels, captures and alarms at the same moment. */
void SND_StartTimer(u32 channels, u32 captures, u32 alarms, u32 flags) {
    PushCommand_impl(SND_COMMAND_START_TIMER, channels, captures, alarms, flags);
}

/* Strength of the "surround" effect, 0 for none. */
void SNDi_SetSurroundDecay(int decay) {
    PushCommand_impl(SND_COMMAND_SURROUND_DECAY, decay, 0, 0, 0);
}

/* Writes one field of 1, 2 or 4 bytes of the tracks in `trackMask`. */
void SNDi_SetTrackParam(int playerNo, u32 trackMask, u32 offset, int value, int size) {
    PushCommand_impl(SND_COMMAND_TRACK_PARAM, playerNo | (size << 24), trackMask, offset, value);
}

/* Where the left and right output come from, and whether channels 1 and 3
 * (the captures' own) are heard directly. */
void SND_SetOutputSelector(int left, int right, int channel1, int channel3) {
    PushCommand_impl(SND_COMMAND_OUTPUT_SELECTOR, left, right, channel1, channel3);
}

/* Writes one field of a sequence player. */
void SNDi_SetPlayerParam(int playerNo, u32 offset, int value, int size) {
    PushCommand_impl(SND_COMMAND_PLAYER_PARAM, playerNo, offset, value, size);
}

/* Sets a sound alarm: `handler` runs after `delay`, then every `period`. */
void SND_SetupAlarm(int alarm, u32 delay, u32 period, void *handler, void *arg) {
    PushCommand_impl(SND_COMMAND_SETUP_ALARM, alarm, delay, period, SNDi_SetAlarmHandler(alarm, handler, arg));
}
