/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadObjCharFile main_0200aff0_usa_lines
#define FreeHeapLocked target_0200274c
#define NNS_G2dLoadImage1DMapping target_02089710
#define NNS_G2dGetUnpackedCharacterData target_020884bc
#define NNS_G2dInitImageProxy target_020896ec
#define MI_UncompressLZ8 target_02095860
#define LoadFile target_02001304
#define AllocWithFlags target_02002730
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned int u32;

void FreeHeapLocked();
void NNS_G2dGetUnpackedCharacterData();
void NNS_G2dInitImageProxy();
void NNS_G2dLoadImage1DMapping();
void MI_UncompressLZ8();
u32 *LoadFile();
u32 *AllocWithFlags();

/* Loads an NCGR file (LZ-compressed when `compressed` is set) and sends
 * its characters to byte `offset` of OBJ VRAM of each engine in `target`
 * at once (1D mappings only), then frees the file. The queued form is
 * LoadSceneResourceFile. */
void LoadObjCharFile(int target, const char *path, int offset, int compressed) {
    /* An NNSG2dImageProxy. */
    struct { unsigned char bytes[36]; } proxy;
    CharFileData *data;
    u32 *file;
    int mapping;
    u32 *unpacked;

    file = LoadFile(path, 0);
    if (compressed != 0) {
        /* The LZ header's upper 24 bits are the unpacked size. */
        unpacked = AllocWithFlags(*file >> 8, 0);
        MI_UncompressLZ8(file, unpacked);
        if (file != 0) {
            FreeHeapLocked(file);
        }
        file = unpacked;
    }
    data = 0;
    NNS_G2dGetUnpackedCharacterData(file, &data);
    NNS_G2dInitImageProxy(&proxy);
    mapping = data->mapping;
    if ((mapping >= CHAR_MAPPING_1D_FIRST) && (mapping <= CHAR_MAPPING_1D_LAST)) {
        if (target & GRAPHICS_MAIN_ENGINE) {
            NNS_G2dLoadImage1DMapping(data, offset, IMAGE_VRAM_MAIN, &proxy);
        }
        if (target & GRAPHICS_SUB_ENGINE) {
            NNS_G2dLoadImage1DMapping(data, offset, IMAGE_VRAM_SUB, &proxy);
        }
    }
    if (file != 0) {
        FreeHeapLocked(file);
    }
}
