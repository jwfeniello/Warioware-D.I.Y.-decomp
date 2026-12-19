/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSeq main_0208e30c_usa_m2c_stackargs_sweep_sp2p4_natural
#define LoadSeqArc main_0208e378_usa_m2c_stackargs_sweep_sp2p4_natural
#define LoadBank main_0208e3e4_usa_m2c_stackargs_sweep_sp2p4_natural
#define NNS_SndArcGetCurrent target_0208d774
#define NNS_SndArcGetFileAddress target_0208dacc
#define NNSi_SndArcLoadFile target_0208e26c
#define NNS_SndArcSetFileAddress target_0208daf4
#define SeqDisposeCallback target_0208e61c
#define BankDisposeCallback target_0208e644
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define NULL 0

void * NNS_SndArcGetCurrent(void);
void * NNS_SndArcGetFileAddress(u32);
void * NNSi_SndArcLoadFile(u32, void *, void *, u32, s32 *);
void NNS_SndArcSetFileAddress(u32, void *);
void SeqDisposeCallback(s32, s32, s32, u32);
void BankDisposeCallback(s32, s32, s32, u32);

void * LoadSeq(u32 arg0, s32 *arg1, u8 arg2) {
    s32 *outgoing_0;
    void *var_r2;
    void *var_r4;

    var_r4 = NNS_SndArcGetFileAddress(arg0);
    if (var_r4 == NULL) {
        if (arg2 == 0) {
            var_r2 = NULL;
        } else {
            var_r2 = NNS_SndArcGetCurrent();
        }
        outgoing_0 = arg1;
        var_r4 = NNSi_SndArcLoadFile(arg0, SeqDisposeCallback, var_r2, arg0, outgoing_0);
        if ((arg2 != 0) && (var_r4 != NULL)) {
            NNS_SndArcSetFileAddress(arg0, var_r4);
        }
    }
    return var_r4;
}

void * LoadSeqArc(u32 arg0, s32 *arg1, u8 arg2) {
    s32 *outgoing_0;
    void *var_r2;
    void *var_r4;

    var_r4 = NNS_SndArcGetFileAddress(arg0);
    if (var_r4 == NULL) {
        if (arg2 == 0) {
            var_r2 = NULL;
        } else {
            var_r2 = NNS_SndArcGetCurrent();
        }
        outgoing_0 = arg1;
        var_r4 = NNSi_SndArcLoadFile(arg0, SeqDisposeCallback, var_r2, arg0, outgoing_0);
        if ((arg2 != 0) && (var_r4 != NULL)) {
            NNS_SndArcSetFileAddress(arg0, var_r4);
        }
    }
    return var_r4;
}

void * LoadBank(u32 arg0, s32 *arg1, u8 arg2) {
    s32 *outgoing_0;
    void *var_r2;
    void *var_r4;

    var_r4 = NNS_SndArcGetFileAddress(arg0);
    if (var_r4 == NULL) {
        if (arg2 == 0) {
            var_r2 = NULL;
        } else {
            var_r2 = NNS_SndArcGetCurrent();
        }
        outgoing_0 = arg1;
        var_r4 = NNSi_SndArcLoadFile(arg0, BankDisposeCallback, var_r2, arg0, outgoing_0);
        if ((arg2 != 0) && (var_r4 != NULL)) {
            NNS_SndArcSetFileAddress(arg0, var_r4);
        }
    }
    return var_r4;
}

