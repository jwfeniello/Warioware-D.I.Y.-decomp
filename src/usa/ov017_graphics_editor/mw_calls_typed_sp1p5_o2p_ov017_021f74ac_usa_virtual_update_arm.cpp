/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateGraphicsObjectMenu ov017_021f74ac_usa_virtual_update
#define ScrollHelpTextAtNormalSpeed target_02038d58
#define ScrollHelpTextWithShoulderKeys target_02038d04
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define UpdateHelpTextAhead target_02038cf0
#define SlideBarTextLayer target_02038d8c
#define UpdatePromptPaletteCycle target_020378f8
#define GetSpriteTileNumber target_0200aa84
#define IncrementCounter target_02039d4c
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;
#include "wwdiy/graphics_editor.h"

extern "C" {
void UpdateHelpTextAhead(void);
void ScrollHelpTextAtNormalSpeed(GraphicsObjectMenu *);
void ScrollHelpTextWithShoulderKeys(GraphicsObjectMenu *);
void SlideBarTextLayer(GraphicsObjectMenu *);
void UpdatePromptPaletteCycle(GraphicsObjectMenu *, int, int);
int GetSpriteTileNumber(void *);
void QueueCanvasToVramDmaCopy(GraphicsSurface *, int, int, int, int);
void IncrementCounter(GraphicsObjectMenu *, int);
}

/* The scene's control at 0x38; slot 3 advances it. */
struct Component { virtual int entry0(); virtual int entry1(); virtual int entry2(); virtual int update(int); };

/* Words of the scene's virtual base, whose offset the vtable keeps at
 * [-3]: probably the time step passed to the updates and a frame
 * counter. */
#define BASE_TIME_STEP 28
#define BASE_FRAME_COUNTER 32
#define BOTH_ENGINES_OBJ 0x38 /* VRAM target: sprite tiles of both engines */
#define ICON_FRAME_BYTES 1024

/* Per-frame update of the object screen: advances the scene's control,
 * scrolls (ScrollHelpTextAtNormalSpeed while the resize screen is shown, else
 * ScrollHelpTextWithShoulderKeys), steps the background and the palette
 * animation, then copies frame (counter / 4) % 16 of images25A0[0] into
 * the two 1 KB halves of widgetBB18's sprite tiles. The virtual base is
 * reached through the vtable offset as the retail code does. */
extern "C" void UpdateGraphicsObjectMenu(GraphicsObjectMenu *menu) {
 u8 *self = (u8 *)menu;
 UpdateHelpTextAhead();
 int offset = (*(int **)self)[-3];
 ((Component *)&menu->vtable38)->update(*(int *)(self + offset + BASE_TIME_STEP));
 /* bit 3 of flags20: the resize panel is visible ((flags20 >> 3) & 1
  * compiles differently) */
 if (((u32)(menu->resizePanel.flags20 << 28) >> 31) != 0) ScrollHelpTextAtNormalSpeed(menu);
 else ScrollHelpTextWithShoulderKeys(menu);
 SlideBarTextLayer(menu);
 offset = (*(int **)self)[-3];
 UpdatePromptPaletteCycle(menu, 32, *(int *)(self + offset + BASE_TIME_STEP));
 int tileOffset = GetSpriteTileNumber(menu->widgetBB18.image) << 7;
 offset = (*(int **)self)[-3];
 int counter = *(int *)(self + offset + BASE_FRAME_COUNTER);
 int frameOffset = ((counter / 4) & 15) * ICON_FRAME_BYTES;
 QueueCanvasToVramDmaCopy(&menu->images25A0[0], BOTH_ENGINES_OBJ, frameOffset, tileOffset, ICON_FRAME_BYTES);
 QueueCanvasToVramDmaCopy(&menu->images25A0[0], BOTH_ENGINES_OBJ, frameOffset, tileOffset + ICON_FRAME_BYTES, ICON_FRAME_BYTES);
 IncrementCounter(menu, 0);
}
