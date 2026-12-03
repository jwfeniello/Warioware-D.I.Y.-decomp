typedef unsigned char u8;
extern "C" {
extern int target_021a2c48;
extern u8 target_02207820[];
void target_021e68f0(void *, void *), target_021eadfc(void *),
    target_0200d814(void *),
    target_0200d75c(void *, unsigned short, int, int, int, int);
}
struct Pair {
  int x, y;
};
struct Flags {
  unsigned char active : 1;
  unsigned char unused : 7;
};

extern "C" void ov018_021e01e4_usa_StartPanelScrollTracks(u8 *scene) {
  u8 *first;
  u8 *second;
  u8 *third;
  short distance;
  if (((Flags *)(scene + 0x4b98))->active == 0) {
    target_021e68f0(scene, 0);
    if (target_021a2c48 != 4) {
      Pair pos = *(Pair *)(target_02207820 + 0x280);
      pos.y -= 112;
      *(int *)(scene + 0x4bc8) = pos.x;
      *(int *)(scene + 0x4bcc) = pos.y;
    }
  } else if (target_021a2c48 != 4) {
    first = scene + 0x4B6C;
    second = scene + 0x4E4C;
    third = scene + 0x4CDC;
    distance = 0x46 - ((*(int *)(scene + 0x2B774)) * 0xD);
    target_0200d814(first + 0x24);
    target_0200d814(second + 0x24);
    target_0200d814(third + 0x24);
    target_0200d75c((first + 0x24), 0U, -1, 0, 0, 4);
    target_0200d75c((first + 0x24), 8U, -1, 0, (int)distance, 0);
    target_0200d75c((second + 0x24), 0U, -1, 0, 0, 4);
    target_0200d75c((second + 0x24), 8U, -1, 0, (int)distance, 0);
    target_0200d75c((third + 0x24), 0U, -1, 0, 0, 4);
    target_0200d75c((third + 0x24), 8U, -1, 0, (int)distance, 0);
    (*(u8 *)(first + 0x2C)) = (u8)(((*(u8 *)(first + 0x2C)) & ~1) | 1);
    (*(u8 *)(second + 0x2C)) = (u8)(((*(u8 *)(second + 0x2C)) & ~1) | 1);
    (*(u8 *)(third + 0x2C)) = (u8)(((*(u8 *)(third + 0x2C)) & ~1) | 1);
    target_021eadfc(scene);
  }
}
