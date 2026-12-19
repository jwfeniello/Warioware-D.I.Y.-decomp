/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdEnterName main_0204bf48_usa_m2c_abi_sweep_sp2p4_natural_s
#define __dynamic_cast target_020b6384
#define StartNameKeyboard target_021ed10c
/* NAMES END */
#include "wwdiy/event_script.h"

int StartNameKeyboard();
extern int gTypeInfoCDisplayObject;
extern int gTypeInfoCShop;
void **__dynamic_cast();

/* ShopScene.flags2 (wwdiy/shop.h), bit 2: the name keyboard is open. */
typedef struct ShopFlagBits {
    unsigned char bits0 : 2;
    unsigned char nameKeyboardOpen : 1;
    unsigned char bits3 : 5;
} ShopFlagBits;
#define SHOP_FLAGS(shop) ((ShopFlagBits *)((unsigned char *)(shop) + 0x2DC53))

/* Script command 0x48 (SCRIPT_OP_ENTER_NAME): opens the shop's keyboard
 * for the player's name (the first demo, TutSDemoCName) and waits until it
 * is closed, letting touches through. Returns 0. */
int ScriptCmdEnterName(EventProc *proc) {
    void **shop;
    void **openShop;

    if (proc->waiting == 0) {
        proc->waiting = 1;
        shop = proc->list.parent;
        if (shop != 0) {
            shop = __dynamic_cast(shop, &gTypeInfoCDisplayObject, &gTypeInfoCShop, DYNAMIC_CAST_NO_HINT);
        }
        if (shop != 0) {
            StartNameKeyboard();
            return 0;
        }
    }
    openShop = proc->list.parent;
    if (openShop != 0) {
        openShop = __dynamic_cast(openShop, &gTypeInfoCDisplayObject, &gTypeInfoCShop, DYNAMIC_CAST_NO_HINT);
    }
    if ((openShop != 0) && SHOP_FLAGS(openShop)->nameKeyboardOpen != 0) {
        proc->list.flags21 = (unsigned char)(proc->list.flags21 & ~1);
        return 0;
    }
    proc->waiting = 0;
    return 0;
}
