/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMakerObjectIcons ov012_021e7318_usa_RefreshCreationSlotPreviews_v0
#define SetEntryAnimation target_02011960
#define gSaveWriteRecord target_021cb850
#define ConstructImageBuffer target_01ff81c4
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define DrawObjectArtIcon target_0202cce8
#define CopyCanvasToVram target_01ff8724
#define DestructImageBuffer target_01ff81fc
#define IsMakerObjectLocked target_021e9e64
#define GetFirstObjectFrameTiles target_02031504
#define FindObjectSlotIndex target_02030f50
#define GetSpriteTileNumber target_0200aa84
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

extern "C" {
extern u8 *gSaveWriteRecord; /* the game shown */
void ConstructImageBuffer(CanvasSurface *),
    InitCanvasSurface(CanvasSurface *, int widthTiles, unsigned heightTiles),
    FillCanvas(CanvasSurface *, int color), SetEntryAnimation(MakerWidget *, int state, int),
    DrawObjectArtIcon(u8 *game, CanvasSurface *, int object, int art),
    CopyCanvasToVram(CanvasSurface *, int target, int offset), DestructImageBuffer(CanvasSurface *);
int IsMakerObjectLocked(MicrogameMaker *, int object),
    GetFirstObjectFrameTiles(u8 *game, int object),
    /* the first art of the object that has frames, probably */
    FindObjectSlotIndex(u8 *game, int object), GetSpriteTileNumber(unsigned char *image);
}

#define ICON_TILES 4                                          /* 32 x 32 pixels */
#define ICON_TARGET (GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ)
#define OBJ_TILE_SHIFT 7                                      /* 128 bytes an OBJ tile */

/* Draws the 15 objects' buttons, in the art list and in the import picker:
 * an object with art shows its first frame as a 32 x 32 icon (drawn into
 * the art button's own sprite tiles) and can be pressed. An object without
 * art can't be chosen in the import picker. Its art button shows as empty
 * when the object is under an edit lock and as locked, without input, when
 * it is not: the retail code does the reverse of RefreshMakerArtButtons,
 * which its callers run right afterwards. */
extern "C" void DrawMakerObjectIcons(MicrogameMaker *scene) {
    CanvasSurface icon;
    ConstructImageBuffer(&icon);
    InitCanvasSurface(&icon, ICON_TILES, ICON_TILES);
    FillCanvas(&icon, 0);
    int object;
    MakerWidget *importButton;
    MakerWidget *artButton;
    for (object = 0; object < MAKER_OBJECTS; object++) {
        if (IsMakerObjectLocked(scene, object)) {
            artButton = &scene->artButtons[object + 1];
            SetEntryAnimation(artButton, ART_EMPTY, 0);
        } else {
            artButton = &scene->artButtons[object + 1];
            SetEntryAnimation(artButton, ART_LOCKED, 0);
            artButton->flags |= MAKER_LOCKED;
        }
        importButton = &scene->importWidgets[object];
        SetEntryAnimation(importButton, ART_EMPTY, 0);
        importButton->flags |= MAKER_LOCKED;
        if (GetFirstObjectFrameTiles((*(&gSaveWriteRecord)), object)) {
            SetEntryAnimation(artButton, ART_MADE, 0);
            artButton->flags &= ~MAKER_LOCKED;
            SetEntryAnimation(importButton, ART_MADE, 0);
            importButton->flags &= ~MAKER_LOCKED;
            u8 *game = (*(&gSaveWriteRecord));
            DrawObjectArtIcon(game, &icon, object, FindObjectSlotIndex(game, object));
            CopyCanvasToVram(&icon, ICON_TARGET,
                             GetSpriteTileNumber(artButton->image) << OBJ_TILE_SHIFT);
        }
    }
    DestructImageBuffer(&icon);
}
