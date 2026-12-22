/* Routines and globals of ov001_main_menu that several of its sources share.
 *
 * Declared here once for the sources that use them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_OV001_MAIN_MENU_H
#define WWDIY_DECLS_OV001_MAIN_MENU_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Data, by address. */
extern int vtable_CMainMenu; /* 0x021e0b08 */
extern int vtable_CMainMenu_021e0b78; /* 0x021e0b78 */

#ifdef __cplusplus
}
#endif

#endif
