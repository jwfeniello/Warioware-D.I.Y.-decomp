/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SnapSelectionRect ov017_021f6358_usa_SnapSelectionRect
#define ClampGraphicsSelectionX target_021f5d68
#define ClampGraphicsSelectionY target_021f5da8
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

struct Input {
    u32 keys;
    u8 pad[0x78 - 4];
    u8 valid;
};

struct Editor {
    u8 pad0[0x1cd94];
    u32 state;
    u8 pad1[0x1dda0 - 0x1cd98];
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
};

extern "C" {
extern Input target_020c975c;
s32 ClampGraphicsSelectionX(Editor *self, s32 x);
s32 ClampGraphicsSelectionY(Editor *self, s32 y);
}

#define SNAP(v) (((v) + 4) & ~7)

#define ORDER(a, b)                  \
    if ((a) < (b)) {                 \
        (a) = SNAP(a);               \
        (b) = SNAP(b) - 1;           \
    } else {                         \
        (a) = SNAP(a) - 1;           \
        (b) = SNAP(b);               \
    }
#define ORDER_STRICT(a, b)           \
    if ((a) < (b)) {                 \
        (a) = SNAP(a);               \
        (b) = SNAP(b) - 1;           \
    } else if ((a) > (b)) {          \
        (a) = SNAP(a) - 1;           \
        (b) = SNAP(b);               \
    }

extern "C" void SnapSelectionRect(Editor *self)
{
    u32 keys = target_020c975c.valid != 0 ? target_020c975c.keys : 0;
    if (!(keys & 0x300)) return;

    switch (self->state) {
    case 4:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        ORDER(self->x0, self->x1);
        ORDER(self->y0, self->y1);
        break;
    case 2:
    case 17:
        self->x0 = SNAP(self->x0);
        self->y0 = SNAP(self->y0);
        self->x1 = SNAP(self->x1);
        self->y1 = SNAP(self->y1);
        break;
    case 8:
    case 9:
    case 10:
        self->x0 = SNAP(self->x0);
        self->x1 = SNAP(self->x1);
        self->y0 = SNAP(self->y0);
        self->y1 = SNAP(self->y1);
        ORDER_STRICT(self->x0, self->x1);
        ORDER_STRICT(self->y0, self->y1);
        break;
    }

    if (self->state == 8 || self->state == 9 || (s32)self->state == 10) {
        self->x0 = ClampGraphicsSelectionX(self, self->x0);
        self->y0 = ClampGraphicsSelectionY(self, self->y0);
        self->x1 = ClampGraphicsSelectionX(self, self->x1);
        self->y1 = ClampGraphicsSelectionY(self, self->y1);
    }
}
