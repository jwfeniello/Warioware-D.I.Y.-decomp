#include "wwdiy/widget.h"
#include "wwdiy/decls/main_lib_nitro.h"
#include "wwdiy/decls/main_system.h"
typedef unsigned int u32;

void NNS_G2dGetUnpackedCharacterData();
void NNS_G2dInitImageProxy();
void NNS_G2dLoadImage1DMapping();
u32 *LoadFile();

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
