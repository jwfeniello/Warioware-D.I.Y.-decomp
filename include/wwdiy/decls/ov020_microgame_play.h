/* Routines and globals of ov020_microgame_play that several of its sources share.
 *
 * Declared here once for the sources that use them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_OV020_MICROGAME_PLAY_H
#define WWDIY_DECLS_OV020_MICROGAME_PLAY_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Routines, by address. */
void StartPlayRound(void *); /* 0x021e3cc0 */
void ClampInt(int *value, int min, int max); /* 0x021e4fac */

#ifdef __cplusplus
}
#endif

#endif
