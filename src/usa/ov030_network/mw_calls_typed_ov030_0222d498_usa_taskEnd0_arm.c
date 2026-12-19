/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define keyboard10_taskEnd0 ov030_0222d498_usa_taskEnd0
#define DisplaySetupRow target_0222d038
#define DWCi_TSKlChangeFunc target_02244c20
#define keyboard10_taskEnd1 target_0222d510
#define DWCi_CELLlGetObj target_02242408
/* NAMES END */
typedef unsigned int u32;

struct Oam {
    u32 attr;
};

extern void *target_022556c0;
extern void DisplaySetupRow(int, int);
extern void DWCi_TSKlChangeFunc(void *, void *);
extern void keyboard10_taskEnd1(void);
extern struct Oam *DWCi_CELLlGetObj(void *, int);

static inline void getPos(const struct Oam *obj, u32 *x, u32 *y) {
    *x = (obj->attr & 33488896U) >> 16;
    *y = obj->attr & 255U;
}

void keyboard10_taskEnd0(void *task) {
    int x, y;
    struct Oam *obj = DWCi_CELLlGetObj(*(void **)((char *)target_022556c0 + 64), 0);
    getPos(obj, (u32 *)&x, (u32 *)&y);
    y += 12;
    DisplaySetupRow(4, y);
    if (y >= 192)
        DWCi_TSKlChangeFunc(task, keyboard10_taskEnd1);
}
