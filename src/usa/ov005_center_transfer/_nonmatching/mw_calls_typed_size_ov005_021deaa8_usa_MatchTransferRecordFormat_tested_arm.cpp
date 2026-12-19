/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MatchesFilePattern ov005_021deaa8_usa_MatchTransferRecordFormat
#define Strlen_020ab40c target_020ab40c
/* NAMES END */
extern "C" unsigned Strlen_020ab40c(const char *);

/* Whether a file name of the download server fits a pattern such as
 * "WH000_000_0000-00-00" or "CT000.txt": a "0" stands for any digit, a "."
 * ends the comparison, everything else has to be equal. */
extern "C" int MatchesFilePattern(const char *text, const char *pattern) {
    if (!text || !pattern)
        return 0;
    for (unsigned i = 0; i < Strlen_020ab40c(pattern); i++) {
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
