/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawEditorGlyphWithSprite ov017_021f1524_usa_m2c_sweep_sp2p4_frame_170
#define CopyCanvasToVram target_01ff8724
#define DestroySoundHandle target_02005b70
#define DestructSpriteImage target_02009ec8
#define SetSpriteAnimationIndex target_0200aa2c
#define DestroyMemberAt20 target_0200cd04
#define ConstructSpriteB target_02011758
#define SetSpriteAnimParams target_020118bc
#define GetSpriteTileNumber target_0200aa84
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

void CopyCanvasToVram();
void DestroySoundHandle();
void DestructSpriteImage();
void SetSpriteAnimationIndex();
void DestroyMemberAt20();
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
    DestroySoundHandle(&sprite.sound);
    DestroyMemberAt20(sprite.motion);
}
