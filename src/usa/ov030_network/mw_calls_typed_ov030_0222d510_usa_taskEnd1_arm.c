/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DisplaySetupRow target_0222d038
/* NAMES END */
typedef unsigned int u32;

extern void *target_022556c0;
extern void DisplaySetupRow(int, int);
extern void target_02244c20(void *, void *);
extern void target_0222d580(void);

struct Oam {
    u32 attr;
};

static inline void getPos(const struct Oam *obj, u32 *x, u32 *y) {
    *x = (obj->attr & 33488896U) >> 16;
    *y = obj->attr & 255U;
}

void ov030_0222d510_usa_taskEnd1(void *task) {
    int x, y;
    getPos(*(struct Oam **)((char *)target_022556c0 + 52), (u32 *)&x, (u32 *)&y);
    y += 12;
    DisplaySetupRow(3, y);
    if (y >= 192)
        target_02244c20(task, target_0222d580);
}
