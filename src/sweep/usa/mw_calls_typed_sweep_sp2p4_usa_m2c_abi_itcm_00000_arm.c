/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadCanvasCharFileWithFormat itcm_01ff8540_usa_m2c_abi_sweep_sp2p4_natural
#define LoadCanvasCharFile itcm_01ff863c_usa_m2c_abi_sweep_sp2p4_natural
#define FreeHeapLocked target_0200274c
#define RegisterGraphicsResourceData target_02095860
#define LoadFile target_02001304
#define AllocWithFlags target_02002730
#define InitCanvasSurface target_01ff82f0
#define CopyClampedBufferRange target_01ff8488
#define FindBlockCHARAndInit target_020884bc
#define FindBlockCHARAndInitAlt target_02088508
/* NAMES END */
#include "wwdiy/canvas.h"

/* NitroSystem character data (NNSG2dCharacterData), found in a loaded NCGR
 * file by the FindBlockCHAR routines. */
typedef struct CharacterData {
    unsigned short heightTiles;   /* 0x00 */
    unsigned short widthTiles;    /* 0x02 */
    int pixelFormat;              /* 0x04 CHAR_FORMAT_4BPP or CHAR_FORMAT_8BPP */
    int mappingType;
    int characterFormat;
    int size;                     /* 0x10 bytes of pixel data */
    int pixels;                   /* 0x14 address of the pixel data */
} CharacterData;
CANVAS_FIELD(CharacterData, size, 0x10);

void FreeHeapLocked(unsigned int *block);
void FindBlockCHARAndInit(unsigned int *file, CharacterData **data);
void FindBlockCHARAndInitAlt(unsigned int *file, CharacterData **data);
void RegisterGraphicsResourceData(unsigned int *compressed, unsigned int *dest);
unsigned int *LoadFile(const char *path, int flags);
unsigned int *AllocWithFlags(unsigned int size, int flags);
void InitCanvasSurface(CanvasSurface *surface, int widthTiles, unsigned int heightTiles);
void CopyClampedBufferRange(CanvasSurface *surface, int offset, int source, int sourceOffset, int size);

/* Loads a character (NCGR) file into the surface at byte `offset`, taking the
 * surface format from the file and, if the surface has no pixels yet, its
 * size in tiles. A compressed file is first unpacked into a new block (the
 * first word holds the unpacked size above bit 8). Returns the byte count of
 * the character data. */
int LoadCanvasCharFileWithFormat(CanvasSurface *surface, const char *path, int offset, int compressed) {
    CharacterData *data;
    int pixelFormat;
    unsigned int *unpacked;
    unsigned int *file;

    data = 0;
    file = LoadFile(path, 0);
    if (compressed != 0) {
        unpacked = AllocWithFlags((unsigned int) *file >> 8, 0);
        RegisterGraphicsResourceData(file, unpacked);
        if (file != 0) {
            FreeHeapLocked(file);
        }
        file = unpacked;
    }
    FindBlockCHARAndInitAlt(file, &data);
    pixelFormat = data->pixelFormat;
    switch (pixelFormat) {
    case CHAR_FORMAT_8BPP:
        surface->format = CANVAS_8BPP;
        break;
    case CHAR_FORMAT_4BPP:
        surface->format = CANVAS_4BPP;
        break;
    }
    if (surface->pixels == 0) {
        InitCanvasSurface(surface, data->widthTiles, data->heightTiles);
    }
    CopyClampedBufferRange(surface, offset, data->pixels, 0, data->size);
    if (file != 0) {
        FreeHeapLocked(file);
    }
    return data->size;
}

/* Loads a 4-bit character (NCGR) file into the surface at byte `offset`. A
 * surface without pixels is first made 32 tiles wide and tall enough for the
 * data (1024 bytes per row of tiles). Returns the byte count of the
 * character data. */
int LoadCanvasCharFile(CanvasSurface *surface, const char *path, int offset, int compressed) {
    CharacterData *data;
    unsigned int *unpacked;
    unsigned int *file;

    data = 0;
    file = LoadFile(path, 0);
    if (compressed != 0) {
        unpacked = AllocWithFlags((unsigned int) *file >> 8, 0);
        RegisterGraphicsResourceData(file, unpacked);
        if (file != 0) {
            FreeHeapLocked(file);
        }
        file = unpacked;
    }
    FindBlockCHARAndInit(file, &data);
    surface->format = CANVAS_4BPP;
    if (surface->pixels == 0) {
        InitCanvasSurface(surface, 32, (unsigned int) (data->size + 0x3FF) >> 10);
    }
    CopyClampedBufferRange(surface, offset, data->pixels, 0, data->size);
    if (file != 0) {
        FreeHeapLocked(file);
    }
    return data->size;
}
