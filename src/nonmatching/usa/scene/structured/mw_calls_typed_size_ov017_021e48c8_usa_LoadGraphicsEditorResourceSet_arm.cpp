typedef unsigned char u8;
struct Resource {
  void *data;
  int size;
};
extern "C" {
extern char target_022054d4[];
extern const char *target_0220313c[][3];
void target_0200136c(const char *), target_0200274c(void *),
    target_02089fc4(Resource *, void *);
void *target_02001304(const char *, int);
}

extern "C" void ov017_021e48c8_usa_LoadGraphicsEditorResourceSet(u8 *scene) {
  target_0200136c(target_022054d4);
  for (int i = 0; i < 3; ++i) {
    void **slot = (void **)(scene + i * 4 + 0x24f8);
    if (*slot) {
      target_0200274c(*slot);
      *slot = 0;
    }
    *slot = target_02001304(target_0220313c[*(int *)(scene + 0x1de34)][i], 0);
    target_02089fc4(((Resource *)(scene + 0x2504)) + i, *slot);
  }
}