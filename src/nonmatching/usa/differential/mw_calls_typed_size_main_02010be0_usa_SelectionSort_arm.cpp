typedef unsigned int u32;

typedef int (*LessFunc)(u32 a, u32 b);

struct Compare {
    LessFunc less;
};

extern "C" {
void target_02010af4(u32 *a, u32 *b);
}

extern "C" void main_02010be0_usa_SelectionSort(u32 *first, u32 *last, Compare *comp)
{
    u32 *end;
    u32 *p;
    u32 *q;
    u32 *best;

    if (first == last)
        return;
    end = last - 1;
    if (first == end)
        return;
    for (p = first; p != end; p++) {
        best = p;
        if (p != last) {
            for (q = p + 1; q != last; q++) {
                if (comp->less(*q, *best))
                    best = q;
            }
        }
        if (best != p)
            target_02010af4(best, p);
    }
}
