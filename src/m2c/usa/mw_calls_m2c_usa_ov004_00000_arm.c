/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructSwingSprite ov004_021dec84_usa_m2c
#define ConstructWidgetList_02011718 target_02011718
/* NAMES END */
#include "wwdiy/company.h"

/* Declared without parameters: the call below passes nothing, and the
 * sprite is still in r0 from the caller, as in the retail code. */
void ConstructWidgetList_02011718();
extern int target_021ed1c4;        /* the vtable of CompanySwingSprite */

/* Constructs a CompanySwingSprite: the sprite control base, then the swing
 * stopped, scale 1.0 x 1.0, rotation 0 and bit 0 of byte 0xDF set. */
void *ConstructSwingSprite(CompanySwingSprite *sprite) {
    ConstructWidgetList_02011718();
    sprite->sprite.vtable = &target_021ed1c4;
    sprite->swingTime = 0;
    *(int *)((unsigned char *)sprite + COMPANY_SWING_SCALE_X) = 0x1000;
    *(int *)((unsigned char *)sprite + COMPANY_SWING_SCALE_Y) = 0x1000;
    *(short *)((unsigned char *)sprite + COMPANY_SWING_ROTATION) = 0;
    ((unsigned char *)sprite)[0xDF] = (unsigned char)((((unsigned char *)sprite)[0xDF] & ~1) | 1);
    return sprite;
}
