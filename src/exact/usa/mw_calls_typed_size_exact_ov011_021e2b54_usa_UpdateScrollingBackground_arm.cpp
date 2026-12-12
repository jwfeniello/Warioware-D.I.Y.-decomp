/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateScrollingBackground ov011_021e2b54_usa_UpdateScrollingBackground
#define LoadTileResourceAt target_02008fac
#define SetControlVisibility target_0200ea20
#define gBgLayers target_021a0ad0
#define CopyTilemapRectangle target_0200906c
#define gScreens target_020c94f4
/* NAMES END */
typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef unsigned u32;
struct Layer { u8 b[0x14]; };
struct Entry { u8 pad0[0x16]; s16 y; u8 pad18[0x170 - 0x18]; };
struct Scene {
  u8 pad0[0x24e4];
  Layer layers[3];
  Layer layers2[3];
  u8 pad255c[0x1360c - 0x255c];
  Entry entries[8];
  u8 pad[0x1494c - (0x1360c + 8 * 0x170)];
  u32 phase;
  u8 pad14950[8];
  s32 timer;
  u8 pad1495c[0x14f00 - 0x1495c];
  s32 scroll;
  u8 pad14f04[0x15088 - 0x14f04];
  s32 flip;
  u8 pad1508c[4];
  s32 cur;
  s32 next;
  s32 fade;
  s32 count;
  s32 idx;
  u8 pad150a4[4];
  s32 speed;
};
struct Win { s32 v[0x260 / 4]; };
struct Step { u8 kind; u8 pad[3]; s32 arg; };
struct Area { s32 x, y, w, h; };
struct Spr { u8 pad[4]; s16 y; u8 pad2[0x40 - 6]; };
extern "C" {
void LoadTileResourceAt(...), CopyTilemapRectangle(...), SetControlVisibility(...);
extern Win gScreens;
extern u8 gBgLayers[];
extern u8 target_021a0af8[];
extern u8 target_021a0b20[];
extern u8 target_021a0b48[];
extern Step target_021e36f8[];
extern Area target_021e38c8[];
extern Spr target_021e4120[];
}
#define W(o) (gScreens.v[(o) / 4])

