/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeletingDestructSwingSprite ov004_021ea608_usa_call
#define DeletingDestructSwingSpriteList ov004_021ea638_usa_call
#define OperatorDelete_02002878 target_02002878
#define DestructSoundPlayer target_02005b70
#define DestructSpriteImage target_02009ec8
#define DestructMotion target_0200cd04
#define DestructDisplayContainerBase target_02011b80
/* NAMES END */
#include "wwdiy/company.h"

void OperatorDelete_02002878(void *object);
void DestructSoundPlayer(void *player);
void DestructSpriteImage(void *image);
void DestructMotion(void *motion);
void DestructDisplayContainerBase(SceneList *list);

/* The deleting destructors of the swinging sprite (CSpriteAffine) and of the
 * list that holds the two of them (CSpriteAffineContainer). */
CompanySwingSprite *DeletingDestructSwingSprite(CompanySwingSprite *swing)
{
    DestructSpriteImage(swing->sprite.image);
    DestructSoundPlayer(swing->sprite.sound);
    DestructMotion(swing->sprite.motion);
    OperatorDelete_02002878(swing);
    return swing;
}

SceneList *DeletingDestructSwingSpriteList(SceneList *list)
{
    DestructDisplayContainerBase(list);
    OperatorDelete_02002878(list);
    return list;
}
