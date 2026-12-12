/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetCastObjectMode main_020405b0_usa_angr
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;

class CallbackOwner;
typedef void (CallbackOwner::*Callback)();

class Rtti_020c0544 {
public:
    virtual ~Rtti_020c0544();
};

class Rtti_020c0588 {
public:
    virtual ~Rtti_020c0588();
    u8 pad[0x160];
    u16 rest0 : 10;
    u16 mode : 2;
    u16 rest1 : 4;
};

extern "C" void ResetCastObjectMode(int a0, Rtti_020c0544 *a1)
{
    Rtti_020c0588 *t = dynamic_cast<Rtti_020c0588 *>(a1);
    t->mode = 0;
    *(Callback *)((u8 *)a1 + 0xb4) = 0;

}
