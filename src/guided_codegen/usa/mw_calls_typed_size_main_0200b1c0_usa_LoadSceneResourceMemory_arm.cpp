typedef unsigned char u8;
struct Entry {
  int id, mode;
  void *file;
  void *data;
};
struct Scene {
  u8 header[0x1ba0];
  Entry entries[4];
  unsigned count;
};
extern "C" {
void *target_02001304(const char *, int), *target_02002730(unsigned, int);
void target_0200274c(void *), target_02095860(const void *, void *),
    target_020955c4(const void *, void *, unsigned),
    target_020884bc(void *, void **), target_0200b19c(Entry *, const Entry *);
}

extern "C" void main_0200b1c0_usa_LoadSceneResourceMemory(
    Scene *scene, int id, const unsigned *source, int mode, u8 compressed) {
  void *file;
  if (compressed) {
    file = target_02002730(*source >> 8, 0);
    target_02095860(source, file);
  } else {
    unsigned n = source[2];
    file = target_02002730(n, 0);
    target_020955c4(source, file, n);
  }
  void *data = 0;
  target_020884bc(file, &data);
  if (scene->count < 4) {
    Entry entry;
    entry.id = id;
    entry.mode = mode;
    entry.file = file;
    entry.data = data;
    target_0200b19c(&scene->entries[scene->count++], &entry);
  }
}
