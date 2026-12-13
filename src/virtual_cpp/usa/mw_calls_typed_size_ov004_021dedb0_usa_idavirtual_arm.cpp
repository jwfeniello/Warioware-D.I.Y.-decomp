/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AttachSwingSpritesToList ov004_021dedb0_usa_idavirtual
#define AttachChildToVector_02010eb0 target_02010eb0
#define SetSpriteAnimParams target_020118bc
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/company.h"

/* The sprite's virtual methods; slot 14 takes the sprite's layout record
 * (64 bytes, 16 words) and the object its callbacks run on. */
struct SpriteMethods {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual void method_8();
    virtual void method_9();
    virtual void method_10();
    virtual void method_11();
    virtual void method_12();
    virtual void method_13();
    virtual void setLayout(int *, void *);
};
extern "C" void AttachChildToVector_02010eb0(...);
extern "C" void SetSpriteAnimParams(...);

#define LAYOUT_WORDS 16                /* one 64-byte layout record */

/* AttachSpriteWidgetToVector for the 0x17C-byte swing sprites (a second
 * build of the same function): each of `count` sprites gets the animation
 * files, its layout record and the receiver, its index as id, and is
 * attached to `list`. */
extern "C" void AttachSwingSpritesToList(void *list, int sprites, int *layouts, int count, void *receiver,
                                               int palette, int characters, int flags)
{
  int i;
  u8 *sprite;

  for ( i = 0; i < count; ++i )
  {
    sprite = (u8 *)(sprites + (int)sizeof(CompanySwingSprite) * i);
    SetSpriteAnimParams(sprite, palette, characters, flags);
    ((SpriteMethods *)(sprite))->setLayout(&layouts[LAYOUT_WORDS * i], receiver);
    ((CompanySwingSprite *)sprite)->sprite.id = i;
    AttachChildToVector_02010eb0(list, sprite);
  }
}
