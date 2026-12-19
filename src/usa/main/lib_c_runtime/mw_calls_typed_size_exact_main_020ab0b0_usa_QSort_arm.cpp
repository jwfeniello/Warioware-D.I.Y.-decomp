/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define qsort main_020ab0b0_usa_QSort
/* NAMES END */
#pragma optimize_for_size off

typedef unsigned long size_t;
typedef int (*CompareFunction)(const void *, const void *);

/* Items are numbered from 1. */
#define ITEM(number) ((char *)items + size * ((number) - 1))

/* Exchanges two items; each place in qsort has this loop for itself. */
#define EXCHANGE(first, second) \
    do { \
        char *a; \
        char *b; \
        size_t left = size; \
        char kept; \
        for (a = second, b = first, left++; --left;) { \
            kept = *b; \
            *b++ = *a; \
            *a++ = kept; \
        } \
    } while (0)

/* The C library's sort, a heapsort: first makes a heap of the items, from the
 * middle down to item 1, then moves the largest one behind the heap again and
 * again. */
extern "C" void qsort(void *items, size_t count, size_t size, CompareFunction compare) {
    size_t root;                   /* items in front of it are not in the heap yet */
    size_t last;                   /* end of the heap */
    size_t node;
    char *rootItem;
    char *lastItem;
    char *parent;
    char *child;
    char *sibling;

    if (count < 2) {
        return;
    }
    last = count;
    root = last / 2 + 1;
    rootItem = ITEM(root);
    lastItem = ITEM(last);

    for (;;) {
        if (root > 1) {
            root--;
            rootItem -= size;
        } else {
            EXCHANGE(rootItem, lastItem);
            if (--last == 1) {
                return;
            }
            lastItem -= size;
        }
        /* Let the item sink below the larger of its two children. */
        node = root;
        child = ITEM(node);
        while (node * 2 <= last) {
            node *= 2;
            parent = child;
            child = ITEM(node);
            if (node < last) {
                sibling = child + size;
                if (compare(child, sibling) < 0) {
                    node++;
                    child = sibling;
                }
            }
            if (compare(parent, child) < 0) {
                EXCHANGE(parent, child);
            } else {
                break;
            }
        }
    }
}
