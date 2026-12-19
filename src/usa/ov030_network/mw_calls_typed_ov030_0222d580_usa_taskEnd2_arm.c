/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define keyboard10_taskEnd2 ov030_0222d580_usa_taskEnd2
#define DisplaySetupRow target_0222d038
#define DWCi_TSKlChangeFunc target_02244c20
#define keyboard10_taskEnd3 target_0222d5f0
/* NAMES END */
typedef unsigned int u32;

extern void *target_022556c0;
extern void DisplaySetupRow(int, int);
extern void DWCi_TSKlChangeFunc(void *, void *);
extern void keyboard10_taskEnd3(void);

struct Oam {
    u32 attr;
};

static inline void getPos(const struct Oam *obj, u32 *x, u32 *y) {
    *x = (obj->attr & 33488896U) >> 16;
    *y = obj->attr & 255U;
}

void keyboard10_taskEnd2(void *task) {
    int x, y;
    getPos(*(struct Oam **)((char *)target_022556c0 + 40), (u32 *)&x, (u32 *)&y);
    y += 12;
    DisplaySetupRow(2, y);
    if (y >= 192)
        DWCi_TSKlChangeFunc(task, keyboard10_taskEnd3);
}
