/* An empty std::string: three zero words. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearThreeWords ov005_021e3bf0_usa_context
/* NAMES END */
void ClearThreeWords(int *string) {
    unsigned int i;

    i = 0;
    do {
        string[i] = 0;
        i += 1;
    } while (i < 3U);
}
