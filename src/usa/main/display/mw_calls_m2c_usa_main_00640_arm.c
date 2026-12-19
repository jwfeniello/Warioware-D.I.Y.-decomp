/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallResetPitchDetector main_02017b9c_usa_m2c
#define ResetPitchDetector target_02017b60
/* NAMES END */
void ResetPitchDetector();

/* Clears the results of the pitch detector, which passes through in its
 * register. */
void CallResetPitchDetector(void) {
    ResetPitchDetector();
}
