// The DS 2D graphics engines (A and B), drawn once per frame from the real
// VRAM, palette, OAM and registers the game wrote. Written from GBATEK.
#include <stdlib.h>
#include <string.h>
#include "ds.h"
extern u8 io_shadow[];

// ---- VRAM banks ----
// Bank contents live at whatever CPU address the bank is mapped to (so the
// game's pointers work); when a bank moves, its bytes move with it. Banks
// mapped as extended palettes or textures keep their bytes in `store`.
static const u32 bank_size[9] = {0x20000, 0x20000, 0x20000, 0x20000, 0x10000, 0x4000, 0x4000, 0x8000, 0x4000};
static u8 store[9][0x20000];
static u8 bank_cnt[9];
static u32 bank_addr[9];  // CPU address while CPU-mapped, else 0

static u32 bank_location(int b, u8 cnt) {
    if (!(cnt & 0x80)) return 0;
    u32 mst = cnt & 7, ofs = cnt >> 3 & 3;
    static const u32 lcdc[9] = {0x6800000, 0x6820000, 0x6840000, 0x6860000, 0x6880000, 0x6890000, 0x6894000, 0x6898000, 0x68a0000};
    if (mst == 0) return lcdc[b];
    switch (b) {
    case 0: case 1:
        if (mst == 1) return 0x6000000 + 0x20000 * ofs;
        if (mst == 2) return 0x6400000 + 0x20000 * (ofs & 1);
        return 0;
    case 2: case 3:
        if (mst == 1) return 0x6000000 + 0x20000 * ofs;
        if (mst == 4) return b == 2 ? 0x6200000 : 0x6600000;
        return 0;
    case 4:
        if (mst == 1) return 0x6000000;
        if (mst == 2) return 0x6400000;
        return 0;
    case 5: case 6:
        if (mst == 1) return 0x6000000 + 0x4000 * (ofs & 1) + 0x10000 * (ofs >> 1);
        if (mst == 2) return 0x6400000 + 0x4000 * (ofs & 1) + 0x10000 * (ofs >> 1);
        return 0;
    case 7:
        return mst == 1 ? 0x6200000 : 0;
    case 8:
        if (mst == 1) return 0x6208000;
        if (mst == 2) return 0x6600000;
        return 0;
    }
    return 0;
}

void vram_cnt_write(int b, u8 cnt) {
    if (bank_cnt[b] == cnt) return;
    u32 size = bank_size[b];
    if (bank_addr[b]) {
        memcpy(store[b], DSPTR(bank_addr[b]), size);
        if (getenv("WWDIY_VRAMZERO")) memset(DSPTR(bank_addr[b]), 0, size);
    }
    bank_cnt[b] = cnt;
    bank_addr[b] = bank_location(b, cnt);
    if (bank_addr[b]) memcpy(DSPTR(bank_addr[b]), store[b], size);
}

// Extended palette slots (8 KB each, 256 x 16 palettes of 256 colours).
static const u16 *bg_ext[2][4];
static const u16 *obj_ext[2];

static void find_ext_palettes(void) {
    memset(bg_ext, 0, sizeof bg_ext);
    memset(obj_ext, 0, sizeof obj_ext);
    for (int b = 0; b < 9; ++b) {
        u8 cnt = bank_cnt[b];
        if (!(cnt & 0x80)) continue;
        u32 mst = cnt & 7, ofs = cnt >> 3 & 3;
        const u16 *p = (const u16 *)store[b];
        if (b == 4 && mst == 4) for (int s = 0; s < 4; ++s) bg_ext[0][s] = p + s * 0x1000;
        if ((b == 5 || b == 6) && mst == 4) { bg_ext[0][(ofs & 1) * 2] = p; bg_ext[0][(ofs & 1) * 2 + 1] = p + 0x1000; }
        if ((b == 5 || b == 6) && mst == 5) obj_ext[0] = p;
        if (b == 7 && mst == 2) for (int s = 0; s < 4; ++s) bg_ext[1][s] = p + s * 0x1000;
        if (b == 8 && mst == 3) obj_ext[1] = p;
    }
}

// ---- one engine ----
typedef struct {
    int e;  // 0 = A, 1 = B
    u32 reg, pal, oam, bgvram, objvram;
    u32 dispcnt;
} Engine;

static u16 R16(const Engine *g, u32 off) { return DS16(g->reg + off); }
static u32 R32(const Engine *g, u32 off) { return DS32(g->reg + off); }

enum { L_BG0, L_BG1, L_BG2, L_BG3, L_OBJ, L_BD };

