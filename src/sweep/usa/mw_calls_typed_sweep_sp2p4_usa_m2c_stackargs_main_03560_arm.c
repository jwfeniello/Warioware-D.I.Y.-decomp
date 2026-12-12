/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetOrCreateChannel_ProcessBufferRangeA main_0208e30c_usa_m2c_stackargs_sweep_sp2p4_natural
#define GetOrCreateChannel_ProcessBufferRangeB main_0208e378_usa_m2c_stackargs_sweep_sp2p4_natural
#define GetOrCreateChannel_SoundBufferCmd1F main_0208e3e4_usa_m2c_stackargs_sweep_sp2p4_natural
#define GetGlobal021d38f0 target_0208d774
#define SetChannelField14 target_0208daf4
#define ProcessBufferRange target_0208e61c
#define SetupSoundBufferCommand1F target_0208e644
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define NULL 0

void * GetGlobal021d38f0(void);
void * target_0208dacc(u32);
void * target_0208e26c(u32, void *, void *, u32, s32 *);
void SetChannelField14(u32, void *);
void ProcessBufferRange(s32, s32, s32, u32);
void SetupSoundBufferCommand1F(s32, s32, s32, u32);

void * GetOrCreateChannel_ProcessBufferRangeA(u32 arg0, s32 *arg1, u8 arg2) {
    s32 *outgoing_0;
    void *var_r2;
    void *var_r4;

    var_r4 = target_0208dacc(arg0);
    if (var_r4 == NULL) {
        if (arg2 == 0) {
            var_r2 = NULL;
        } else {
            var_r2 = GetGlobal021d38f0();
        }
        outgoing_0 = arg1;
        var_r4 = target_0208e26c(arg0, ProcessBufferRange, var_r2, arg0, outgoing_0);
        if ((arg2 != 0) && (var_r4 != NULL)) {
            SetChannelField14(arg0, var_r4);
        }
    }
    return var_r4;
}

void * GetOrCreateChannel_ProcessBufferRangeB(u32 arg0, s32 *arg1, u8 arg2) {
    s32 *outgoing_0;
    void *var_r2;
    void *var_r4;

    var_r4 = target_0208dacc(arg0);
    if (var_r4 == NULL) {
        if (arg2 == 0) {
            var_r2 = NULL;
        } else {
            var_r2 = GetGlobal021d38f0();
        }
        outgoing_0 = arg1;
        var_r4 = target_0208e26c(arg0, ProcessBufferRange, var_r2, arg0, outgoing_0);
        if ((arg2 != 0) && (var_r4 != NULL)) {
            SetChannelField14(arg0, var_r4);
        }
    }
    return var_r4;
}

void * GetOrCreateChannel_SoundBufferCmd1F(u32 arg0, s32 *arg1, u8 arg2) {
    s32 *outgoing_0;
    void *var_r2;
    void *var_r4;

    var_r4 = target_0208dacc(arg0);
    if (var_r4 == NULL) {
        if (arg2 == 0) {
            var_r2 = NULL;
        } else {
            var_r2 = GetGlobal021d38f0();
        }
        outgoing_0 = arg1;
        var_r4 = target_0208e26c(arg0, SetupSoundBufferCommand1F, var_r2, arg0, outgoing_0);
        if ((arg2 != 0) && (var_r4 != NULL)) {
            SetChannelField14(arg0, var_r4);
        }
    }
    return var_r4;
}

