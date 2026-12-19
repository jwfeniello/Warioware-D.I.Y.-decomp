/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SortTransferRecordsByKey ov005_021f543c_usa_SortTransferRecordsByKey
/* NAMES END */
typedef unsigned char u8;
extern "C" u8 *target_021a2b90;

extern "C" void SortTransferRecordsByKey(void *, const unsigned keys[][4]) {
    int count = *(int *)(target_021a2b90 + 0xf9c);
    int next[100], head = 0;
    next[0] = -1;
    for (int i = 1; i < count; ++i) {
        int prev = -1, j = head;
        const unsigned *current = keys[i];
        for (;;) {
            if (j < 0) {
                next[prev] = i;
                next[i] = -1;
                break;
            }
            const unsigned *other = keys[j];
            int less = 0, equal = 1;
            for (int k = 0; k < 4; ++k) {
                unsigned a = current[k], b = other[k];
                if (a != b) {
                    equal = 0;
                    if (a < b)
                        less = 1;
                    break;
                }
            }
            if (less || equal) {
                next[i] = j;
                if (prev < 0)
                    head = i;
                else
                    next[prev] = i;
                break;
            }
            prev = j;
            j = next[j];
        }
    }
    for (int i = 0; i < *(int *)(target_021a2b90 + 0xf9c); ++i) {
        target_021a2b90[i + 0xfa0] = head;
        head = next[head];
    }
}