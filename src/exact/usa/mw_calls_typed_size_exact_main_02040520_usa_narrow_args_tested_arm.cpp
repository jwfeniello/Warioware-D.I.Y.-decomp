/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleTouchDragCallback main_02040520_usa_narrow_args
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
/* NAMES END */
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

struct Pos { u8 padding_0[2068]; unsigned field_814; };
extern "C" Pos gTouchInput;
extern "C" u16 *GetTouchPosition(Pos *);

class VObj {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9();
    virtual void Fn(s16, s16);
};

struct Arg {
    u8 padding_0[0x9534];
    VObj obj;
    u8 pad2[0x9544 - 0x9538];
    s16 x;
    s16 y;
    u8 pad3[0x999e - 0x9548];
    u8 field_999e;
};

extern "C" void HandleTouchDragCallback(Arg *arg0) {
    s16 x;
    s16 base_y;

    if (arg0->field_999e == 0) {
        return;
    }
    x = arg0->x;
    x = *GetTouchPosition(&gTouchInput) - x;
    base_y = arg0->y;
    u16 *pos = GetTouchPosition(&gTouchInput);
    int y = pos[1]; y -= base_y; arg0->obj.Fn(x, (s16)y);
}
