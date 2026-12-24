extern "C" unsigned strlen(const char *);

/* Takes the character by reference to match. */
static inline bool IsDigit(const char &c) { return c >= '0' && c <= '9'; }

/* Whether a file name of the download server fits a pattern such as
 * "WH000_000_0000-00-00" or "CT000.txt": a "0" stands for any digit, a "."
 * ends the comparison, everything else has to be equal. */
extern "C" int MatchesFilePattern(const char *text, const char *pattern) {
    if (!text || !pattern)
        return 0;
    for (unsigned i = 0; i < strlen(pattern); i++) {
        if (pattern[i] == '.')
            break;
        bool fits = pattern[i] == '0' ? IsDigit(text[i]) : text[i] == pattern[i];
        if (!fits)
            return 0;
    }
    return 1;
}
