/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define keyboard10_taskStart3 ov030_0222c7a4_usa_taskStart3
#define DisplaySetupRow target_0222d038
#define DWCi_TSKlChangeFunc target_02244c20
#define keyboard10_taskStart4 target_0222c828
/* NAMES END */
typedef unsigned int u32;

struct Oam {
    u32 attr;
};

extern void *target_022556c0;
extern void DisplaySetupRow(int, int);
extern void DWCi_TSKlChangeFunc(void *, void *);
extern void keyboard10_taskStart4(void);

static inline void getPos(const struct Oam *obj, u32 *x, u32 *y) {
    *x = (obj->attr & 33488896U) >> 16;
    *y = obj->attr & 255U;
}

void keyboard10_taskStart3(void *task) {
    int x, y;
    getPos(*(struct Oam **)((char *)target_022556c0 + 52), (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > 145) {
        DisplaySetupRow(3, y);
        return;
    }
    DisplaySetupRow(3, 145);
    DisplaySetupRow(4, 192);
    DWCi_TSKlChangeFunc(task, keyboard10_taskStart4);
}
