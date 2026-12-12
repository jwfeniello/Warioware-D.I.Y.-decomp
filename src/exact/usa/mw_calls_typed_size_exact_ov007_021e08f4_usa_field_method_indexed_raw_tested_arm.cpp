/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleRecordTouchInput ov007_021e08f4_usa_field_method_indexed_raw
#define GetAbsoluteX target_0200eed4
#define GetTouchPosition target_020059b4
#define PlaySoundEffect target_02005ba4
#define GetAbsoluteY target_0200eeec
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

struct Object_0200f084 {
    u8 pad0[0xde];
    u8 label;
    u8 padDF[0x170 - 0xdf];
    void method_0200f084(s32, s32, s32, s32);
    inline void setLabel(u8 l) { label = l; }
};

struct Slot {
    u8 pad0[8];
    s32 pos;
};

struct Game {
    u8 pad0[0x3fe4];
    Object_0200f084 items[12];
    u8 pad5124[0xf350 - 0x5124];
    u8 sound[0xf360 - 0xf350];
    Slot slots[10];
    s32 count;
    u8 padF3DC[0x11f54 - 0xf3dc];
    s32 originX;
    s32 originY;
    u8 pad11F5C[0x11f74 - 0x11f5c];
    s32 baseX;
    s32 baseY;
};

struct Obj {
    u8 pad0[0x14];
    s16 x;
    s16 y;
    u8 pad18[0xbc - 0x18];
    u8 slot;
};

extern "C" s16 GetAbsoluteX(Obj *);
extern "C" s16 GetAbsoluteY(Obj *);
extern "C" u16 *GetTouchPosition(void *);
extern "C" u8 target_020c97d8[];
extern "C" void PlaySoundEffect(void *, s32);
extern "C" s16 *target_021e5478[];

#pragma always_inline on
static inline void UpdateLabels(Game *g)
{
    for (int i = 0; i < 10; i++) {
        int v = g->slots[i].pos;
        if (v >= 0)
            g->items[i + 1].label = v + 1;
    }
}
#pragma always_inline off

extern "C" void HandleRecordTouchInput(Game *game, Obj *obj)
{
    int self = obj->slot - 1;
    u16 tx = *GetTouchPosition(target_020c97d8);
    u16 ty = GetTouchPosition(target_020c97d8)[1];
    int dx = tx - game->originX;
    int dy = ty - game->originY;
    if (dy < -4)
        dy = -4;
    if (dy > 4)
        dy = 4;
    int bx = game->baseX;
    int by = game->baseY;
    obj->x = bx + dx;
    obj->y = by + dy;
    game->items[11].method_0200f084(GetAbsoluteX(obj), GetAbsoluteY(obj), 0, 4);
    int limit = game->slots[self].pos;
    int j;
    int i, v;
    for (j = 0; j < limit; j++) {
        if (GetAbsoluteX(obj) < target_021e5478[game->count - 1][j]) {
            for (i = 0; i < 10; i++) {
                v = game->slots[i].pos;
                if (v != -1 && v < limit && v >= j) {
                    game->slots[i].pos = v + 1;
                    game->items[i + 1].method_0200f084(
                        target_021e5478[game->count - 1][game->slots[i].pos], 0x2c, 8, 4);
                }
            }
            game->slots[self].pos = j;
            PlaySoundEffect(game->sound, 0xef);
            break;
        }
    }
    for (j = game->count - 1; j > limit; j--) {
        if (GetAbsoluteX(obj) > target_021e5478[game->count - 1][j]) {
            for (i = 0; i < 10; i++) {
                v = game->slots[i].pos;
                if (v != -1 && v > limit && v <= j) {
                    game->slots[i].pos = v - 1;
                    game->items[i + 1].method_0200f084(
                        target_021e5478[game->count - 1][game->slots[i].pos], 0x2c, 8, 4);
                }
            }
            game->slots[self].pos = j;
            PlaySoundEffect(game->sound, 0xef);
            break;
        }
    }
    for (i = 0; i < 10; i++) {
        v = game->slots[i].pos;
        if (v >= 0) {
            j = i + 1;
            game->items[j].label = v + 1;
        }
    }
    game->items[self + 1].label = 0;
}
