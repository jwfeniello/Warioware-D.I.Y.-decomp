/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaySoundEffect main_02005ba4_usa_m2c
#define StopSoundEffect main_02005bb0_usa_m2c
#define ReleaseHandle_0208c230 target_0208c230
#define PlaySoundById target_0208e930
/* NAMES END */
typedef unsigned int u32;

 ReleaseHandle_0208c230();
 PlaySoundById();

void PlaySoundEffect(void) {
    PlaySoundById();
}

void StopSoundEffect(void) {
    ReleaseHandle_0208c230();
}

