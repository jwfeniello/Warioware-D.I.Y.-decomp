/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructPaletteBuffers main_02008034_usa_call
#define DeleteImageBuffer main_02008058_usa_call
#define DestructImageBufferB main_02008094_usa_call
#define ConstructEmptyObject_021a0ac0 main_0200814c_usa_call
#define DoNothing_02008150 main_02008150_usa_call
#define LoadCharacterGraphicsMemory main_02008a28_usa_call
#define ConstructTilemap main_02008c18_usa_body
#define DestructTilemap main_02008c44_usa_call
#define DeleteTilemap main_02008c78_usa_call
#define ReleaseTilemapCells main_02008dec_usa_call
#define CopyWholeTilemap main_02008fac_usa_call
#define CopyTilemapCellRange main_02008fc8_usa_call
#define GetTilemapCellAddressByIndex main_020094d4_usa_body
#define UploadBgLayers main_02009c10_usa_call
#define DestructBgLayers main_02009e10_usa_call
#define DestructSpriteImage main_02009ec8_usa_call
#define GetSpriteImageCell main_02009ee8_usa_call
#define DrawSpriteImage main_02009f0c_usa_call
#define InitSpriteImageAnimation main_0200a9fc_usa_call
#define SetSpriteAnimationIfChanged main_0200aa6c_usa_call
#define ConstructOamSystem main_0200ac5c_usa_call
#define CopyOamUpload main_0200b19c_usa
#define LoadCellBankFile main_0200b288_usa_call
#define LoadCellBankFromMemory main_0200b2f4_usa_call
#define UploadTilemapCells target_02009498
#define FreeHeapLocked target_0200274c
#define DrawSpriteImageOnScreen target_02009fbc
#define AllocWithFlags target_02002730
#define gTilemapVtable target_020bffec
#define MI_UncompressLZ8 target_02095860
#define gCanvasSurfaceVtable target_020bffcc
#define OperatorDelete_02002878 target_02002878
#define __cxa_vec_cleanup target_020b6020
#define MIi_CpuCopyFast target_020955c4
#define CopyTilemapCells target_02008f1c
#define NNS_G2dGetUnpackedCellBank target_020883bc
#define LoadFile target_02001304
#define DestructPalette target_0200794c
#define UploadSpriteTilesToVram target_020087c8
#define SetSpriteAnimationIndex target_0200aa2c
#define NNS_G2dGetAnimSequenceByIdx target_02088374
#define NNS_G2dGetCellDataByIdx target_020883f8
#define NNS_G2dInitCellAnimation target_02089ac8
#define NNS_G2dGetUnpackedCharacterData target_020884bc
#define G2_GetBG0ScrPtr target_02090f3c
#define G2_GetBG1ScrPtr target_02090f90
#define G2_GetBG2ScrPtr target_02090fe4
#define G2_GetBG3ScrPtr target_020910dc
#define G2S_GetBG0ScrPtr target_02090f70
#define G2S_GetBG1ScrPtr target_02090fc4
#define G2S_GetBG2ScrPtr target_02091068
#define G2S_GetBG3ScrPtr target_02091160
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned int u32;
typedef unsigned short u16;

#define PALETTE_BUFFERS 7                  /* gPalettes and the three buffers after it */
#define BG_LAYERS 8                        /* BG0-BG3 of both engines */

extern int gCanvasSurfaceVtable;                /* vtable of CanvasSurface */
extern int gTilemapVtable;                /* vtable of Tilemap */

u32 *LoadFile(const char *path, int flags);
u32 *AllocWithFlags(unsigned int size, int flags);
void FreeHeapLocked(void *block);
void OperatorDelete_02002878(void *object);
void __cxa_vec_cleanup(void *array, int count, int size, void (*destruct)(void *));
void DestructPalette(void *palette);
void MIi_CpuCopyFast(const void *source, void *destination, unsigned int size);
void MI_UncompressLZ8(const void *source, void *destination);
void UploadSpriteTilesToVram(int target, void *source, int offset, unsigned int size, void *extra);
void CopyTilemapCells(Tilemap *map, int offset, void *source, int sourceOffset, unsigned int size);
void UploadTilemapCells(Tilemap *map, void *screen);
void DrawSpriteImageOnScreen(SpriteImage *image, int engine, int yOffset);
void SetSpriteAnimationIndex(SpriteImage *image, int sequence);
const void *NNS_G2dGetAnimSequenceByIdx(const void *animations, unsigned int index); /* a sequence of an animation bank */
const void *NNS_G2dGetCellDataByIdx(const void *cells, unsigned short cell);
void NNS_G2dInitCellAnimation(void *animation, const void *sequence, const void *cells);
void NNS_G2dGetUnpackedCellBank(void *file, const void **cells);
void NNS_G2dGetUnpackedCharacterData(void *file, CharFileData **data);
void *G2_GetBG0ScrPtr(void);
void *G2_GetBG1ScrPtr(void);
void *G2_GetBG2ScrPtr(void);
void *G2_GetBG3ScrPtr(void);
void *G2S_GetBG0ScrPtr(void);
void *G2S_GetBG1ScrPtr(void);
void *G2S_GetBG2ScrPtr(void);
void *G2S_GetBG3ScrPtr(void);

