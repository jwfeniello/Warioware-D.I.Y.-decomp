/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetOrCreateChannel_ProcessBufferRangeA main_0208e30c_usa_m2c_abi_sweep_sp2p4_natural
#define GetOrCreateChannel_ProcessBufferRangeB main_0208e378_usa_m2c_abi_sweep_sp2p4_natural
#define GetOrCreateChannel_SoundBufferCmd1F main_0208e3e4_usa_m2c_abi_sweep_sp2p4_natural
#define GetGlobal021d38f0 target_0208d774
#define SetChannelField14 target_0208daf4
#define ProcessBufferRange target_0208e61c
#define SetupSoundBufferCommand1F target_0208e644
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define NULL 0

extern s32 GetGlobal021d38f0();
extern s32 target_0208dacc();
extern s32 SetChannelField14();
extern s32 target_0208e26c();
void ProcessBufferRange();
void SetupSoundBufferCommand1F();

void * GetOrCreateChannel_ProcessBufferRangeA(u32 arg0, s32 *arg1, u8 arg2) {
    void *var_r2;
    void *var_r4;

    var_r4 = target_0208dacc();
    if (var_r4 == NULL) {
        if (arg2 == 0) {
            var_r2 = NULL;
        } else {
            var_r2 = GetGlobal021d38f0();
        }
        var_r4 = target_0208e26c(arg0, ProcessBufferRange, var_r2, arg0, arg1);
        if ((arg2 != 0) && (var_r4 != NULL)) {
            SetChannelField14(arg0, var_r4);
        }
    }
    return var_r4;
}

void * GetOrCreateChannel_ProcessBufferRangeB(u32 arg0, s32 *arg1, u8 arg2) {
    void *var_r2;
    void *var_r4;

    var_r4 = target_0208dacc();
    if (var_r4 == NULL) {
        if (arg2 == 0) {
            var_r2 = NULL;
        } else {
            var_r2 = GetGlobal021d38f0();
        }
        var_r4 = target_0208e26c(arg0, ProcessBufferRange, var_r2, arg0, arg1);
        if ((arg2 != 0) && (var_r4 != NULL)) {
            SetChannelField14(arg0, var_r4);
        }
    }
    return var_r4;
}

void * GetOrCreateChannel_SoundBufferCmd1F(u32 arg0, s32 *arg1, u8 arg2) {
    void *var_r2;
    void *var_r4;

    var_r4 = target_0208dacc();
    if (var_r4 == NULL) {
        if (arg2 == 0) {
            var_r2 = NULL;
        } else {
            var_r2 = GetGlobal021d38f0();
        }
        var_r4 = target_0208e26c(arg0, SetupSoundBufferCommand1F, var_r2, arg0, arg1);
        if ((arg2 != 0) && (var_r4 != NULL)) {
            SetChannelField14(arg0, var_r4);
        }
    }
    return var_r4;
}

