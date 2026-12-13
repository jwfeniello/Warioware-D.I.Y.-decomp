/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateComicPlayer ov028_021de934_usa_cppvirtual
#define UpdateTransferCountDisplay target_021df880_a1
/* NAMES END */
#include "wwdiy/comic_player.h"

/* The scene control's virtual functions; slot 3 is its per-frame update. */
struct SceneControlMethods {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual int update(...);
};
extern "C" void UpdateTransferCountDisplay(ComicPlayer *);

/* The scene's per-frame update: updates the scene control with a value of
 * the virtual base (the word at +0x1C of the object whose offset
 * vtable[-3] holds), then the transfer count. */
extern "C" void UpdateComicPlayer(ComicPlayer *scene)

{
  ((SceneControlMethods *)&scene->base.control)->update(
      *(unsigned *)((unsigned char *)scene + ((int *)scene->base.vtable)[-3] + 0x1c));
  UpdateTransferCountDisplay(scene);
  return;
}