/* An LZ file starts with a word whose upper 24 bits are the unpacked size;
 * the third word of an unpacked Nitro file is its own size. */
#define UNPACKED_SIZE(file) (*(u32 *)(file) >> 8)
#define NITRO_FILE_SIZE(file) (((u32 *)(file))[2])

/* Destroys the game's palette buffers at exit (registered with gPalettes). */
void *DestructPaletteBuffers(void *palettes) {
    __cxa_vec_cleanup(palettes, PALETTE_BUFFERS, sizeof(PaletteBuffer), DestructPalette);
    return palettes;
}

/* CanvasSurface's deleting destructor: frees the pixels, then the object. */
CanvasSurface *DeleteImageBuffer(CanvasSurface *surface) {
    surface->vtable = &gCanvasSurfaceVtable;
    if (surface->pixels != 0) {
        FreeHeapLocked(surface->pixels);
        surface->pixels = 0;
    }
    OperatorDelete_02002878(surface);
    return surface;
}

/* CanvasSurface's destructor, a copy of DestructImageBuffer (itcm). */
CanvasSurface *DestructImageBufferB(CanvasSurface *surface) {
    surface->vtable = &gCanvasSurfaceVtable;
    if (surface->pixels != 0) {
        FreeHeapLocked(surface->pixels);
        surface->pixels = 0;
    }
    return surface;
}

/* Empty. The first is the constructor of the static object gEmptyObject,
 * which has no state; nothing calls the second. */
void ConstructEmptyObject_021a0ac0(void) {
}

void DoNothing_02008150(void) {
}

/* Queues the characters of an NCGR file that is already in memory for byte
 * `offset` of the character base of each BG or OBJ target in `target`. The
 * file is first unpacked (or copied) to a heap block, which the queue frees
 * after the copy. */
void LoadCharacterGraphicsMemory(int target, void *file, int offset, int compressed) {
    u32 *loaded;
    CharFileData *data;

    if (compressed != 0) {
        loaded = AllocWithFlags(UNPACKED_SIZE(file), 0);
        MI_UncompressLZ8(file, loaded);
    } else {
        u32 size = NITRO_FILE_SIZE(file);
        loaded = AllocWithFlags(size, 0);
        MIi_CpuCopyFast(file, loaded, size);
    }
    data = 0;
    NNS_G2dGetUnpackedCharacterData(loaded, &data);
    UploadSpriteTilesToVram(target, data->pixels, offset, data->size, loaded);
}

/* Tilemap's constructor: no cells yet, text format, not shown. */
void ConstructTilemap(Tilemap *map) {
    map->unknown0 = (int)&gTilemapVtable;
    map->cells = 0;
    map->size = 0;
    map->width = 0;
    map->height = 0;
    map->format = TILEMAP_TEXT;
    map->visible = 0;
}

/* Tilemap's destructor: frees the cells. */
Tilemap *DestructTilemap(Tilemap *map) {
    map->unknown0 = (int)&gTilemapVtable;
    if (map->cells != 0) {
        FreeHeapLocked(map->cells);
        map->cells = 0;
    }
    return map;
}

/* Tilemap's deleting destructor. */
Tilemap *DeleteTilemap(Tilemap *map) {
    map->unknown0 = (int)&gTilemapVtable;
    if (map->cells != 0) {
        FreeHeapLocked(map->cells);
        map->cells = 0;
    }
    OperatorDelete_02002878(map);
    return map;
}

/* Frees a tilemap's cells and sets its sizes to 0; `format` and `visible`
 * stay. Returns 0. */
int ReleaseTilemapCells(Tilemap *map) {
    if (map->cells != 0) {
        FreeHeapLocked(map->cells);
        map->cells = 0;
    }
    map->size = 0;
    map->width = 0;
    map->height = 0;
    return 0;
}

/* Copies all the cells of `source` into `map`, from byte `offset` on. */
void CopyWholeTilemap(Tilemap *map, int offset, Tilemap *source) {
    CopyTilemapCells(map, offset, source->cells, 0, source->size);
}

/* Copies `size` bytes of cells of `source`, from byte `sourceOffset`, into
 * `map` at byte `offset`. */
void CopyTilemapCellRange(Tilemap *map, int offset, Tilemap *source, int sourceOffset, int size) {
    CopyTilemapCells(map, offset, source->cells, sourceOffset, size);
}

/* The address of the map's cell number `index`, counted through its memory
 * and not by row and column (GetTilemapCellAddress). */
void *GetTilemapCellAddressByIndex(Tilemap *map, int index) {
    return (unsigned char *)map->cells + index * TILEMAP_CELL_BYTES(map);
}

/* Copies every visible BG layer to the screen memory of its BG, main engine
 * first. RunSceneLoop does this once a frame. */