extern "C" void UpdateScrollingBackground(Scene *S) {
  S->scroll += (int)(((long long)S->speed * 0x1111 + 2048) >> 12);
  if (S->scroll > 0x200000)
    S->scroll -= 0x200000;
  {
    s32 a = 0 - (S->scroll >> 12);
    W(0xb8) = a;
    s32 b = -0xc0 - (S->scroll >> 12);
    W(0x1e0) = b;
    W(0xc8) = a;
    W(0x1f0) = b;
  }
  {
    int i = 0;
    Spr *t = target_021e4120;
    do {
      int y = t[i].y;
      y += S->scroll >> 12;
      if (y > 0x100)
        y -= 0x200;
      S->entries[i].y = y;
      i++;
    } while (i < 8);
  }
  {
    int idx = S->idx;
    if (S->count > idx && target_021e36f8[idx].kind != 0) {
      int off;
      int e = target_021e36f8[idx].arg;
      s16 y0 = S->entries[e].y;
      s16 y1 = S->entries[e + 4].y;
      off = 1;
      if (y0 > -0x20 && y0 < 0xe0)
        off = 0;
      if (y1 > -0x20 && y1 < 0xe0)
        off = 0;
      if (off) {
        SetControlVisibility(&S->entries[e], 1);
        SetControlVisibility(&S->entries[e + 4], 1);
        S->idx++;
      }
    }
  }
  if (S->cur != S->next) {
    int idx = S->idx;
    if (S->count > idx && target_021e36f8[idx].kind == 0) {
      int a = target_021e36f8[idx].arg;
      s32 x = target_021e38c8[a].x;
      s32 y = target_021e38c8[a].y;
      u32 w = target_021e38c8[a].w;
      u32 h = target_021e38c8[a].h;
      int i = 0;
      do {
        CopyTilemapRectangle(&S->layers[i], x, y, w, h, &S->layers2[i], x, y);
        i++;
      } while (i < 3);
      if (S->flip == 0) {
        LoadTileResourceAt(target_021a0af8, 0, &S->layers[S->next]);
        LoadTileResourceAt(target_021a0b48, 0, &S->layers[S->next]);
      } else {
        LoadTileResourceAt(gBgLayers, 0, &S->layers[S->next]);
        LoadTileResourceAt(target_021a0b20, 0, &S->layers[S->next]);
      }
      S->idx++;
    }
    W(0x10) = 0x15;
    W(0x138) = 0x1f;
    int f = ++S->fade / 4;
    if (S->flip == 0) {
      W(0x11c) = 1;
      W(0x120) = 4;
      W(0x244) = 1;
      W(0x248) = 4;
    } else {
      W(0x11c) = 4;
      W(0x120) = 1;
      W(0x244) = 4;
      W(0x248) = 1;
    }
    int g = 0x10 - f;
    W(0x124) = g;
    W(0x128) = f;
    W(0x118) = 1;
    W(0x24c) = g;
    W(0x250) = f;
    W(0x240) = 1;
    if (f >= 0x10) {
      int n = S->next;
      S->cur = n;
      n++;
      if (n >= 3)
        n = 0;
      if (S->flip == 0) {
        S->flip = 1;
        LoadTileResourceAt(gBgLayers, 0, &S->layers[n]);
        LoadTileResourceAt(target_021a0b20, 0, &S->layers[n]);
        W(0x64) = 3;
        W(0x6c) = 2;
        W(0x18c) = 3;
        W(0x194) = 2;
        W(0x10) = 0x14;
        W(0x138) = 0x1e;
        return;
      }
      S->flip = 0;
      LoadTileResourceAt(target_021a0af8, 0, &S->layers[n]);
      LoadTileResourceAt(target_021a0b48, 0, &S->layers[n]);
      W(0x64) = 2;
      W(0x6c) = 3;
      W(0x18c) = 2;
      W(0x194) = 3;
      W(0x10) = 0x11;
      W(0x138) = 0x1b;
    }
  } else {
    u32 phase = S->phase;
    s32 t = S->timer >> 12;
    int v;
    switch (phase) {
    default:
      break;
    case 0:
      if (S->flip == 0) {
        W(0x11c) = 2;
        W(0x120) = 0x11;
        W(0x10) = 0x13;
      } else {
        W(0x11c) = 2;
        W(0x120) = 0x14;
        W(0x10) = 0x16;
      }
      if (t < 0x3c)
        v = 0;
      else if (t < 0x7c)
        v = (t - 0x3c) / 4;
      else if (t < 0x1a0)
        v = 0x10;
      else
        v = (0x1e0 - t) / 4;
      if (v > 0x10)
        v = 0x10;
      if (v < 0)
        v = 0;
      W(0x124) = v;
      W(0x128) = 0x10 - v;
      W(0x118) = 1;
      break;
    case 5:
      if (S->flip == 0) {
        W(0x11c) = 2;
        W(0x120) = 0x11;
        W(0x10) = 0x13;
      } else {
        W(0x11c) = 2;
        W(0x120) = 0x14;
        W(0x10) = 0x16;
      }
      v = t / 4;
      if (v > 0x10)
        v = 0x10;
      W(0x124) = v;
      W(0x128) = 0x10 - v;
      W(0x118) = 1;
      break;
    case 6:
      if (t < 0xb0)
        v = 0x10;
      else
        v = (0xf0 - t) / 4;
      if (v > 0x10)
        v = 0x10;
      if (v < 0)
        v = 0;
      W(0x124) = v;
      W(0x128) = 0x10 - v;
      W(0x118) = 1;
      break;
    case 7:
      v = t / 4;
      if (v > 0x10)
        v = 0x10;
      W(0x124) = v;
      W(0x128) = 0x10 - v;
      W(0x118) = 1;
      break;
    }
  }
}
