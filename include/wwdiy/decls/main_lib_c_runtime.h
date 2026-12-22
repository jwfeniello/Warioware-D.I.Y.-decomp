/* Routines of src/usa/main/lib_c_runtime that other sources call.
 *
 * Declared here once for the sources that call them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_MAIN_LIB_C_RUNTIME_H
#define WWDIY_DECLS_MAIN_LIB_C_RUNTIME_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Routines, by address. */
void printf(const char *msg); /* 0x020aaedc */
void *strncpy(void *, const void *, unsigned); /* 0x020ab4f0 */

/* The runtime's division. */
s32 _s32_div_f(s32 num, s32 den); /* 0x020b3f68 */

void __cxa_vec_ctor(void *array, int count, int size, void *construct, void *destruct); /* 0x020b5f70 */
void __cxa_vec_cleanup(void *array, int count, int size, void *destructor); /* 0x020b6020 */
u8 *__dynamic_cast(void *object, void *from, void *to, int hint); /* 0x020b6384 */

#ifdef __cplusplus
}
#endif

#endif