void UploadBgLayers(Tilemap *layers) {
    UploadTilemapCells(&layers[0], G2_GetBG0ScrPtr());
    UploadTilemapCells(&layers[1], G2_GetBG1ScrPtr());
    UploadTilemapCells(&layers[2], G2_GetBG2ScrPtr());
    UploadTilemapCells(&layers[3], G2_GetBG3ScrPtr());
    UploadTilemapCells(&layers[4], G2S_GetBG0ScrPtr());
    UploadTilemapCells(&layers[5], G2S_GetBG1ScrPtr());
    UploadTilemapCells(&layers[6], G2S_GetBG2ScrPtr());
    UploadTilemapCells(&layers[7], G2S_GetBG3ScrPtr());
}

/* Destroys the BG layers at exit (registered with gBgLayers). */
Tilemap *DestructBgLayers(Tilemap *layers) {
    extern void target_02008c44(void *);   /* DestructTilemap above, as a destructor */

    __cxa_vec_cleanup(layers, BG_LAYERS, sizeof(Tilemap), target_02008c44);
    return layers;
}

/* The sprite image's destructor: an image owns nothing. */
void DestructSpriteImage(void) {
}

/* The cell an image shows now: the current one of its animation, or number
 * `cell` of the cell bank when it has none. */
const void *GetSpriteImageCell(SpriteImage *image) {
    if (image->animations != 0) {
        return image->currentCell;
    }
    return NNS_G2dGetCellDataByIdx(image->cells, image->cell);
}

/* Draws an image on the screens of `target`. With both engines it is one
 * picture over the two screens: the screen below draws it 192 pixels plus
 * `screenGap` higher, so that it goes on where the upper one ends. Which
 * engine drives the upper screen comes from POWCNT1. */
void DrawSpriteImage(SpriteImage *image, char target) {
    switch (target & GRAPHICS_ENGINE_MASK) {
    case GRAPHICS_MAIN_ENGINE:
        DrawSpriteImageOnScreen(image, GRAPHICS_MAIN_ENGINE, 0);
        break;
    case GRAPHICS_SUB_ENGINE:
        DrawSpriteImageOnScreen(image, GRAPHICS_SUB_ENGINE, 0);
        break;
    case GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE:
        if ((*(u16 *)REG_POWCNT1 & POWCNT1_DISPLAY_SWAP) >> 15 == 1) {
            DrawSpriteImageOnScreen(image, GRAPHICS_MAIN_ENGINE, 0);
            DrawSpriteImageOnScreen(image, GRAPHICS_SUB_ENGINE, -192 - image->screenGap);
        } else {
            DrawSpriteImageOnScreen(image, GRAPHICS_SUB_ENGINE, 0);
            DrawSpriteImageOnScreen(image, GRAPHICS_MAIN_ENGINE, -192 - image->screenGap);
        }
        break;
    }
}

/* Sets up an image's cell animation with the first sequence of its bank,
 * once `cells` and `animations` are set; nothing without a bank. */
void InitSpriteImageAnimation(SpriteImage *image) {
    if (image->animations != 0) {
        NNS_G2dInitCellAnimation(image->animation, NNS_G2dGetAnimSequenceByIdx(image->animations, 0), image->cells);
    }
}

/* Starts animation `sequence` unless the image is already playing it. */
void SetSpriteAnimationIfChanged(SpriteImage *image, int sequence) {
    if (sequence != image->sequence) {
        SetSpriteAnimationIndex(image, sequence);
    }
}

/* The constructor of gOamSystem, which InitOamSystem sets up later. */
void ConstructOamSystem(void) {
}

/* Copies one queued character upload (OamSystem.uploads). */
void CopyOamUpload(OamUpload *to, const OamUpload *from) {
    to->target = from->target;
    to->offset = from->offset;
    to->file = from->file;
    to->data = from->data;
}

/* Loads an NCER file (LZ-compressed when `compressed` is set), stores its
 * cell bank in *cells and returns the file's heap block, which the caller
 * frees when the sprites are gone. */
void *LoadCellBankFile(const void **cells, const char *path, int compressed) {
    u32 *file = LoadFile(path, 0);

    if (compressed != 0) {
        u32 *unpacked = AllocWithFlags(UNPACKED_SIZE(file), 0);
        MI_UncompressLZ8(file, unpacked);
        if (file != 0) {
            FreeHeapLocked(file);
        }
        file = unpacked;
    }
    NNS_G2dGetUnpackedCellBank(file, cells);
    return file;
}

/* The same for an NCER file that is already in memory: works on a copy of
 * it, which it returns. */
void *LoadCellBankFromMemory(const void **cells, void *file, int compressed) {
    u32 *loaded;

    if (compressed != 0) {
        loaded = AllocWithFlags(UNPACKED_SIZE(file), 0);
        MI_UncompressLZ8(file, loaded);
    } else {
        u32 size = NITRO_FILE_SIZE(file);
        loaded = AllocWithFlags(size, 0);
        MIi_CpuCopyFast(file, loaded, size);
    }
    NNS_G2dGetUnpackedCellBank(loaded, cells);
    return loaded;
}
