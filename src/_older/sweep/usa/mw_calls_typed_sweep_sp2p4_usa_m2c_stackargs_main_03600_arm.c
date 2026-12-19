/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadWaveArc main_0208e450_usa_m2c_stackargs_sweep_sp2p4_natural
#define NNS_SndArcGetCurrent target_0208d774
#define NNS_SndArcGetFileAddress target_0208dacc
#define NNSi_SndArcLoadFile target_0208e26c
#define NNS_SndArcSetFileAddress target_0208daf4
#define WaveArcDisposeCallback target_0208e674
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define NULL 0

void * NNS_SndArcGetCurrent(void);
void * NNS_SndArcGetFileAddress(u32);
void * NNSi_SndArcLoadFile(u32, void *, void *, u32, s32 *);
void NNS_SndArcSetFileAddress(u32, void *);
void WaveArcDisposeCallback(s32, s32, s32, u32);

s32 * LoadWaveArc(u32 arg0, u8 arg1, u8 arg2) {
    s32 *outgoing_0;
    s32 *var_r4;
    void *var_r2;

    var_r4 = NNS_SndArcGetFileAddress(arg0);
    if (var_r4 == NULL) {
        if (arg2 == 0) {
            var_r2 = NULL;
        } else {
            var_r2 = NNS_SndArcGetCurrent();
        }
        outgoing_0 = (s32) arg1;
        var_r4 = NNSi_SndArcLoadFile(arg0, WaveArcDisposeCallback, var_r2, arg0, outgoing_0);
        if ((arg2 != 0) && (var_r4 != NULL)) {
            NNS_SndArcSetFileAddress(arg0, var_r4);
        }
    }
    return var_r4;
}