typedef struct {
    u16 color[256];
    u8 prio[256];   // 4 = transparent
    u8 flags[256];  // obj: bit0 semi-transparent
} LayerLine;

static u16 bg_pal(const Engine *g, int i) { return DS16(g->pal + 2 * i); }

static void tile_px(const Engine *g, LayerLine *L, int x, int prio, u32 charbase, u16 entry, int px, int py,
                    int bpp8, int bg, int ext) {
    int tile = entry & 0x3ff;
    if (entry & 0x400) px = 7 - px;
    if (entry & 0x800) py = 7 - py;
    u16 c;
    if (bpp8) {
        u8 v = DS8(charbase + tile * 64 + py * 8 + px);
        if (!v) return;
        if (ext) {
            const u16 *slot = bg_ext[g->e][bg];
            if (!slot) return;
            c = slot[(entry >> 12) * 256 + v];
        } else c = bg_pal(g, v);
    } else {
        u8 b = DS8(charbase + tile * 32 + py * 4 + px / 2);
        u8 v = (px & 1) ? b >> 4 : b & 15;
        if (!v) return;
        c = bg_pal(g, (entry >> 12) * 16 + v);
    }
    L->color[x] = c;
    L->prio[x] = (u8)prio;
}

static void draw_text_bg(const Engine *g, int bg, int y, LayerLine *L) {
    u16 cnt = R16(g, 8 + 2 * bg);
    int prio = cnt & 3;
    u32 charbase = g->bgvram + ((cnt >> 2) & 15) * 0x4000 + (g->e ? 0 : ((g->dispcnt >> 24) & 7) * 0x10000);
    u32 scrbase = g->bgvram + ((cnt >> 8) & 31) * 0x800 + (g->e ? 0 : ((g->dispcnt >> 27) & 7) * 0x10000);
    int size = cnt >> 14;
    int w = (size & 1) ? 512 : 256, h = (size & 2) ? 512 : 256;
    int hofs = R16(g, 0x10 + 4 * bg) & 0x1ff, vofs = R16(g, 0x12 + 4 * bg) & 0x1ff;
    int bpp8 = cnt >> 7 & 1;
    int ext = bpp8 && (g->dispcnt >> 30 & 1);
    int slot = bg;
    if (bg < 2 && (cnt & 0x2000)) slot = bg + 2;
    int sy = (y + vofs) & (h - 1);
    for (int x = 0; x < 256; ++x) {
        int sx = (x + hofs) & (w - 1);
        int block = (sx >> 8) + ((sy >> 8) * (w >> 8));
        u32 addr = scrbase + block * 0x800 + ((sy & 255) >> 3) * 64 + ((sx & 255) >> 3) * 2;
        u16 entry = DS16(addr);
        tile_px(g, L, x, prio, charbase, entry, sx & 7, sy & 7, bpp8, slot, ext);
    }
}

static void draw_affine_bg(const Engine *g, int bg, int y, LayerLine *L, int extended) {
    u16 cnt = R16(g, 8 + 2 * bg);
    int prio = cnt & 3;
    u32 o = bg == 2 ? 0x20 : 0x30;
    s32 pa = (s16)R16(g, o), pb = (s16)R16(g, o + 2), pc = (s16)R16(g, o + 4), pd = (s16)R16(g, o + 6);
    s32 rx = (s32)(R32(g, o + 8) << 4) >> 4, ry = (s32)(R32(g, o + 12) << 4) >> 4;
    s32 fx = rx + pb * y, fy = ry + pd * y;
    int wrap = cnt >> 13 & 1;
    u32 charbase = g->bgvram + ((cnt >> 2) & 15) * 0x4000 + (g->e ? 0 : ((g->dispcnt >> 24) & 7) * 0x10000);
    u32 scrbase = g->bgvram + ((cnt >> 8) & 31) * 0x800 + (g->e ? 0 : ((g->dispcnt >> 27) & 7) * 0x10000);
    int size = cnt >> 14;
    int bitmap = extended && (cnt & 0x80);
    int direct = bitmap && (cnt & 4);
    int w, h;
    if (bitmap) {
        static const int bw[4] = {128, 256, 512, 512}, bh[4] = {128, 256, 256, 512};
        w = bw[size]; h = bh[size];
        scrbase = g->bgvram + ((cnt >> 8) & 31) * 0x4000;
    } else {
        w = h = 128 << size;
    }
    int ext = extended && !bitmap && (g->dispcnt >> 30 & 1);
    for (int x = 0; x < 256; ++x, fx += pa, fy += pc) {
        int sx = fx >> 8, sy = fy >> 8;
        if (wrap) { sx &= w - 1; sy &= h - 1; }
        else if (sx < 0 || sy < 0 || sx >= w || sy >= h) continue;
        if (direct) {
            u16 c = DS16(scrbase + (sy * w + sx) * 2);
            if (!(c & 0x8000)) continue;
            L->color[x] = c & 0x7fff; L->prio[x] = (u8)prio;
        } else if (bitmap) {
            u8 v = DS8(scrbase + sy * w + sx);
            if (!v) continue;
            L->color[x] = bg_pal(g, v); L->prio[x] = (u8)prio;
        } else if (extended) {
            u16 entry = DS16(scrbase + ((sy >> 3) * (w >> 3) + (sx >> 3)) * 2);
            tile_px(g, L, x, prio, charbase, entry, sx & 7, sy & 7, 1, bg, ext);
        } else {
            u8 tile = DS8(scrbase + (sy >> 3) * (w >> 3) + (sx >> 3));
            u8 v = DS8(charbase + tile * 64 + (sy & 7) * 8 + (sx & 7));
            if (!v) continue;
            L->color[x] = bg_pal(g, v); L->prio[x] = (u8)prio;
        }
    }
}

