typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

void CopyCanvasToVram();
void DestructSoundPlayer();
void DestructSpriteImage();
void SetSpriteAnimationIndex();
void DestructMotion();
void ConstructSpriteB();
void SetSpriteAnimParams();
s32 GetSpriteTileNumber();

/* Copies the text tool's glyph surface to VRAM target vramTarget, at the
 * sprite tiles of sprite animation 0x47 (found through a temporary widget
 * on the stack). CopyCanvasToVram is the ITCM whole-surface copy to
 * VRAM. */
void DrawEditorGlyphWithSprite(GraphicsEditor *editor, s32 vramTarget) {
    GraphicsWidget sprite;

    ConstructSpriteB(&sprite);
    SetSpriteAnimParams(&sprite, editor->spriteParams[0], editor->spriteParams[1], 0);
    SetSpriteAnimationIndex(sprite.image, 0x47);
    CopyCanvasToVram(&editor->glyphSurface, vramTarget, GetSpriteTileNumber(sprite.image) << 7);
    DestructSpriteImage(sprite.image);
    DestructSoundPlayer(&sprite.sound);
    DestructMotion(sprite.motion);
}
