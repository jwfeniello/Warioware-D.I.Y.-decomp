/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaySoundEffect main_02005ba4_usa_m2c
#define PlaySoundEffectAlt main_02005bb0_usa_m2c
#define ReleaseHandle_0208c230 target_0208c230
#define PlaySoundById target_0208e930
/* NAMES END */
typedef unsigned int u32;

 ReleaseHandle_0208c230();
 PlaySoundById();

void PlaySoundEffect(void) {
    PlaySoundById();
}

void PlaySoundEffectAlt(void) {
    ReleaseHandle_0208c230();
}

