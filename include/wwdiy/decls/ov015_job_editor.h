/* Routines and globals of ov015_job_editor that several of its sources share.
 *
 * Declared here once for the sources that use them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_OV015_JOB_EDITOR_H
#define WWDIY_DECLS_OV015_JOB_EDITOR_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Data, by address. */
extern int vtable_CGTBeit_021e3398; /* 0x021e3398 */
extern int vtable_CGTBeit; /* 0x021e33f8 */
extern int vtable_CGTBeit_021e3468; /* 0x021e3468 */

#ifdef __cplusplus
}
#endif

#endif
