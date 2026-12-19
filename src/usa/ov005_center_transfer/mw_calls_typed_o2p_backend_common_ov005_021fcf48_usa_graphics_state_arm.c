/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateShelfButtons ov005_021fcf48_usa_graphics_state
#define SetFooterButton target_0220185c
#define gSaveWorkBuffer target_021a5d24
#define IsCreationFromThisSave target_0202878c
#define IsCreationHeaderValid target_0202da58
#define GetShelfItemBit0 target_020400d8
#define IsInStore target_021ea9f4
#define IsInWarehouse target_021fa288
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern CreationHeader gSaveWorkBuffer;
int IsCreationFromThisSave(SaveRecord *, CreationHeader *, int);
int IsCreationHeaderValid(CreationHeader *);
int GetShelfItemBit0(int shelf, int slot);
int IsInStore(CenterScene *);
int IsInWarehouse(CenterScene *);
void SetFooterButton(void *, int button, int shown, int atOnce);

/* The buttons under the shelf for the product selected. Between two systems
 * (Wii or DS): Send over the own shelf, Request over the partner's catalog.
 * In the Warehouse OK for any product; in the NinSoft Store's design challenge
 * OK only for a game made on this save (CREATION_OWN and the like,
 * IsCreationFromThisSave), and only once it is `loaded`. Products marked with
 * bit 0 on the shelf and ones that failed to load cannot be chosen. */
void UpdateShelfButtons(CenterScene *scene, int atOnce, int loaded) {
    int button;
    int ownProduct;
    int damaged;
    int shown;
    unsigned char own;
    int marked;
    int otherButton;
    int storeShown;
    void *data; int slot;
    slot = scene->shelf.selected;
    marked = 0;
    if ((slot >= 0) && (GetShelfItemBit0((int) &scene->shelf, slot) != 0)) {
        marked = 1;
    }
    damaged = 0;
    if ((scene->shelf.selected >= 0) && (IsCreationHeaderValid(&gSaveWorkBuffer) == 0)) {
        damaged = 1;
    }
    if ((unsigned int) scene->connection <= 1U) {
        own = scene->ownShelf;
        if (own != 0) {
            button = CENTER_BUTTON_SEND;
        } else {
            button = CENTER_BUTTON_REQUEST;
        }
        if (own == 0) {
            otherButton = CENTER_BUTTON_SEND;
        } else {
            otherButton = CENTER_BUTTON_REQUEST;
        }
        if ((scene->shelf.selected >= 0) && (damaged == 0)) {
            shown = 1;
        } else {
            shown = 0;
        }
        if (marked != 0) {
            shown = 0;
        }
        if (scene->stocking != 0) {
            shown = 0;
        }
        if (scene->shelfActive == 0) {
            shown = 0;
        }
        SetFooterButton(scene, button, shown, atOnce);
        SetFooterButton(scene, otherButton, 0, 1);
        return;
    }
    if (IsInWarehouse(scene) != 0) {
        if ((marked == 0) && (damaged == 0)) {
            storeShown = 1;
        } else {
            storeShown = 0;
        }
        SetFooterButton(scene, CENTER_BUTTON_OK, storeShown, atOnce);
        return;
    }
    if (IsInStore(scene) == 0) {
        return;
    }
    if (scene->stocking != 0) {
        return;
    }
    if (loaded == 0) {
        return;
    }
    ownProduct = 0;
    if (scene->shelf.selected >= 0) { data=&gSaveWorkBuffer; if (IsCreationHeaderValid(data)!=0) {
        ownProduct = IsCreationFromThisSave(scene->shelf.record, data, 0);
    }
    }
    SetFooterButton(scene, CENTER_BUTTON_STORE_OK, ownProduct, atOnce);
}
