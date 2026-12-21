/* Limits *value to minimum..maximum. */
void ClampInt_02038110(int *value, int minimum, int maximum) {
    if (*value < minimum) {
        *value = minimum;
    }
    if (*value > maximum) {
        *value = maximum;
    }
}
