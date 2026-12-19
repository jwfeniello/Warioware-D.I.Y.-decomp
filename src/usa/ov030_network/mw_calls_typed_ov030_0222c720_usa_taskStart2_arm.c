/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define keyboard10_taskStart2 ov030_0222c720_usa_taskStart2
#define DisplaySetupRow target_0222d038
#define DWCi_TSKlChangeFunc target_02244c20
#define keyboard10_taskStart3 target_0222c7a4
/* NAMES END */
typedef unsigned int u32;

struct Oam {
    u32 attr;
};

extern void *target_022556c0;
extern void DisplaySetupRow(int, int);
extern void DWCi_TSKlChangeFunc(void *, void *);
extern void keyboard10_taskStart3(void);

static inline void getPos(const struct Oam *obj, u32 *x, u32 *y) {
    *x = (obj->attr & 33488896U) >> 16;
    *y = obj->attr & 255U;
}

void keyboard10_taskStart2(void *task) {
    int x, y;
    getPos(*(struct Oam **)((char *)target_022556c0 + 40), (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > 122) {
        DisplaySetupRow(2, y);
        return;
    }
    DisplaySetupRow(2, 122);
    DisplaySetupRow(3, 192);
    DWCi_TSKlChangeFunc(task, keyboard10_taskStart3);
}
