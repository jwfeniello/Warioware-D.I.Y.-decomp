/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleRecordLayoutTouch ov007_021e10e8_usa_field_method_members_raw
#define GetTouchPosition target_020059b4
#define gTouchInput target_020c97d8
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

struct Touch { u16 x, y; };
struct Slot { s16 y; u8 pad[62]; };
struct SlotTable { u32 header; Slot slots[1]; };

extern "C" {
Touch *GetTouchPosition(u8 *tbl);
extern u8 gTouchInput[];
extern SlotTable target_021e5f00;
extern Slot target_021e5f04[];
void SetControlVisibility(void *obj, s32 on);
}

struct Layout {
    u8 pad0[0x8fe0];
    s16 cursorX;      // 0x8fe0
    s16 cursorY;      // 0x8fe2
    u8 pad8fe4[0x9150 - 0x8fe4];
    s16 shadowX;      // 0x9150
    s16 shadowY;      // 0x9152
    u8 pad9154[0x92c2 - 0x9154];
    s16 barY;         // 0x92c2
    u8 pad92c4[0x941c - 0x92c4];
    u8 marker[0x9432 - 0x941c]; // 0x941c
    s16 markerY;      // 0x9432
    u8 pad9434[0x11384 - 0x9434];
    s32 count;        // 0x11384
    u8 pad11388[0x1192c - 0x11388];
    s32 scroll;       // 0x1192c
    s32 target;       // 0x11930
    s32 from;         // 0x11934
    s32 maxScroll;    // 0x11938
    s32 frames;       // 0x1193c
    u8 pad11940[0x1195c - 0x11940];
    s32 row;          // 0x1195c
    s32 picked;       // 0x11960
    u8 pad11964[0x11f54 - 0x11964];
    s32 touchX0;      // 0x11f54
    s32 touchY0;      // 0x11f58
    u8 pad11f5c[0x11f6c - 0x11f5c];
    s32 originX;      // 0x11f6c
    s32 originY;      // 0x11f70
    u8 pad11f74[0x1903c - 0x11f74];
    s32 lastX;        // 0x1903c
    s32 lastY;        // 0x19040
    s32 lastScroll;   // 0x19044
};

extern "C" void HandleRecordLayoutTouch(Layout *o)
{
    s32 tx = GetTouchPosition(gTouchInput)->x;
    s32 ty = GetTouchPosition(gTouchInput)->y;
    s32 x = o->originX + (tx - o->touchX0);
    s32 y = o->originY + (ty - o->touchY0);
    s16 sx = x;
    s16 sy = y;
    o->cursorX = sx;
    o->cursorY = sy;
    o->shadowX = sx;
    o->shadowY = sy;
    o->barY = (o->row << 4) + 0x5a - o->scroll;
    o->picked = -1;

    s32 scroll = o->scroll;
    s32 page = scroll / 16;
    s32 rem = scroll % 16;
    for (s32 i = 0; i < 6; i++) {
        s32 idx = i + page;
        if (idx > o->count)
            break;
        s32 top = target_021e5f00.slots[i + 0x12].y - rem;
        if (y < top && y > top - 0x11) {
            o->markerY = target_021e5f04[i + 0x12].y - rem - 8;
            if (i == 5)
                o->markerY = o->markerY - 1;
            o->picked = idx;
            break;
        }
    }
    if (o->picked != -1)
        SetControlVisibility(o->marker, 1);
    else
        SetControlVisibility(o->marker, 0);

    if (o->target == o->scroll && o->count >= 6) {
        if (ty < 0x50) {
            if ((o->target -= 0x10) < 0)
                o->target = 0;
            o->frames = 8;
            o->from = o->scroll;
        }
        if (ty > 0xa0) {
            o->target += 0x10;
            if (o->target > o->maxScroll)
                o->target = o->maxScroll;
            o->frames = 8;
            o->from = o->scroll;
        }
    }
    o->lastScroll = o->scroll;
    o->lastX = x;
    o->lastY = y;
}
