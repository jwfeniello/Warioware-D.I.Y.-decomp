/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClampInt ov020_021e4fac_usa_m2c
/* NAMES END */

/* Clamps *value to min..max. The round selectors clamp gPlayTempo with it. */
void ClampInt(int *value, int min, int max) {
    if (*value < min) {
        *value = min;
    }
    if (*value > max) {
        *value = max;
    }
}
