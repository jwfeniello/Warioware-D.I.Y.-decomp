/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StopSoundIfActive main_0208caf4_usa_m2c
#define NNSi_SndPlayerFreeSeqPlayer main_0208c710_usa_m2c
#define SoundUpdateIfActive main_0208cd48_usa_m2c
#define ForceStopSeq main_0208c920_usa_m2c
#define player_ShutdownPlayer target_0208c9c0
#define StopSoundChannels target_0208c058
#define NNSi_SndCaptureStop target_0208d180
#define SendSoundCommand01 target_02095ea4
#define SendCommand06 target_02095f44
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 StopSoundChannels();
 player_ShutdownPlayer();
 NNSi_SndCaptureStop();
 SendSoundCommand01();
 SendCommand06();
extern M2C_UNK target_021d32f4;

void StopSoundIfActive(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x44) == 0) {
        return;
    }
    StopSoundChannels();
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
}

void NNSi_SndPlayerFreeSeqPlayer(void) {
    player_ShutdownPlayer();
}

void SoundUpdateIfActive(void) {
    if (M2C_FIELD(&target_021d32f4, s32 *, 0x48) == 0) {
        return;
    }
    if (M2C_FIELD(&target_021d32f4, s32 *, 0x4C) != 1) {
        return;
    }
    NNSi_SndCaptureStop();
}

void ForceStopSeq(M2C_UNK **arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x2C) == 2) {
        SendCommand06(M2C_FIELD(arg0, u8 *, 0x3C), 0xFFFFFD2D);
    }
    SendSoundCommand01(M2C_FIELD(arg0, u8 *, 0x3C));
    player_ShutdownPlayer(arg0);
}

