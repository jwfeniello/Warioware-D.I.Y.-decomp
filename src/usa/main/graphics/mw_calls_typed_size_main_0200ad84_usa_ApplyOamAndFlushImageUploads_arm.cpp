/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyOamAndFlushImageUploads main_0200ad84_usa_ApplyOamAndFlushImageUploads
#define NNS_G2dLoadImage1DMapping target_02089710
#define NNS_G2dApplyOamManExToBaseModule target_02089364
#define NNS_G2dApplyOamManagerToHW target_02088df0
#define InitThreeSlotsInvalid target_020896ec
#define FreeHeapLocked target_0200274c
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned char u8;
/* An NNSG2dImageProxy, opaque. */
struct ImageProxy {
  int words[9];
};
extern "C" {
void NNS_G2dApplyOamManExToBaseModule(OamManagerEx *), NNS_G2dApplyOamManagerToHW(OamManager *),
    InitThreeSlotsInvalid(ImageProxy *),
    NNS_G2dLoadImage1DMapping(const CharFileData *, int, int, ImageProxy *), FreeHeapLocked(void *);
}

/* Run after the VBlank: copies both engines' OAM managers to the hardware
 * (the extended managers into their base managers first), then sends the
 * queued character files to OBJ VRAM (1D mappings only) and frees them. */
extern "C" void ApplyOamAndFlushImageUploads(OamSystem *system) {
  for (int i = 0; i < 2; i++) {
    NNS_G2dApplyOamManExToBaseModule(&system->managersEx[i]);
    NNS_G2dApplyOamManagerToHW(&system->managers[i]);
  }
  if (system->uploadCount) {
    ImageProxy proxy;
    InitThreeSlotsInvalid(&proxy);
    for (unsigned i = 0; i < system->uploadCount; i++) {
      /* The upload is reached both through a pointer to its fields made by
       * byte arithmetic and through uploads[i]; the retail code mixes the
       * two address forms. */
      OamSystem *shifted = (OamSystem *)((u8 *)system + i * sizeof(OamUpload));
      const CharFileData **data = &shifted->uploads[0].data;
      if ((*data)->mapping >= CHAR_MAPPING_1D_FIRST && (*data)->mapping <= CHAR_MAPPING_1D_LAST) {
        unsigned *target = &shifted->uploads[0].target;
        if (system->uploads[i].target & GRAPHICS_MAIN_ENGINE)
          NNS_G2dLoadImage1DMapping(*data, system->uploads[i].offset, IMAGE_VRAM_MAIN, &proxy);
        if (*target & GRAPHICS_SUB_ENGINE)
          NNS_G2dLoadImage1DMapping(*data, system->uploads[i].offset, IMAGE_VRAM_SUB, &proxy);
      }
      if (system->uploads[i].file) {
        FreeHeapLocked(system->uploads[i].file);
        system->uploads[i].file = 0;
      }
    }
    system->uploadCount = 0;
  }
}
