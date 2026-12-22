/* Routines of src/usa/main/display that other sources call.
 *
 * Declared here once for the sources that call them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_MAIN_DISPLAY_H
#define WWDIY_DECLS_MAIN_DISPLAY_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Routines, by address. */
void AddDisplayChild(void *container, void *child); /* 0x02010eb0 */
void AttachSpriteWidgetToVector(void *a, void *b, void *c, int d, void *e, int f, int g, int h); /* 0x020114b0 */
void SetWidgetListVisibility(void *container, int visible); /* 0x020116a4 */
void *ConstructSpriteB(void *); /* 0x02011758 */
void SetSpriteAnimParams(void *sprite, int cells, int animations, int charName); /* 0x020118bc */
void SetEntryAnimation(void *control, int animation, int frame); /* 0x02011960 */
void DestructDisplayContainerBase(void *); /* 0x02011b80 */
void SelectRadioButton(void *group, short index); /* 0x02011cc8 */
void StartDisplayFade(void *a, int b, int c, int d, int e); /* 0x02012198 */
int DestructSprite(void *sprite); /* 0x02012898 */
void *DestructDisplayContainer(void *list); /* 0x02012908 */
s32 DestructRadioButtonContainer(void *group); /* 0x02012a18 */
u32 *DestructBitmapData(...); /* 0x02012b0c */
u8 *Get8bppTiledPixelAddress(void *pixels, int x, int y, int widthTiles); /* 0x02012d9c */
void DrawCanvasBrushLine(void *p, s32 a, s32 b, s32 c, s32 d, s32 e); /* 0x02013418 */

void SetTileLayer(void *preview, void *canvas, int mode, int b); /* 0x02016854 */
int GetTileLayerMainVramOffset(const void *layer); /* 0x02016e48 */
int GetTileLayerSubVramOffset(const void *layer); /* 0x02016ef8 */
void RestartHelpText(void *); /* 0x02017330 */

#ifdef __cplusplus
}
#endif

#endif
