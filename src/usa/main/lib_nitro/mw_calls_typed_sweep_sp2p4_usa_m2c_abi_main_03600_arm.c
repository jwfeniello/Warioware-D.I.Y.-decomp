/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadWaveArc main_0208e450_usa_m2c_abi_sweep_sp2p4_natural
#define NNS_SndArcGetFileAddress target_0208dacc
#define NNSi_SndArcLoadFile target_0208e26c
#define SetChannelField14 target_0208daf4
#define GetGlobal021d38f0 target_0208d774
#define WaveArcDisposeCallback target_0208e674
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;
#define NULL 0

M2C_UNK * NNS_SndArcGetFileAddress();
M2C_UNK * NNSi_SndArcLoadFile();
M2C_UNK SetChannelField14();
void * GetGlobal021d38f0();
void WaveArcDisposeCallback();

M2C_UNK * LoadWaveArc(u32 arg0, s32 arg1, s32 arg2) {
    M2C_UNK *var_r4;
    void *var_r2;

    var_r4 = NNS_SndArcGetFileAddress();
    if (var_r4 == NULL) {
        if (arg2 == 0) {
            var_r2 = NULL;
        } else {
            var_r2 = GetGlobal021d38f0();
        }
        var_r4 = NNSi_SndArcLoadFile(arg0, WaveArcDisposeCallback, var_r2, arg0, arg1);
        if ((arg2 != 0) && (var_r4 != NULL)) {
            SetChannelField14(arg0, var_r4);
        }
    }
    return var_r4;
}

