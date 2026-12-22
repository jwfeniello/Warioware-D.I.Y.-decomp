/* Routines of src/usa/itcm that other sources call.
 *
 * Declared here once for the sources that call them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_ITCM_H
#define WWDIY_DECLS_ITCM_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Routines, by address. */
unsigned NextMicrogameRandomValue(void *); /* 0x01ff8024 */
int RandomRangeInclusive_01ff80b4(unsigned char *random, int low, int high); /* 0x01ff80b4 */
void ConstructImageBuffer(void *p); /* 0x01ff81c4 */
void *DestructImageBuffer(void *image); /* 0x01ff81fc */
void InitCanvasSurface(void *p, s32 w, s32 h); /* 0x01ff82f0 */
void ReleaseImageBuffer(void *a); /* 0x01ff8364 */
void LoadCanvasCharFileWithFormat(void *a, void *b, int c, int d); /* 0x01ff8540 */
void QueueCanvasToVram(void *canvas, int target, int vram); /* 0x01ff87cc */
void PauseMicrogame(void *); /* 0x01ff9e08 */
void ResumeMicrogame(void *); /* 0x01ff9e28 */

#ifdef __cplusplus
}
#endif

#endif
