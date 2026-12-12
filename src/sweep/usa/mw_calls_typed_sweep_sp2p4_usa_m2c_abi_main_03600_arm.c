/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetOrCreateChannel_SoundBufferCmd20 main_0208e450_usa_m2c_abi_sweep_sp2p4_natural
#define SetChannelField14 target_0208daf4
#define GetGlobal021d38f0 target_0208d774
#define SetupSoundBufferCommand20 target_0208e674
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;
#define NULL 0

M2C_UNK * target_0208dacc();
M2C_UNK * target_0208e26c();
M2C_UNK SetChannelField14();
void * GetGlobal021d38f0();
void SetupSoundBufferCommand20();

M2C_UNK * GetOrCreateChannel_SoundBufferCmd20(u32 arg0, s32 arg1, s32 arg2) {
    M2C_UNK *var_r4;
    void *var_r2;

    var_r4 = target_0208dacc();
    if (var_r4 == NULL) {
        if (arg2 == 0) {
            var_r2 = NULL;
        } else {
            var_r2 = GetGlobal021d38f0();
        }
        var_r4 = target_0208e26c(arg0, SetupSoundBufferCommand20, var_r2, arg0, arg1);
        if ((arg2 != 0) && (var_r4 != NULL)) {
            SetChannelField14(arg0, var_r4);
        }
    }
    return var_r4;
}