static const u8 obj_w[3][4] = {{8, 16, 32, 64}, {16, 32, 32, 64}, {8, 8, 16, 32}};
static const u8 obj_h[3][4] = {{8, 16, 32, 64}, {8, 8, 16, 32}, {16, 32, 32, 64}};

static void draw_objs(const Engine *g, int y, LayerLine *L, u8 *objwin) {
    for (int i = 0; i < 128; ++i) {
        u32 a = g->oam + i * 8;
        u16 a0 = DS16(a), a1 = DS16(a + 2), a2 = DS16(a + 4);
        int affine = a0 >> 8 & 1;
        if (!affine && (a0 & 0x200)) continue;
        int shape = a0 >> 14, size = a1 >> 14;
        if (shape == 3) continue;
        int w = obj_w[shape][size], h = obj_h[shape][size];
        int bw = w, bh = h;
        if (affine && (a0 & 0x200)) { bw *= 2; bh *= 2; }
        int oy = a0 & 255, ox = a1 & 511;
        if (ox >= 256) ox -= 512;
        int ly = (y - oy) & 255;
        if (ly >= bh) continue;
        int mode = a0 >> 10 & 3, bpp8 = a0 >> 13 & 1, prio = a2 >> 10 & 3;
        s32 pa = 256, pb = 0, pc = 0, pd = 256;
        if (affine) {
            u32 p = g->oam + ((a1 >> 9) & 31) * 32;
            pa = (s16)DS16(p + 6); pb = (s16)DS16(p + 14); pc = (s16)DS16(p + 22); pd = (s16)DS16(p + 30);
        }
        u32 tile = a2 & 0x3ff;
        int one_d = g->dispcnt >> 4 & 1;
        u32 boundary = 32u << ((g->dispcnt >> 20) & 3);
        for (int bx = 0; bx < bw; ++bx) {
            int x = ox + bx;
            if (x < 0 || x >= 256) continue;
            int tx, ty;
            if (affine) {
                int cx = bx - bw / 2, cy = ly - bh / 2;
                tx = ((pa * cx + pb * cy) >> 8) + w / 2;
                ty = ((pc * cx + pd * cy) >> 8) + h / 2;
                if (tx < 0 || ty < 0 || tx >= w || ty >= h) continue;
            } else {
                tx = (a1 & 0x1000) ? w - 1 - bx : bx;
                ty = (a1 & 0x2000) ? h - 1 - ly : ly;
            }
            u16 c;
            int opaque;
            if (mode == 3) {  // bitmap OBJ
                u32 base;
                if (g->dispcnt & 0x40) base = tile * (128u << ((g->dispcnt >> 22) & 1));
                else {
                    int wide = g->dispcnt >> 5 & 1;
                    base = wide ? (tile & 0x1f) * 0x10 + (tile & ~0x1fu) * 0x80 : (tile & 0xf) * 0x10 + (tile & ~0xfu) * 0x80;
                    base += (u32)ty * (wide ? 512 : 256) - (u32)ty * (u32)w * 2;
                }
                c = DS16(g->objvram + base + (ty * w + tx) * 2);
                opaque = c >> 15;
                c &= 0x7fff;
            } else {
                u32 off;
                int tbytes = bpp8 ? 64 : 32;
                if (one_d) off = tile * boundary + ((ty >> 3) * (w >> 3) + (tx >> 3)) * tbytes;
                else off = tile * 32 + (ty >> 3) * 1024 + (tx >> 3) * tbytes;
                off += (ty & 7) * (bpp8 ? 8 : 4) + (bpp8 ? (tx & 7) : (tx & 7) / 2);
                u8 v = DS8(g->objvram + (off & (g->e ? 0x1ffff : 0x3ffff)));
                if (!bpp8) v = (tx & 1) ? v >> 4 : v & 15;
                opaque = v != 0;
                if (!opaque) continue;
                if (bpp8 && (g->dispcnt >> 31) && obj_ext[g->e]) c = obj_ext[g->e][(a2 >> 12) * 256 + v];
                else c = DS16(g->pal + 0x200 + 2 * (bpp8 ? v : (a2 >> 12) * 16 + v));
            }
            if (!opaque) continue;
            if (mode == 2) { objwin[x] = 1; continue; }
            if (L->prio[x] <= prio && L->prio[x] != 4) continue;  // an earlier OBJ wins ties
            L->color[x] = c;
            L->prio[x] = (u8)prio;
            L->flags[x] = mode == 1;
        }
    }
}

