/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SettleShelfItem main_020405b0_usa_angr
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;

class CallbackOwner;
typedef void (CallbackOwner::*Callback)();

/* The control class and the sprite class (CSprite), named after their RTTI
 * addresses; the class names stay as built, since dynamic_cast refers to
 * them. */
class Rtti_020c0544 {
public:
    virtual ~Rtti_020c0544();
};

class Rtti_020c0588 {
public:
    virtual ~Rtti_020c0588();
    u8 pad[0x160];
    u16 rest0 : 10;
    u16 priority : 2;      /* 0x164 bits 10-11: MenuSprite.attributes' OAM priority */
    u16 rest1 : 4;
};

/* Done callback of a shelf item that has slid into a slot
 * (SHELF_HANDLER_SETTLE): puts it back to OAM priority 0 and clears the
 * callback (MenuSprite.done, 0xB4). */
extern "C" void SettleShelfItem(int shelf, Rtti_020c0544 *item)
{
    Rtti_020c0588 *sprite = dynamic_cast<Rtti_020c0588 *>(item);
    sprite->priority = 0;
    *(Callback *)((u8 *)item + 0xb4) = 0;
}
