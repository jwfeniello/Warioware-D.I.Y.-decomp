#include "wwdiy/company.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_system.h"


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
