typedef unsigned char u8;
typedef unsigned int u32;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/save_access.h"
#include "wwdiy/microgame_engine.h"

extern "C" {
extern u8 gMessageBank[];
extern int gGraphicsEditObject, gGraphicsEditFrame, gGraphicsEditAnimation;
int GetObjectSize(u8 *, int), GetObjectArtFrameCount(u8 *, int, int), GetSpriteTileNumber(u8 *image);
u8 *GetObjectFrameTiles_02031498(u8 *, int, int, int), *AllocWithFlags(u32 size, int);
char *GetObjectArtName(u8 *, int, int), *GetMessageString(u8 *, int);
void ConstructImageBuffer(GraphicsSurface *), DestructImageBuffer(GraphicsSurface *),
    InitObjectFrameCanvas(GraphicsSurface *, int size),
    ReadPackedTileRegion(GraphicsCanvas *, u8 *), WritePackedTileRegion(GraphicsSurface *, u8 *),
    FreeHeapLocked(void *), CopyToVram(int target, void *, u32 offset, u32 size),
    SetEntryAnimation(GraphicsWidget *, int, int animation),
    SetSpriteAnimationIndex(u8 *image, short animation),
    DrawSpriteText_020376c4(GraphicsWidget *, char *, int),
    PlaceDisplayObjectAt(GraphicsWidget *, void *);
}

#define EDITED_GAME ((u8 *)gSaveManager.writeRecord)
#define TEXT_NO_ANIMATION 0x24
/* The picker's first stage among GraphicsEditor.pickerWidgets: four frame
 * marks per animation, then for each animation a button, an icon and a name. */
#define PICKER_ANIMATION_BUTTONS 20
#define PICKER_ANIMATION_ICONS 24
#define PICKER_ANIMATION_NAMES 28
#define MARK_USED 0
#define MARK_UNUSED 4
#define ICON_ANIMATION 0x99        /* + animation */
#define ICON_EMPTY_ANIMATION 0x193 /* + object size */

#pragma always_inline on
static inline GraphicsWidget *GetPickerWidget(GraphicsEditor *editor, int index) {
    return &editor->pickerWidgets[index];
}

/* Fills the first stage of the frame picker: for each of the object's four
 * animations its name, its number of cels and its first cel, and puts the
 * cursor on the one picked. */
extern "C" void RefreshGraphicsSelectionPreviews(GraphicsEditor *editor) {
    int size = GetObjectSize(EDITED_GAME, gGraphicsEditObject);
    GraphicsSurface preview;
    ConstructImageBuffer(&preview);
    InitObjectFrameCanvas(&preview, size);
    for (int i = 0; i < 4; i++) {
        int count = GetObjectArtFrameCount(EDITED_GAME, gGraphicsEditObject, i);
        GraphicsWidget *button = &editor->pickerWidgets[PICKER_ANIMATION_BUTTONS + i];
        GraphicsWidget *icon = &editor->pickerWidgets[PICKER_ANIMATION_ICONS + i];
        GraphicsWidget *marks = &editor->pickerWidgets[i * 4];
        if (editor->pickerAnimation == -1 && count != 0)
            editor->pickerAnimation = i;
        SetEntryAnimation(button, 0, size);
        for (int frame = 0; frame < 4; frame++)
            SetEntryAnimation(&marks[frame], 0, frame < count ? MARK_USED : MARK_UNUSED);
        if (count != 0) {
            SetSpriteAnimationIndex(icon->image, i + ICON_ANIMATION);
            button->touchDisabled = count == 0;
            u32 tile = (unsigned short)GetSpriteTileNumber(icon->image);
            if (gGraphicsEditAnimation == i && gGraphicsEditFrame == 0) {
                /* The frame being edited is not in the game's data yet. */
                u8 *packed = AllocWithFlags(
                    (&editor->canvas[gGraphicsEditFrame][editor->canvasBuffer])->surface.size, 0);
                ReadPackedTileRegion(&editor->canvas[gGraphicsEditFrame][editor->canvasBuffer], packed);
                WritePackedTileRegion(&preview, packed);
                FreeHeapLocked(packed);
            } else
                WritePackedTileRegion(&preview, GetObjectFrameTiles_02031498(
                                                    EDITED_GAME, gGraphicsEditObject, i, 0));
            CopyToVram(GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ, preview.pixels, tile << 7, preview.size);
        } else
            SetSpriteAnimationIndex(icon->image, size + ICON_EMPTY_ANIMATION);
        DrawSpriteText_020376c4(&editor->pickerWidgets[PICKER_ANIMATION_NAMES + i],
                                count != 0 ? GetObjectArtName(EDITED_GAME, gGraphicsEditObject, i)
                                           : GetMessageString(gMessageBank, TEXT_NO_ANIMATION),
                                1);
    }
    GraphicsWidget *cursor = &editor->pickerWidgets[PICKER_CURSOR];
    PlaceDisplayObjectAt(cursor, GetPickerWidget(editor, PICKER_ANIMATION_BUTTONS + editor->pickerAnimation));
    SetEntryAnimation(cursor, 0, 0);
    DestructImageBuffer(&preview);
}
