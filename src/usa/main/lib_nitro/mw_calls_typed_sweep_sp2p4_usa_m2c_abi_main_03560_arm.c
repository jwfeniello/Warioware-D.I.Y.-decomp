/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSeq main_0208e30c_usa_m2c_abi_sweep_sp2p4_natural
#define LoadSeqArc main_0208e378_usa_m2c_abi_sweep_sp2p4_natural
#define LoadBank main_0208e3e4_usa_m2c_abi_sweep_sp2p4_natural
#define GetGlobal021d38f0 target_0208d774
#define NNS_SndArcGetFileAddress target_0208dacc
#define SetChannelField14 target_0208daf4
#define NNSi_SndArcLoadFile target_0208e26c
#define SeqDisposeCallback target_0208e61c
#define BankDisposeCallback target_0208e644
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define NULL 0

extern s32 GetGlobal021d38f0();
extern s32 NNS_SndArcGetFileAddress();
extern s32 SetChannelField14();
extern s32 NNSi_SndArcLoadFile();
void SeqDisposeCallback();
void BankDisposeCallback();

void * LoadSeq(u32 arg0, s32 *arg1, u8 arg2) {
    void *var_r2;
    void *var_r4;

    var_r4 = NNS_SndArcGetFileAddress();
    if (var_r4 == NULL) {
        if (arg2 == 0) {
            var_r2 = NULL;
        } else {
            var_r2 = GetGlobal021d38f0();
        }
        var_r4 = NNSi_SndArcLoadFile(arg0, SeqDisposeCallback, var_r2, arg0, arg1);
        if ((arg2 != 0) && (var_r4 != NULL)) {
            SetChannelField14(arg0, var_r4);
        }
    }
    return var_r4;
}

void * LoadSeqArc(u32 arg0, s32 *arg1, u8 arg2) {
    void *var_r2;
    void *var_r4;

    var_r4 = NNS_SndArcGetFileAddress();
    if (var_r4 == NULL) {
        if (arg2 == 0) {
            var_r2 = NULL;
        } else {
            var_r2 = GetGlobal021d38f0();
        }
        var_r4 = NNSi_SndArcLoadFile(arg0, SeqDisposeCallback, var_r2, arg0, arg1);
        if ((arg2 != 0) && (var_r4 != NULL)) {
            SetChannelField14(arg0, var_r4);
        }
    }
    return var_r4;
}

void * LoadBank(u32 arg0, s32 *arg1, u8 arg2) {
    void *var_r2;
    void *var_r4;

    var_r4 = NNS_SndArcGetFileAddress();
    if (var_r4 == NULL) {
        if (arg2 == 0) {
            var_r2 = NULL;
        } else {
            var_r2 = GetGlobal021d38f0();
        }
        var_r4 = NNSi_SndArcLoadFile(arg0, BankDisposeCallback, var_r2, arg0, arg1);
        if ((arg2 != 0) && (var_r4 != NULL)) {
            SetChannelField14(arg0, var_r4);
        }
    }
    return var_r4;
}

