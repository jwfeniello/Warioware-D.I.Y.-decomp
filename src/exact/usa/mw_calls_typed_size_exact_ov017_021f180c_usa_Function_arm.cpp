/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClampCanvasScrollAndUpdateArrows ov017_021f180c_usa_Function
#define SetControlVisibility target_0200ea20
#define _s32_div_f target_020b3f68
#define ClampInt_021e4664 target_021e4664
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
s32 _s32_div_f(s32 num, s32 den);
void ClampInt_021e4664(s32 *p, s32 lo, s32 hi);
void SetControlVisibility(u8 *btn, int enable);
}

#define E32(off) (*(s32 *)(self + 0x1d000 + (off)))

extern "C" void ClampCanvasScrollAndUpdateArrows(u8 *self)
{
    s32 ax;
    s32 bigX;
    s32 ay;
    s32 mx;
    s32 bigY;
    s32 h;
    s32 my;
    s32 w;
    s32 wd;
    s32 z;

    bigY = E32(0xde0) < (E32(0xd60) * E32(0xd98)) / 4096;
    bigX = E32(0xddc) < (E32(0xd5c) * E32(0xd98)) / 4096;
    E32(0xd64) = E32(0xd4c);
    E32(0xd68) = E32(0xd50);
    z = E32(0xd98);
    h = E32(0xd60);
    w = E32(0xd5c);
    ax = (w * z) / 4096;
    ay = (h * z) / 4096;
    if (E32(0xddc) < ax)
        ax = E32(0xddc);
    if (ay > E32(0xde0))
        ay = E32(0xde0);
    wd = E32(0xd54);
    mx = (wd - w + _s32_div_f(ax << 12, z)) / 2;
    my = (E32(0xd58) - h + _s32_div_f(ay << 12, z)) / 2;
    ClampInt_021e4664((s32 *)(self + 0x1dd64), mx, wd - mx);
    ClampInt_021e4664((s32 *)(self + 0x1dd68), my, E32(0xd58) - my);

    if (bigY) {
        SetControlVisibility(self + 0xb768, E32(0xd68) != my);
        SetControlVisibility(self + 0xb8d8, E32(0xd68) != E32(0xd58) - my);
        if (E32(0xd68) == my || E32(0xd68) == E32(0xd58) - my)
            E32(0xd78) = 0;
    } else {
        SetControlVisibility(self + 0xb768, 0);
        SetControlVisibility(self + 0xb8d8, 0);
        E32(0xd78) = 0;
    }
    if (bigX) {
        SetControlVisibility(self + 0xbbb8, E32(0xd64) != E32(0xd54) - mx);
        SetControlVisibility(self + 0xba48, E32(0xd64) != mx);
        if (E32(0xd64) == mx || E32(0xd64) == E32(0xd54) - mx)
            E32(0xd74) = 0;
    } else {
        SetControlVisibility(self + 0xbbb8, 0);
        SetControlVisibility(self + 0xba48, 0);
        E32(0xd74) = 0;
    }
}
