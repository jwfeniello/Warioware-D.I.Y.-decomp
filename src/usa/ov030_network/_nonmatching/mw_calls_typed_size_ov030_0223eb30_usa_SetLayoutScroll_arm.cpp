/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetLayoutScroll ov030_0223eb30_usa_SetLayoutScroll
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
extern Point16 target_0224ef80[];
extern Point16 target_0224ef98[];
extern u8 target_0224efe0[];
extern u8 target_0224ef36[];
extern Point16 target_0224efb0[];
void target_02242540(void *, int, int, int);
void target_0223ecd8(void *, int);
void target_02243484(int, int, int, int, Rect *);
void target_02243580(int, int, Rect *);
}

extern "C" void SetLayoutScroll(int y) {
    target_02242540(target_022557bc->top, -1, target_0224ef80[target_022557bc->layout].x, y);
    target_02242540(target_022557bc->bottom, -1, target_0224ef80[target_022557bc->layout].x + 8, y + 8);
    target_0223ecd8(target_022557bc->top, y);
    target_0223ecd8(target_022557bc->bottom, y);
    for (int i = 0; i < target_0224efe0[target_022557bc->layout]; i++) {
        int layout = target_022557bc->layout;
        Point16 *pos = &target_0224efb0[layout * 2 + target_0224ef36[layout * 2 + i]];
        target_02242540(target_022557bc->items[i], -1, pos->x, y + pos->y - target_0224ef80[layout].y);
        target_0223ecd8(target_022557bc->items[i], y);
    }
    int layout = target_022557bc->layout;
    int top = y & 0xff;
    int bottom;
    if (top >= 0xc0) {
        bottom = 0;
        top = 0;
    } else {
        bottom = top + target_0224ef98[layout].y;
    }
    if (bottom > 0xc0)
        bottom = 0xc0;
    Rect rect;
    target_02243484(target_0224ef80[layout].x, top,
                    target_0224ef80[layout].x + target_0224ef98[layout].x, bottom, &rect);
    target_02243580(0, 0, &rect);
}
