/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetLayoutScroll ov030_0223eb30_usa_SetLayoutScroll
#define SetLayoutScroll_data_0224ef80 target_0224ef80
#define DWCi_CELLlSetPosition target_02242540
#define window_dispCell target_0223ecd8
#define SetLayoutScroll_data_0224ef98 target_0224ef98
#define DWCi_GXlSetWndPosition target_02243580
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;

struct Point16 {
    u16 x;
    u16 y;
};

struct LayoutState {
    void *top;
    void *bottom;
    void *items[5];
    u8 layout;
};

struct Rect {
    int a;
    int b;
};

extern "C" {
extern LayoutState *target_022557bc;
extern Point16 SetLayoutScroll_data_0224ef80[];
extern Point16 SetLayoutScroll_data_0224ef98[];
extern u8 target_0224efe0[];
extern u8 target_0224ef36[];
extern Point16 target_0224efb0[];
void DWCi_CELLlSetPosition(void *, int, int, int);
void window_dispCell(void *, int);
void target_02243484(int, int, int, int, Rect *);
void DWCi_GXlSetWndPosition(int, int, Rect *);
}

extern "C" void SetLayoutScroll(int y) {
    DWCi_CELLlSetPosition(target_022557bc->top, -1, SetLayoutScroll_data_0224ef80[target_022557bc->layout].x, y);
    DWCi_CELLlSetPosition(target_022557bc->bottom, -1, SetLayoutScroll_data_0224ef80[target_022557bc->layout].x + 8, y + 8);
    window_dispCell(target_022557bc->top, y);
    window_dispCell(target_022557bc->bottom, y);
    for (int i = 0; i < target_0224efe0[target_022557bc->layout]; i++) {
        int layout = target_022557bc->layout;
        Point16 *pos = &target_0224efb0[layout * 2 + target_0224ef36[layout * 2 + i]];
        DWCi_CELLlSetPosition(target_022557bc->items[i], -1, pos->x, y + pos->y - SetLayoutScroll_data_0224ef80[layout].y);
        window_dispCell(target_022557bc->items[i], y);
    }
    int layout = target_022557bc->layout;
    int top = y & 0xff;
    int bottom;
    if (top >= 0xc0) {
        bottom = 0;
        top = 0;
    } else {
        bottom = top + SetLayoutScroll_data_0224ef98[layout].y;
    }
    if (bottom > 0xc0)
        bottom = 0xc0;
    Rect rect;
    target_02243484(SetLayoutScroll_data_0224ef80[layout].x, top,
                    SetLayoutScroll_data_0224ef80[layout].x + SetLayoutScroll_data_0224ef98[layout].x, bottom, &rect);
    DWCi_GXlSetWndPosition(0, 0, &rect);
}
