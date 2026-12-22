/* Routines and globals of ov016_ship that several of its sources share.
 *
 * Declared here once for the sources that use them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_OV016_SHIP_H
#define WWDIY_DECLS_OV016_SHIP_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Data, by address. */
/* data_ov016_021e419c, the screen's file name table; byte 0x1C holds the
 * name ShipB1.NCGR. */
extern unsigned char gShipFiles[]; /* 0x021e419c */
extern s32 vtable_CShip; /* 0x021e5abc */
extern s32 vtable_CShip_021e5b2c; /* 0x021e5b2c */
extern unsigned char str_Menu_Ship[]; /* 0x021e6108 */ /* "Menu/Ship" */

#ifdef __cplusplus
}
#endif

#endif
