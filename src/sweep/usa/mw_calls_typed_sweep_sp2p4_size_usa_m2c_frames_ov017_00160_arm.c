/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadImageResourceToSprite ov017_021f293c_usa_m2c_sweep_sp2p4_frame_174_s
#define LoadTwoResources target_0200136c
#define DestroySoundHandle target_02005b70
#define DoNothing_02009ec8 target_02009ec8
#define SetSpriteAnimationIndex target_0200aa2c
#define QueueObjCharFile target_0200b0d8
#define DestroyMemberAt20 target_0200cd04
#define ConstructSpriteB target_02011758
#define SetSpriteAnimParams target_020118bc
#define gOamSystem target_021a0b70
#define GetSpriteTileNumber target_0200aa84
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/graphics_editor.h"

M2C_UNK LoadTwoResources();
M2C_UNK DestroySoundHandle();
M2C_UNK DoNothing_02009ec8();
M2C_UNK SetSpriteAnimationIndex();
M2C_UNK QueueObjCharFile();
M2C_UNK DestroyMemberAt20();
M2C_UNK ConstructSpriteB();
M2C_UNK SetSpriteAnimParams();
extern M2C_UNK gOamSystem;
extern M2C_UNK target_022052c4;
s32 GetSpriteTileNumber();

/* Loads image resource `resource` into the sprite tiles of sprite
 * animation 0x47, through a temporary widget on the stack. Does nothing for
 * resource 0. */
void LoadImageResourceToSprite(GraphicsEditor *editor, s32 resource) {
    GraphicsWidget sprite;

    if (resource != 0) {
        LoadTwoResources(&target_022052c4);
        ConstructSpriteB(&sprite);
        SetSpriteAnimParams(&sprite, editor->spriteParams[0], editor->spriteParams[1], 0);
        SetSpriteAnimationIndex(sprite.image, 0x47);
        QueueObjCharFile(&gOamSystem, 0x30, resource, GetSpriteTileNumber(sprite.image) << 7, 0);
        DoNothing_02009ec8(sprite.image);
        DestroySoundHandle(&sprite.sound);
        DestroyMemberAt20(sprite.motion);
    }
}
