/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseTutorialBalloon main_02044530_usa_cppvirtual
#define ReleaseImageBuffer target_01ff8364
/* NAMES END */
#include "wwdiy/menu_ui.h"

/* The widget list's virtual slot 9: releases the attached controls. */
struct DispatchSlot9 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual void method_8();
    virtual int method_9(...);
};
extern "C" void ReleaseImageBuffer(...);

/* Releases the tutorial balloon's resources: its four canvases and its
 * controls; forgets the body's VRAM addresses. */
extern "C" void ReleaseTutorialBalloon(TutorialBalloon *balloon)

{
  ReleaseImageBuffer(&balloon->blankImage);
  ReleaseImageBuffer(&balloon->image);
  ReleaseImageBuffer(&balloon->image128);
  ReleaseImageBuffer(&balloon->image150);
  ((DispatchSlot9 *)(balloon))->method_9();
  balloon->subTiles = 0;
  balloon->mainTiles = 0;
  return;
}
