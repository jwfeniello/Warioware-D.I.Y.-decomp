/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NNSi_SndPlayerStartSeq main_0208c71c_usa_context
#define NNS_SndStrmStop main_0208cb70_usa_context
#define InitPlayer target_0208c834
#define stream_ForceStopStrm target_0208cbf8
#define SendSoundCommand2 target_02095ec4
#define SendSoundCommand9 target_02095fac
#define GetSoundStatusLocked target_0209681c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 InitPlayer();
 stream_ForceStopStrm();
 SendSoundCommand2();
 SendSoundCommand9();
extern s32 GetSoundStatusLocked();

void NNSi_SndPlayerStartSeq(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_r2;
    void *temp_r4;

    temp_r4 = M2C_FIELD(arg0, void **, 4);
    SendSoundCommand2((s32) M2C_FIELD(arg0, u8 *, 0x3C), arg1, arg2, arg3);
    temp_r2 = M2C_FIELD(temp_r4, s32 *, 0x1C);
    if (temp_r2 != 0) {
        SendSoundCommand9((s32) M2C_FIELD(arg0, u8 *, 0x3C), 0xFFFF, temp_r2);
    }
    InitPlayer(arg0);
    M2C_FIELD(arg0, s32 *, 0x30) = GetSoundStatusLocked();
    M2C_FIELD(arg0, s8 *, 0x2F) = 1;
    M2C_FIELD(arg0, s8 *, 0x2C) = 1;
}

void NNS_SndStrmStop(void *arg0) {
    if (((s32) (M2C_FIELD(arg0, s32 *, 0x24) << 0x1F) >> 0x1F) == 0) {
        return;
    }
    stream_ForceStopStrm((s32 **) arg0);
}

