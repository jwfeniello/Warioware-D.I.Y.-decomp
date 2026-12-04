typedef unsigned char u8;
struct Widget {
  u8 data[368];
};
struct Image {
  u8 data[40];
};
extern "C" {
int target_0200aa84(u8 *);
void target_01ff89bc(u8 *, int, int, u8), target_01ff87cc(u8 *, int, int);
u8 target_01ff8a38(u8 *, int, int);
}

template <class A0, class A1, class A2, class A3>
inline void uploadPreviewTile(const A0 &v0, const A1 &v1, const A2 &v2,
                                const A3 &v3) {
  target_01ff89bc(v0, v1, v2, v3);
}

extern "C" void ov018_021def24_usa_UploadDrumPreviewTiles(u8 *s) {
  {
    int drum = 0;
    if (drum < 14) {
      do {
        unsigned short tile =
            target_0200aa84(((Widget *)(s + 0x3eb0))[28 + drum].data + 200);
        u8 *image = ((Image *)(s + 0x150))[drum].data;
        for (int y = 0; y < 16; ++y)
          for (int x = 0; x < 16; ++x) {
            u8 *song = *(u8 **)(s + 0x8268);
            int pattern = *(int *)(s + 0x826c);
            uploadPreviewTile(
                image, x, y,
                target_01ff8a38(s + 0x128, x + drum * 16,
                                y + song[pattern * 276 + 0x115] * 16));
          }
        target_01ff87cc(image, 24, tile << 7);
        ++drum;
      } while (drum < 14);
    }
  }
}