typedef unsigned int u32;
typedef int (*CompareFn)(const void *, const void *);

#define TABLE_PTR(i) (base + size * ((i) - 1))
#define SWAP_BYTES(a, b, cnt)                \
    do {                                     \
        char *sp_ = (a), *sq_ = (b);         \
        u32 sn_ = (cnt);                     \
        while (sn_ != 0) {                   \
            char st_ = *sp_;                 \
            *sp_++ = *sq_;                   \
            *sq_++ = st_;                    \
            sn_--;                           \
        }                                    \
    } while (0)

// MSL qsort (in-place heapsort).
extern "C" void main_020ab0b0_usa_QSort(void *table, u32 count, u32 size, CompareFn compare) {
    char *base = (char *)table;
    if (count < 2)
        return;
    u32 r = count;
    u32 l = (r >> 1) + 1;
    char *lp = TABLE_PTR(l);
    char *rp = TABLE_PTR(r);
    for (;;) {
        if (l > 1) {
            l--;
            lp -= size;
        } else {
            SWAP_BYTES(lp, rp, size);
            if (--r == 1)
                return;
            rp -= size;
        }
        u32 j = l;
        char *jp = TABLE_PTR(j);
        while (j * 2 <= r) {
            j *= 2;
            char *ip = jp;
            jp = TABLE_PTR(j);
            if (j < r) {
                char *kp = jp + size;
                if (compare(jp, kp) < 0) {
                    j++;
                    jp = kp;
                }
            }
            if (compare(ip, jp) < 0)
                SWAP_BYTES(ip, jp, size);
            else
                break;
        }
    }
}
