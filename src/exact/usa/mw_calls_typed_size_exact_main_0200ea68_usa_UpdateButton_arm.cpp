/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateButton main_0200ea68_usa_UpdateButton
#define GetTouchOffsetX target_0200e268
#define GetTouchOffsetY target_0200e290
/* NAMES END */
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;

struct Button;

class Listener {
public:
    virtual void Dummy();
};

typedef void (Listener::*Handler)(Button *);

struct Button {
    u8 pad00[0x10];
    s16 x10;
    s16 x12;
    u8 pad14[0x1f - 0x14];
    u8 count : 6;
    u8 : 2;
    u8 b20lo : 6;
    u8 b20_6 : 1;
    u8 : 1;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 f3 : 1;
    u8 f4 : 1;
    u8 f5 : 1;
    u8 f6 : 1;
    u8 f7 : 1;
    u8 v22 : 5;
    u8 : 3;
    u8 v23 : 5;
    u8 : 3;
    u8 pad24[0x50 - 0x24];
    s16 x50;
    s16 x52;
    s16 x54;
    s16 x56;
    Listener *owner;
    u8 pad5c[0x64 - 0x5c];
    Handler h64;
    Handler h6c;
    Handler h74;
    Handler h7c;
    Handler h84;
    Handler h8c;
    Handler h94;
    Handler h9c;
};

extern "C" {
s16 GetTouchOffsetX(Button *obj);
s16 GetTouchOffsetY(Button *obj);
}

#define CALL(h) ((o->owner->*(o->h))(o))

extern "C" int UpdateButton(Button *o, int active, u8 pressed, int held,
                                               u8 notify, u8 notifyMove, int result)
{
    o->f2 = 1;
    if (result != 0 && o->f1 == 0)
        return 1;
    o->f2 = 0;

    if (active != 0) {
        if (pressed != 0 && held == 0 && o->f4 == 0 && o->f5 && o->h84 != 0)
            CALL(h84);

        if (o->f5) {
            if (notifyMove != 0) {
                if (o->f4 != 0 || pressed != 0) {
                    if (o->h8c != 0)
                        CALL(h8c);
                } else {
                    if (o->h94 != 0)
                        CALL(h94);
                }
            }
        } else {
            o->x50 = o->x10;
            o->x52 = o->x12;
            o->x54 = GetTouchOffsetX(o);
            o->x56 = GetTouchOffsetY(o);
        }

        if (pressed != 0) {
            if (held != 0) {
                o->f6 = 1;
                if (o->h6c != 0) {
                    o->count = o->v22;
                    CALL(h6c);
                    result = (result | (o->b20_6 == 0)) != 0;
                }
            } else if (o->count != 0) {
                o->count--;
                if (o->count == 0) {
                    if (o->h9c != 0)
                        CALL(h9c);
                    o->count = o->v23;
                }
            }
        } else {
            o->count = 0;
            if (o->f4 && o->h7c != 0)
                CALL(h7c);
        }
        o->f4 = pressed;
        o->f5 = 1;
    } else {
        o->count = 0;
        if (o->f4 && o->f6 && o->h64 != 0 && notify != 0)
            CALL(h64);
        if (o->h74 != 0 && notify != 0)
            CALL(h74);
        o->f4 = 0;
        o->f6 = 0;
        o->f5 = 0;
    }
    return result;
}
