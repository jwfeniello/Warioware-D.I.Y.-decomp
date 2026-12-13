/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateComicPlayer ov028_021de934_usa_idavirtual
#define UpdateTransferCountDisplay target_021df880
/* NAMES END */
#include "wwdiy/comic_player.h"

/* The scene control's virtual functions; slot 3 is its per-frame update. */
struct SceneControlMethods {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void update(unsigned);
};
extern "C" void UpdateTransferCountDisplay(...);

/* The scene's per-frame update, a second source of the same function as
 * the _cppvirtual file: updates the scene control, then the transfer
 * count. */
extern "C" void UpdateComicPlayer(ComicPlayer *scene)
{
  ((SceneControlMethods *)&scene->base.control)->update(
      *(unsigned *)((char *)scene + *(unsigned *)(*(unsigned *)scene - 12) + 28));
  UpdateTransferCountDisplay(scene);
}
