
/* Clamps *value to min..max. The round selectors clamp gPlayTempo with it. */
void ClampInt(int *value, int min, int max) {
    if (*value < min) {
        *value = min;
    }
    if (*value > max) {
        *value = max;
    }
}
