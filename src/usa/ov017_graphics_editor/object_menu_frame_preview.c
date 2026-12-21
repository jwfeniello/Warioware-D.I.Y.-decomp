typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

void WritePackedTileRegion();
void RequestSceneMode();
void ReturnToPreviousScene();
void PlaySoundEffect();
void UploadSpriteTilesToVram();
void DrawObjectTileCostSummary();
void OpenObjectSizePicker();
extern GraphicsAppState gSaveManagerHigh;
extern s32 gGraphicsMenuAnimation; /* animation chosen on the object screen */
extern s32 gGraphicsEditObject; /* object the paint screen edits */
extern s32 gGraphicsMenuObject; /* object chosen on the object screen */
extern s32 gGraphicsEditFrame; /* frame the paint screen edits */
extern s32 gGraphicsEditAnimation; /* animation the paint screen edits */
extern s32 gGraphicsEditTarget; /* enum GraphicsEditTarget */
s32 GetObjectFrameTiles_02031498();
u16 GetSpriteTileNumber();
u32 CountArtBlocks();

/* Plays sound effect 0x24. */
void PlaySoundEffect24(GraphicsObjectMenu *menu) {
    PlaySoundEffect(&menu->soundEffects, 0x24);
}

/* Fade end callback of the ways out of the object screen (table entries 38
 * and 59): ReturnToPreviousScene on the scene manager, which leaves the scene. */
void LeaveGraphicsObjectMenuScene(GraphicsObjectMenu *menu) {
    ReturnToPreviousScene(menu->sceneManager);
}

/* Unpacks the tiles of one frame of an object animation into image and
 * uploads them to the sprite tiles of widget (128 bytes per tile number; the
 * shift pair keeps the 16-bit tile number as the retail code does). Does
 * nothing without a widget. */
void DrawObjectFrameTilePreview(GraphicsWidget *widget, GraphicsSurface *image, s32 object, s32 animation, s32 frame) {
    if (widget == 0) {
        return;
    }
    WritePackedTileRegion(image, GetObjectFrameTiles_02031498(gSaveManagerHigh.game, object, animation, frame));
    UploadSpriteTilesToVram(GRAPHICS_SPRITE_VRAM, image->pixels, (u32) (GetSpriteTileNumber(widget->image) << 0x10) >> 9, image->size, 0);
}

/* Animation end callback: clears the busy flag and opens the frame size
 * picker. */
void ClearFlagAndRefresh_021fc49c(GraphicsObjectMenu *menu) {
    menu->controlFlags &= ~GRAPHICS_SCENE_BUSY;
    OpenObjectSizePicker(menu);
}

/* Shows the free object tiles minus frameCost (the cost of one more frame). */
void RefreshGraphicsView(GraphicsObjectMenu *menu) {
    DrawObjectTileCostSummary(menu, 1, menu->frameCost);
}

/* Switches to the paint screen (scene 0xB) to edit frame 0 of the chosen
 * object and animation. */
void EnterGraphicsSceneMode(GraphicsObjectMenu *menu) {
    RequestSceneMode(menu->sceneManager, 0xB);
    gGraphicsEditTarget = GRAPHICS_EDIT_OBJECT;
    gGraphicsEditObject = gGraphicsMenuObject;
    gGraphicsEditAnimation = gGraphicsMenuAnimation;
    gGraphicsEditFrame = 0;
}

/* Shows the free object tiles plus the tiles the chosen animation uses. */
void RefreshObjectFramePreview(GraphicsObjectMenu *menu) {
    DrawObjectTileCostSummary(menu, 0, CountArtBlocks(gSaveManagerHigh.game, gGraphicsMenuObject, menu->animation));
}
