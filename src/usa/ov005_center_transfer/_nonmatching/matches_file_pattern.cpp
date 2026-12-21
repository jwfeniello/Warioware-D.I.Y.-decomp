extern "C" unsigned strlen(const char *);

/* Whether a file name of the download server fits a pattern such as
 * "WH000_000_0000-00-00" or "CT000.txt": a "0" stands for any digit, a "."
 * ends the comparison, everything else has to be equal. */
extern "C" int MatchesFilePattern(const char *text, const char *pattern) {
    if (!text || !pattern)
        return 0;
    for (unsigned i = 0; i < strlen(pattern); i++) {
        char p = pattern[i];
        if (p == '.')
            break;
        int ok;
        if (p == '0') {
            char c = text[i];
            ok = 0;
            if (c >= '0' && c <= '9')
                ok = 1;
        } else
            ok = text[i] == p ? 1 : 0;
        if (!ok)
            return 0;
    }
    return 1;
}
