typedef unsigned char u8;

struct WindowState {
    u8 pad[0xd4];
    int left;
    int top;
    int right;
    int bottom;
    u8 pad2[0xf4 - 0xe4];
    int f4;
    u8 f8;
    u8 pad3[0x10c - 0xf9];
    int f10c;
    u8 f110;
    u8 pad4[3];
    int f114;
    int f118;
    int f11c;
    u8 pad5[0x12c - 0x120];
    int f12c;
};

extern "C" {
extern WindowState target_020c94f4;
void target_02008e20(void *, int);
void target_02038110(int *, int, int);
void target_0200910c(void *, int, int, int, int, int);
}

extern "C" int main_02037f5c_usa_SetCircleWindow(u8 *obj, int r, int cx, int cy, int w, int h, void *bg, int extra) {
    int max = w >= h ? w : h;
    if (r < 0) {
        target_02008e20(bg, 0);
        return 0;
    }
    int midX = cx + w / 2;
    int midY = cy + h / 2;
    int x = midX - r;
    int y = midY - r;
    int ww = r * 2;
    int hh = r * 2;
    target_02038110(&x, cx, midX);
    target_02038110(&y, cy, midY);
    target_02038110(&ww, 0, w);
    target_02038110(&hh, 0, h);
    if (obj[0x198]) {
        int m = -r;
        if (m < -8)
            m = -8;
        WindowState *s = &target_020c94f4;
        s->left = x * 8 + 8;
        s->top = y * 8 + 8;
        s->right = (x + ww) * 8 - 8;
        s->bottom = (y + hh) * 8 - 8;
        s->f4 = 0x1f;
        s->f8 = 0;
        s->f10c = 0x1f;
        s->f110 = 1;
        s->f114 = 7;
        s->f118 = 2;
        s->f11c = 0x3d;
        s->f12c = m;
    }
    target_02008e20(bg, 0);
    if (ww != 0 && hh != 0)
        target_0200910c(bg, x, y, ww, hh, extra);
    return r == max / 2;
}
