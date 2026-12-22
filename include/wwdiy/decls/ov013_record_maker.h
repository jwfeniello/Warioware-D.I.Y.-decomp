/* Routines and globals of ov013_record_maker that several of its sources share.
 *
 * Declared here once for the sources that use them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_OV013_RECORD_MAKER_H
#define WWDIY_DECLS_OV013_RECORD_MAKER_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Data, by address. */
/* Player volume of each volume index and pan of each pan index. */
extern u8 gRecordVolumeLevels[]; /* 0x021e215c */
extern s8 gRecordPanLevels[]; /* 0x021e2164 */
/* The vtables of the scene, its virtual base and its control, and the
 * table of vtables (VTT) passed to the SceneBase destructor. */
extern int vtable_CRTHome_021e3878; /* 0x021e3878 */
extern int vtable_CRTHome; /* 0x021e38d8 */
extern int vtable_CRTHome_021e3948; /* 0x021e3948 */

#ifdef __cplusplus
}
#endif

#endif
