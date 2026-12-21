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
