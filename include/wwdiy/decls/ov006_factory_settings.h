/* Routines and globals of ov006_factory_settings that several of its sources share.
 *
 * Declared here once for the sources that use them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_OV006_FACTORY_SETTINGS_H
#define WWDIY_DECLS_OV006_FACTORY_SETTINGS_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Data, by address. */
extern int vtable_CFactory_021e1bb8; /* 0x021e1bb8 */
extern int vtable_CFactory; /* 0x021e1c18 */
extern int vtable_CFactory_021e1c88; /* 0x021e1c88 */

#ifdef __cplusplus
}
#endif

#endif
