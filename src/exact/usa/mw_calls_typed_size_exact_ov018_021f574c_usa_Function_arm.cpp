/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateScrollingScoreNotes ov018_021f574c_usa_Function
#define gMusicSong target_021a2c1c
#define _s32_div_f target_020b3f68
#define IsArrangementMode1 target_021f7940
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define UpdateTrackPlayMarker target_021f706c
/* NAMES END */
typedef unsigned char u8;
typedef short s16;
typedef int s32;

#define I32(p, o) (*(s32 *)((u8 *)(p) + (o)))

struct Big;
extern "C" {
int _s32_div_f(int, int);
int IsArrangementMode1(Big *);
void SetSpriteAnimationIndex(void *, int);
void SetControlVisibility(void *, int);
void UpdateTrackPlayMarker(Big *, int, int, int);
extern u8 *gMusicSong;
extern u8 target_020c94f4[];
extern const s16 target_021fef92[];
extern const s16 target_021fef9c[];
extern const int target_021fefdc[];
}

struct Flags { u8 lo : 3, bit3 : 1, hi : 4; };
struct Marks { s16 m[5]; };
struct Entry {
  u8 pad0[0x14];
  s16 x;
  s16 y;
  u8 pad18[0xde - 0x18];
  u8 visible;
  u8 padDf[0x170 - 0xdf];
};
struct Big {
  u8 pad0[0xda28];
  s16 scroll;
  u8 padDa2a[0x13204 - 0xda2a];
  Entry e[55];
  u8 pad18354[0x1c5cc - 0x18114];
  s32 mode;
  u8 flag;
  u8 pad1c5d1[2];
  u8 hit;
  u8 pad1c5d4[0x1c5f0 - 0x1c5d4];
  s32 cursor;
  u8 pad1c5f4[4];
  s32 length;
  u8 pad1c5fc[4];
  s32 pos;
  u8 pad1c604[0x1c620 - 0x1c604];
  u8 grid[5][0xc0];
  u8 pad1c9e0[0x20a4c - 0x1c9e0];
  s32 page;
  s32 prev;
  s32 zero;
  s32 next;
  s32 next2;
  s32 scroll2;
};

#define WRAP_NEXT(v)                                                           \
  do {                                                                         \
    if (IsArrangementMode1(S)) {                                                  \
      if (v > total && v >= gMusicSong[2])                                \
        v = 0;                                                                 \
    } else if (v >= gMusicSong[6]) {                                      \
      v = 0;                                                                   \
    }                                                                          \
  } while (0)

extern "C" void UpdateScrollingScoreNotes(Big *S) {
  int pos = S->pos;
  int page = _s32_div_f(pos, 0xf0000);
  int total = _s32_div_f(S->length, 0xf0000);
  int next = page + 1;
  WRAP_NEXT(next);
  int next2 = next + 1;
  WRAP_NEXT(next2);
  int prev = page - 1;
  if (IsArrangementMode1(S)) {
    if (prev < 0)
      prev = gMusicSong[2] - 1;
    if (prev <= 0)
      prev = 0;
  } else {
    if (prev < 0)
      prev = gMusicSong[6] - 1;
  }
  int frac = _s32_div_f((pos - page * 0xf0000) * 0xc0, 0xf0000);
  int scroll = S->scroll;
  I32(target_020c94f4, 0x1f4) = frac - scroll;
  S->page = page;
  S->prev = prev;
  S->zero = 0;
  S->next = next;
  S->next2 = next2;
  S->scroll2 = scroll - frac;
  int y = 0xf - I32(target_020c94f4, 0x1f4);
  int base;
  if (y <= 0x18) {
    base = page * 8;
  } else {
    base = prev * 8;
    y -= 0xc0;
  }
  for (;;) {
    if (y >= 0x18)
      break;
    base++;
    y += 0x18;
  }
  int idx, negi, rowY;
  Entry *w;
  Marks mk = *(const Marks *)target_021fef92;
  for (int i = 0; i < 11; i++) {
    rowY = i * 0x18 + y;
    negi = -i;
    for (int j = 0; j < 5; j++) {
      idx = j * 11 + i;
      int col = i + base;
      int limit = gMusicSong[2];
      if (IsArrangementMode1(S)) {
        if (total + 1 > limit)
          limit = total + 1;
      } else {
        limit = gMusicSong[6];
      }
      if (limit == 0)
        limit = 1;
      if (col >= (page + 1) * 8 && col >= limit * 8) {
        base = negi;
        col = i + base;
      }
      int bits = S->grid[j][col];
      int o;
      if (bits) {
        o = idx * 0x170;
        w = (Entry *)((u8 *)S->e + o);
        SetSpriteAnimationIndex((u8 *)w + 0xc8, (s16)(bits + target_021fef9c[j]));
        SetControlVisibility(w, 1);
      } else {
        o = idx * 0x170;
        w = (Entry *)((u8 *)S->e + o);
        SetControlVisibility(w, 0);
      }
      *(s16 *)((u8 *)S + o + 0x13218) = (s16)rowY;
      *(s16 *)((u8 *)S + o + 0x1321a) = j * 0x14 + 0x46;
      w->visible = 1;
      for (int b = 0; b < 4; b++) {
        if (bits & (1 << b)) {
          int c = col * 4 + b;
          if (c == S->cursor && mk.m[j] == -1)
          {
            int t = target_021fefdc[b];
            mk.m[j] = t + rowY;
          }
        } else if (S->flag) {
          int c = col * 4 + b;
          if (c == S->cursor && S->mode == 1)
            S->hit = 1;
        }
      }
    }
  }
  int any = 0;
  for (int k = 0; k < 5; k++) {
    if (((Flags *)((u8 *)S + (k + 0xb) * 0x170 + 0xceb4))->bit3)
      any = 1;
  }
  for (int k = 0; k < 5; k++)
    UpdateTrackPlayMarker(S, k, mk.m[k], any);
}
