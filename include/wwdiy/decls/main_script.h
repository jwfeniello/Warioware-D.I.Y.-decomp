/* Routines of src/usa/main/script that other sources call.
 *
 * Declared here once for the sources that call them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_MAIN_SCRIPT_H
#define WWDIY_DECLS_MAIN_SCRIPT_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Routines, by address. */
short ReadScriptS16(u8 *proc, short *value, const void *operand); /* 0x0204c84c */
void DestructEventObject(void); /* 0x0204d470 */ /* CEventObj's destructor */
void ChangeEventObject(void *scene, int object, unsigned int animation, unsigned int effect); /* 0x0204eee8 */
int GetAnimationFrameCount(int animation); /* 0x0204f2b4 */
int RecordErrorCode(int result, int error); /* 0x0204ffe8 */

#ifdef __cplusplus
}
#endif

#endif
