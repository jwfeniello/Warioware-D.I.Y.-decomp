typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

void SetRomDirectory();
void DestructSoundPlayer();
void DestructSpriteImage();
void SetSpriteAnimationIndex();
void QueueObjCharFile();
void DestructMotion();
void ConstructSpriteB();
void SetSpriteAnimParams();
extern u8 gOamSystem[];
extern u8 str_Menu_GTG_ov017[];  /* Menu/GTG */
s32 GetSpriteTileNumber();

/* Loads image resource `resource` into the sprite tiles of sprite
 * animation 0x47, through a temporary widget on the stack. Does nothing for
 * resource 0. */
void LoadImageResourceToSprite(GraphicsEditor *editor, s32 resource) {
    GraphicsWidget sprite;

    if (resource != 0) {
        SetRomDirectory(str_Menu_GTG_ov017);
        ConstructSpriteB(&sprite);
        SetSpriteAnimParams(&sprite, editor->spriteParams[0], editor->spriteParams[1], 0);
        SetSpriteAnimationIndex(sprite.image, 0x47);
        QueueObjCharFile(gOamSystem, 0x30, resource, GetSpriteTileNumber(sprite.image) << 7, 0);
        DestructSpriteImage(sprite.image);
        DestructSoundPlayer(&sprite.sound);
        DestructMotion(sprite.motion);
    }
}
