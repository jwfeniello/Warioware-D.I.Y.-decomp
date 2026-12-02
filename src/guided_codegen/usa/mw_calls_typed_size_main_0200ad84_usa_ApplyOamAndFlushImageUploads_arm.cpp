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
void target_02089364(OamManagerEx *), target_02088df0(OamManager *),
    target_020896ec(ImageProxy *),
    target_02089710(Image *, int, int, ImageProxy *), target_0200274c(void *);
}

extern "C" void main_0200ad84_usa_ApplyOamAndFlushImageUploads(Queue *q) {
  for (int i = 0; i < 2; i++) {
    target_02089364(&q->ext[i]);
    target_02088df0(&q->oam[i]);
  }
  if (q->count) {
    ImageProxy proxy;
    target_020896ec(&proxy);
    for (unsigned i = 0; i < q->count; i++) {
      Queue *b = (Queue *)((u8 *)q + i * 16);
      Image **image = &b->uploads[0].image;
      if ((*image)->mapping >= 16 && (*image)->mapping <= 0x200010) {
        unsigned *flags = &b->uploads[0].flags;
        if (q->uploads[i].flags & 16)
          target_02089710(*image, q->uploads[i].address, 1, &proxy);
        if (*flags & 32)
          target_02089710(*image, q->uploads[i].address, 2, &proxy);
      }
      if (q->uploads[i].file) {
        target_0200274c(q->uploads[i].file);
        *(void **)((u8 *)q + (i << 4) + 0x1ba8) = 0;
      }
    }
    q->count = 0;
  }
}
