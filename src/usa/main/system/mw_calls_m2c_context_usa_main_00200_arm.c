/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSoundModeBySetting main_020060b8_usa_context
#define NNS_SndCaptureChangeOutputEffect target_0208f074
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

 NNS_SndCaptureChangeOutputEffect();

void SetSoundModeBySetting(s32 arg0, s32 arg1) {
    switch (arg1) {
    case 0:
        NNS_SndCaptureChangeOutputEffect(0U);
        return;
    case 1:
        NNS_SndCaptureChangeOutputEffect(2U);
        return;
    }
}

