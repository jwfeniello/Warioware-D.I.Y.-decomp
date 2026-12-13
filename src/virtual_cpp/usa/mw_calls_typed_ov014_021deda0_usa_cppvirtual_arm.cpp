/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IncrementCounter target_02039d4c
#define UpdateSceneLayerScroll target_02038cf0
#define UpdateScrollWithSpeedButton target_02038d04
#define ScrollBackgroundStep target_02038d8c
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef unsigned char u8;

/* The scene's control (SceneBase.control) seen through its vtable: slot 3
 * updates it with the frame time. */
struct ControlTable {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual int update(...);
};
extern "C" void UpdateSceneLayerScroll(ComicHome *home);
extern "C" void UpdateScrollWithSpeedButton(ComicHome *home);
extern "C" void ScrollBackgroundStep(ComicHome *home);
extern "C" void IncrementCounter(ComicHome *home, int kind);

/* Virtual slot 5 of the scene, its frame update (proposed UpdateComicHome):
 * scrolls the layers, updates the scene's control and, while the saving
 * window's unknown170 is 0, counts a frame for comics (IncrementCounter;
 * probably the editing time of PickRandomSceneVariant_021e268c). */
extern "C" void ov014_021deda0_usa_cppvirtual(ComicHome *home)
{
  u8 *self = (u8 *)home;
  UpdateSceneLayerScroll(home);
  /* The argument is read through the virtual-base offset at vtable[-3]
   * (+0x1C), as the retail code does; probably the frame time. */
  ((ControlTable *)&home->base.control)->update(*(int *)(self + *(int *)(*(int *)self + -0xc) + 0x1c));
  UpdateScrollWithSpeedButton(home);
  ScrollBackgroundStep(home);
  if (home->savingWindow.state == 0) {
    IncrementCounter(home, 2 /* SAVE_KIND_COMIC */);
    return;
  }
  return;
}
