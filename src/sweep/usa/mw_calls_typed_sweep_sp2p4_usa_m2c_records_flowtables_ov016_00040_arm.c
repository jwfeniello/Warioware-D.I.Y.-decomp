/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectShipLock ov016_021e3aa0_usa_m2c_records_flowtables_sweep_sp2p4_loop1
#define SetControlVisibility target_0200ea20
#define gMessageBank target_021a2760
#define gEditLock target_021a2c24
#define GetMessageString target_0200c3cc
#define SeekControlAnimationToEnd target_0200e360
#define LoadTwoResources target_0200136c
#define LoadScreenTilemap target_02009380
#define MoveSpriteToObjectPos target_0200f144
#define DrawWrappedMessage target_021e3bec
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/ship_screen.h"

/* The page tilemap names (data_ov016_021e41ec, 12 entries); entries 9 and
 * 10 are ShipLock0.NSCR and ShipLock1.NSCR. */
extern char *target_021e41ec[];
#define SHIP_PAGE_TILEMAP_LOCK 9
extern unsigned char target_021e6108[];  /* "Menu/Ship" */
extern unsigned char gMessageBank[];
extern int gEditLock;
extern int gShipKind;
const char *GetMessageString(unsigned char *, int);
unsigned int SeekControlAnimationToEnd(ShipSprite *);
void LoadTwoResources(unsigned char *);
void LoadScreenTilemap(BgLayer *, char *, int, int);
void SetControlVisibility(ShipSprite *, int);
void MoveSpriteToObjectPos(ShipSprite *, ShipSprite *, unsigned short, int);
void DrawWrappedMessage(ShipScreen *, const char *);

/* Selects import setting `lock` (SHIP_LOCK_FREE or SHIP_LOCK_LOCKED): shows
 * its tilemap (ShipLock0/1) on main BG0, moves the cursor to its button
 * (jumping there when the cursor was hidden), shows preview[5] for a lock
 * and draws the setting's explanation (MesgShipB, by kind; lessons get the
 * "anyone but Wario" texts). Out of range it hides colors' cursor, not the
 * lock cursor. */
void SelectShipLock(ShipScreen *ship, int lock) {
    int locked;
    int message;
    int cursorShown;

    LoadTwoResources(target_021e6108);
    ship->lock = lock;
    if ((lock >= 0) && (lock < SHIP_LOCK_OPTIONS)) {
        LoadScreenTilemap(gBgLayers, target_021e41ec[lock + SHIP_PAGE_TILEMAP_LOCK], 0, 0);
        if (MENU_CONTROL_BITS(&ship->locks[SHIP_LOCK_CURSOR])->visible != 0) {
            cursorShown = 1;
        } else {
            cursorShown = 0;
        }
        SetControlVisibility(&ship->locks[SHIP_LOCK_CURSOR], 1);
        MoveSpriteToObjectPos(&ship->locks[SHIP_LOCK_CURSOR], &ship->locks[ship->lock], 8U, 4);
        if (cursorShown == 0) {
            SeekControlAnimationToEnd(&ship->locks[SHIP_LOCK_CURSOR]);
        }
        if (ship->lock == SHIP_LOCK_LOCKED) {
            locked = 1;
        } else {
            locked = 0;
        }
        SetControlVisibility(&ship->preview[5], locked);
        if (ship->lock == SHIP_LOCK_FREE) {
            message = SHIP_MSG_UNLOCKED;
        } else if (gEditLock == SHIP_EDIT_LESSON) {
            message = SHIP_MSG_LOCK_LESSON;
        } else {
            message = SHIP_MSG_LOCK;
        }
        DrawWrappedMessage(ship, GetMessageString(gMessageBank, message + gShipKind));
        return;
    }
    SetControlVisibility(&ship->colors[SHIP_COLOR_CURSOR], 0);
}
