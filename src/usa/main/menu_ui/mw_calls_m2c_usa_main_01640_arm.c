/* Limits *value to minimum..maximum. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClampInt_02038110 main_02038110_usa_m2c
/* NAMES END */
void ClampInt_02038110(int *value, int minimum, int maximum) {
    if (*value < minimum) {
        *value = minimum;
    }
    if (*value > maximum) {
        *value = maximum;
    }
}
