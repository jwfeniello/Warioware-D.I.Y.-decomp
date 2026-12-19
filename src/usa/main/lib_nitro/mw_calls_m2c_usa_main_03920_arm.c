/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SND_SetPlayerVolume main_02095f44_usa_m2c
#define SND_SetTrackPan main_02095f90_usa_m2c
#define MIi_CheckDma0SourceAddress main_020953b4_usa_m2c
#define SND_SetPlayerChannelPriority main_02095f5c_usa_m2c
#define SND_SetTrackPitch main_02095f74_usa_m2c
#define SND_SetPlayerTempoRatio main_02095f2c_usa_m2c
#define SND_StartPreparedSeq main_02095eec_usa_m2c
#define SND_StopSeq main_02095ea4_usa_m2c
#define SND_PrepareSeq main_02095ec4_usa_m2c
#define SND_SetTrackAllocatableChannel main_02095fac_usa_m2c
#define PushCommand_impl target_020962ac
#define SNDi_SetPlayerParam target_0209623c
#define SNDi_SetTrackParam target_02096264
#define OS_Terminate target_02094ec0
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern void OS_Terminate(void);
extern void SNDi_SetPlayerParam(int playerNo, u32 offset, int value, int size);
extern void SNDi_SetTrackParam(int playerNo, u32 trackMask, u32 offset, int value, int size);
extern void PushCommand_impl(int command, u32 value0, u32 value1, u32 value2, u32 value3);

/* Offsets in the ARM7 driver's records. */
#define PLAYER_PARAM_PRIORITY 4
#define PLAYER_PARAM_VOLUME 6
#define PLAYER_PARAM_TEMPO 0x1A
#define TRACK_PARAM_PAN 9
#define TRACK_PARAM_PITCH 0xC

/* Volume of a sequence, in 1/10 decibels. */
void SND_SetPlayerVolume(int playerNo, int volume) {
    SNDi_SetPlayerParam(playerNo, PLAYER_PARAM_VOLUME, volume, 2);
}

void SND_SetTrackPan(int playerNo, u32 trackMask, int pan) {
    SNDi_SetTrackParam(playerNo, trackMask, TRACK_PARAM_PAN, pan, 1);
}

#define REGION(address) ((address) & 0xFF000000)
#define REGION_IO 0x04000000
#define REGION_CARTRIDGE 0x08000000
#define DMA_SOURCE_INCREMENT 0
#define DMA_SOURCE_DECREMENT 0x800000

/* DMA channel 0 cannot read the registers or slot 2. Stops the program when a
 * transfer would try to. */
void MIi_CheckDma0SourceAddress(int channel, u32 source, u32 size, u32 direction) {
    u32 first;
    u32 last;

    if (channel != 0) {
        return;
    }
    first = REGION(source);
    switch (direction) {
    case DMA_SOURCE_DECREMENT:
        source -= size;
        break;
    case DMA_SOURCE_INCREMENT:
        source += size;
        break;
    }
    last = REGION(source);
    if (first != REGION_IO && first < REGION_CARTRIDGE && last != REGION_IO && last < REGION_CARTRIDGE) {
        return;
    }
    OS_Terminate();
}

/* How important the notes of a sequence are when channels run out. */
void SND_SetPlayerChannelPriority(int playerNo, int priority) {
    SNDi_SetPlayerParam(playerNo, PLAYER_PARAM_PRIORITY, priority, 1);
}

void SND_SetTrackPitch(int playerNo, u32 trackMask, int pitch) {
    SNDi_SetTrackParam(playerNo, trackMask, TRACK_PARAM_PITCH, pitch, 2);
}

/* Speed of a sequence, 256 for its own. */
void SND_SetPlayerTempoRatio(int playerNo, int ratio) {
    SNDi_SetPlayerParam(playerNo, PLAYER_PARAM_TEMPO, ratio, 2);
}

/* Starts a sequence made ready with SND_PrepareSeq. */
void SND_StartPreparedSeq(int playerNo) {
    PushCommand_impl(SND_COMMAND_START_PREPARED_SEQ, playerNo, 0, 0, 0);
}

void SND_StopSeq(int playerNo) {
    PushCommand_impl(SND_COMMAND_STOP_SEQ, playerNo, 0, 0, 0);
}

/* Loads a sequence into a player without starting it. */
void SND_PrepareSeq(int playerNo, void *sequence, u32 offset, void *bank) {
    PushCommand_impl(SND_COMMAND_PREPARE_SEQ, playerNo, (u32)sequence, offset, (u32)bank);
}

/* Limits tracks to some of the 16 hardware channels. */
void SND_SetTrackAllocatableChannel(int playerNo, u32 trackMask, u32 channels) {
    PushCommand_impl(SND_COMMAND_ALLOCATABLE_CHANNEL, playerNo, trackMask, channels, 0);
}