static u32 rgb(u16 c) {
    u32 r = c & 31, g = c >> 5 & 31, b = c >> 10 & 31;
    return (r << 3 | r >> 2) << 16 | (g << 3 | g >> 2) << 8 | (b << 3 | b >> 2);
}

static u16 blend(u16 a, u16 b, int eva, int evb) {
    int r = ((a & 31) * eva + (b & 31) * evb) >> 4;
    int g = ((a >> 5 & 31) * eva + (b >> 5 & 31) * evb) >> 4;
    int bl = ((a >> 10 & 31) * eva + (b >> 10 & 31) * evb) >> 4;
    if (r > 31) r = 31; if (g > 31) g = 31; if (bl > 31) bl = 31;
    return (u16)(r | g << 5 | bl << 10);
}

static u16 brighten(u16 c, int evy, int up) {
    int ch[3] = {c & 31, c >> 5 & 31, c >> 10 & 31};
    for (int i = 0; i < 3; ++i) ch[i] = up ? ch[i] + ((31 - ch[i]) * evy >> 4) : ch[i] - (ch[i] * evy >> 4);
    return (u16)(ch[0] | ch[1] << 5 | ch[2] << 10);
}

int ppu_debug;
int ppu_opaque[2][5];

static void render_engine(Engine *g, u32 *out) {
    g->dispcnt = R32(g, 0);
    u32 mode = g->dispcnt >> 16 & 3;
    if (mode == 0 || (g->dispcnt & 0x80)) {
        for (int i = 0; i < 256 * 192; ++i) out[i] = 0xffffff;
        return;
    }
    if (mode == 2 && g->e == 0) {
        u32 base = 0x6800000 + ((g->dispcnt >> 18) & 3) * 0x20000;
        for (int i = 0; i < 256 * 192; ++i) out[i] = rgb(DS16(base + 2 * i));
        return;
    }
    int bgmode = g->dispcnt & 7;
    u16 bldcnt = R16(g, 0x50), bldalpha = R16(g, 0x52);
    int eva = bldalpha & 31, evb = bldalpha >> 8 & 31, evy = R16(g, 0x54) & 31;
    if (eva > 16) eva = 16; if (evb > 16) evb = 16; if (evy > 16) evy = 16;
    int effect = bldcnt >> 6 & 3;
    u16 win0h = R16(g, 0x40), win1h = R16(g, 0x42), win0v = R16(g, 0x44), win1v = R16(g, 0x46);
    u16 winin = R16(g, 0x48), winout = R16(g, 0x4a);
    int windows = g->dispcnt >> 13 & 7;
    for (int y = 0; y < 192; ++y) {
        LayerLine bgl[4], objl;
        u8 objwin[256];
        memset(objwin, 0, sizeof objwin);
        for (int b = 0; b < 4; ++b) memset(bgl[b].prio, 4, 256);
        memset(objl.prio, 4, 256);
        memset(objl.flags, 0, 256);
        for (int b = 0; b < 4; ++b) {
            if (!(g->dispcnt & (0x100u << b))) continue;
            if (b == 0 && g->e == 0 && (g->dispcnt & 8)) continue;  // 3D: not drawn
            int kind = 0;  // 0 text, 1 affine, 2 extended
            if (b == 2) kind = (bgmode == 2 || bgmode == 4) ? 1 : bgmode == 5 ? 2 : bgmode == 6 ? 2 : 0;
            if (b == 3) kind = (bgmode == 1 || bgmode == 2) ? 1 : (bgmode >= 3 && bgmode <= 5) ? 2 : 0;
            if (bgmode == 6 && b != 2) continue;
            if (kind == 0) draw_text_bg(g, b, y, &bgl[b]);
            else draw_affine_bg(g, b, y, &bgl[b], kind == 2);
        }
        if (g->dispcnt & 0x1000) draw_objs(g, y, &objl, objwin);
        if (ppu_debug) {
            for (int x = 0; x < 256; ++x) {
                for (int b = 0; b < 4; ++b) ppu_opaque[g->e][b] += bgl[b].prio[x] != 4;
                ppu_opaque[g->e][4] += objl.prio[x] != 4;
            }
        }
        u16 backdrop = bg_pal(g, 0);
        for (int x = 0; x < 256; ++x) {
            int enable = 0x3f;
            if (windows) {
                enable = winout & 0x3f;
                if ((windows & 4) && objwin[x]) enable = winout >> 8 & 0x3f;
                if (windows & 2) {
                    int x1 = win1h >> 8, x2 = win1h & 255, y1 = win1v >> 8, y2 = win1v & 255;
                    int inx = x1 <= x2 ? (x >= x1 && x < x2) : (x >= x1 || x < x2);
                    int iny = y1 <= y2 ? (y >= y1 && y < y2) : (y >= y1 || y < y2);
                    if (inx && iny) enable = winin >> 8 & 0x3f;
                }
                if (windows & 1) {
                    int x1 = win0h >> 8, x2 = win0h & 255, y1 = win0v >> 8, y2 = win0v & 255;
                    int inx = x1 <= x2 ? (x >= x1 && x < x2) : (x >= x1 || x < x2);
                    int iny = y1 <= y2 ? (y >= y1 && y < y2) : (y >= y1 || y < y2);
                    if (inx && iny) enable = winin & 0x3f;
                }
            }
            // The two front-most layers at this pixel.
            int top = L_BD, second = L_BD, tp = 5, sp = 5;
            u16 tc = backdrop, sc = backdrop;
            for (int l = 0; l < 5; ++l) {
                if (!(enable & (1 << l))) continue;
                int p = l == 4 ? objl.prio[x] : bgl[l].prio[x];
                if (p == 4) continue;
                // OBJ beats BGs of the same priority; lower BG numbers beat higher.
                int key = p * 2 + (l == 4 ? 0 : 1), k = 0;
                u16 c = l == 4 ? objl.color[x] : bgl[l].color[x];
                int tkey = top == L_BD ? 99 : tp * 2 + (top == L_OBJ ? 0 : 1);
                int skey = second == L_BD ? 99 : sp * 2 + (second == L_OBJ ? 0 : 1);
                (void)k;
                if (key < tkey || (key == tkey && l < top)) {
                    second = top; sp = tp; sc = tc;
                    top = l; tp = p; tc = c;
                } else if (key < skey || (key == skey && l < second)) {
                    second = l; sp = p; sc = c;
                }
            }
            u16 c = tc;
            int semi = top == L_OBJ && objl.flags[x];
            int fx_on = enable & 0x20;
            if (semi && (bldcnt & (0x100 << second))) c = blend(tc, sc, eva, evb);
            else if (fx_on && (bldcnt & (1 << top))) {
                if (effect == 1 && (bldcnt & (0x100 << second))) c = blend(tc, sc, eva, evb);
                else if (effect == 2) c = brighten(tc, evy, 1);
                else if (effect == 3) c = brighten(tc, evy, 0);
            }
            out[y * 256 + x] = c;
        }
    }
    // Master brightness, then to RGB.
    u16 mb = DS16(g->reg + 0x6c);
    int factor = mb & 31, mbmode = mb >> 14;
    if (factor > 16) factor = 16;
    for (int i = 0; i < 256 * 192; ++i) {
        u16 c = (u16)out[i];
        if (mbmode == 1 && factor) c = brighten(c, factor, 1);
        else if (mbmode == 2 && factor) c = brighten(c, factor, 0);
        out[i] = rgb(c);
    }
}

void ppu_render(u32 *top, u32 *bottom) {
    find_ext_palettes();
    u32 regs = (u32)(uintptr_t)io_shadow;
    Engine a = {0, regs, 0x05000000, 0x07000000, 0x06000000, 0x06400000, 0};
    Engine b = {1, regs + 0x1000, 0x05000400, 0x07000400, 0x06200000, 0x06600000, 0};
    u16 pow = DS16(regs + 0x304);
    int a_on_top = pow >> 15 & 1;
    render_engine(&a, a_on_top ? top : bottom);
    render_engine(&b, a_on_top ? bottom : top);
}
