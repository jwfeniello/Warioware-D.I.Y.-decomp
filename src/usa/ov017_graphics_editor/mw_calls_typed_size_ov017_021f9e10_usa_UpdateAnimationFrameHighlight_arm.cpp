/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateAnimationFrameHighlight ov017_021f9e10_usa_UpdateAnimationFrameHighlight
#define gGraphicsSelectorObject target_021a2ba4
#define __dynamic_cast target_020b6384
#define SetSpriteAnimationIndex target_0200aa2c
#define gSaveManagerHigh target_021cad24
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
#define GetObjectArtFrameCount target_02031458
#define DrawObjectFrameTilePreview target_021fe128
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern int gGraphicsSelectorObject; /* object of the animation selector */
extern GraphicsAppState gSaveManagerHigh;
extern u8 gTypeInfoCDisplayObject[], gTypeInfoCSprite[]; /* type descriptors for __dynamic_cast */
int GetObjectArtFrameCount(void *, int, int); /* frame count of an animation */
GraphicsWidget *__dynamic_cast(GraphicsWidget *, void *, void *, int);
void DrawObjectFrameTilePreview(GraphicsWidget *, GraphicsSurface *, int, int, int),
    SetSpriteAnimationIndex(u8 *, short);
}

#define FRAMES_PER_ANIMATION 4
#define ICON_FRAME 0x86         /* + i: frame i exists */
#define ICON_SHOWN_FRAME 0x8a   /* + i: frame i is the one shown */
#define ICON_NO_FRAME 0x8e      /* + i: no frame i */

/* Animation callback (table entry 103) of an animation preview widget
 * (id = animation): picks the frame for the widget's animation time
 * (timer >> 12, modulo the frame count), draws it into
 * animationPreviews[animation] and sets the four frame marks of the
 * animation: one per existing frame, a blank for the missing ones and
 * the shown frame highlighted. */
extern "C" void UpdateAnimationFrameHighlight(GraphicsObjectMenu *menu,
                                                                 GraphicsWidget *widget) {
  unsigned animation = widget->id;
  int frames = GetObjectArtFrameCount(gSaveManagerHigh.game,
                               gGraphicsSelectorObject, animation);
  int frame = (*(unsigned *)widget->motion >> 12) % frames;
  if (widget)
    widget = __dynamic_cast(widget, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
  DrawObjectFrameTilePreview(widget, &menu->animationPreviews[animation], gGraphicsSelectorObject, animation,
                  frame);
  /* the marks taken as rows of four: indexing frameMarks[animation * 4]
   * compiles differently */
  GraphicsWidget *marks =
      ((GraphicsWidget (*)[FRAMES_PER_ANIMATION])menu->frameMarks)[animation];
  for (int i = 0; i < FRAMES_PER_ANIMATION; ++i)
    SetSpriteAnimationIndex(marks[i].image, i < frames ? i + ICON_FRAME : i + ICON_NO_FRAME);
  SetSpriteAnimationIndex(marks[frame].image, frame + ICON_SHOWN_FRAME);
}
