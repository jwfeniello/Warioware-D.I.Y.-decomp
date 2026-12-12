/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSoundPlayerPanFromPosition main_02033f14_usa_narrow_args
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define SndPlayerSetTrackPan target_0208c3d0_a2397056289
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

s32 NNS_SndArcPlayerStartSeqArcEx(s32, s32, s32, s32, s32, s32);

void SetSoundPlayerPanFromPosition(s32 arg0, s32 arg1, s32 arg2) {
    extern void SndPlayerSetTrackPan(void **, s32, s32);
    s32 outgoing_4;
    s32 outgoing_0;
    s32 var_r4;

    var_r4 = ((s32) (arg2 + 0x20) >> 1) - 0x40;
    if (var_r4 < -0x80) {
        var_r4 = -0x80;
    }
    outgoing_0 = 7;
    outgoing_4 = arg1;
    if (var_r4 > 0x7F) {
        var_r4 = 0x7F;
    }
    NNS_SndArcPlayerStartSeqArcEx(arg0 + 0x10C8, 7, -1, -1, outgoing_0, outgoing_4);
    SndPlayerSetTrackPan(arg0 + 0x10C8, 0xFFFF, var_r4);
}

