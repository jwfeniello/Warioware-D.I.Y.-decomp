/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyOamAndFlushImageUploads main_0200ad84_usa_ApplyOamAndFlushImageUploads
#define NNS_G2dLoadImage1DMapping target_02089710
#define NNS_G2dApplyOamManExToBaseModule target_02089364
#define NNS_G2dApplyOamManagerToHW target_02088df0
#define InitThreeSlotsInvalid target_020896ec
#define FreeHeapLocked target_0200274c
/* NAMES END */
typedef unsigned char u8;
struct OamManager {
  u8 bytes[28];
};
struct OamManagerEx {
  u8 bytes[48];
};
struct Image {
  int pad[2], mapping;
};
struct Upload {
  unsigned flags;
  int address;
  void *file;
  Image *image;
};
struct Queue {
  OamManager oam[2];
  OamManagerEx ext[2];
  u8 pad[0x1ba0 - 152];
  Upload uploads[4];
  unsigned count;
};
struct ImageProxy {
  int words[9];
};
extern "C" {
void NNS_G2dApplyOamManExToBaseModule(OamManagerEx *), NNS_G2dApplyOamManagerToHW(OamManager *),
    InitThreeSlotsInvalid(ImageProxy *),
    NNS_G2dLoadImage1DMapping(Image *, int, int, ImageProxy *), FreeHeapLocked(void *);
}

extern "C" void ApplyOamAndFlushImageUploads(Queue *q) {
  for (int i = 0; i < 2; i++) {
    NNS_G2dApplyOamManExToBaseModule(&q->ext[i]);
    NNS_G2dApplyOamManagerToHW(&q->oam[i]);
  }
  if (q->count) {
    ImageProxy proxy;
    InitThreeSlotsInvalid(&proxy);
    for (unsigned i = 0; i < q->count; i++) {
      Queue *b = (Queue *)((u8 *)q + i * 16);
      Image **image = &b->uploads[0].image;
      if ((*image)->mapping >= 16 && (*image)->mapping <= 0x200010) {
        unsigned *flags = &b->uploads[0].flags;
        if (q->uploads[i].flags & 16)
          NNS_G2dLoadImage1DMapping(*image, q->uploads[i].address, 1, &proxy);
        if (*flags & 32)
          NNS_G2dLoadImage1DMapping(*image, q->uploads[i].address, 2, &proxy);
      }
      if (q->uploads[i].file) {
        FreeHeapLocked(q->uploads[i].file);
        *(void **)((u8 *)q + (i << 4) + 0x1ba8) = 0;
      }
    }
    q->count = 0;
  }
}
