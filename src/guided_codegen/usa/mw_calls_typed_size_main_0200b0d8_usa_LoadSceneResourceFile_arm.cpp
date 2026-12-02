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

extern "C" void main_0200b0d8_usa_LoadSceneResourceFile(Scene *scene, int id,
                                                        const char *path,
                                                        int mode,
                                                        u8 compressed) {
  void *file = target_02001304(path, 0);
  if (compressed) {
    void *unpacked = target_02002730(*(unsigned *)file >> 8, 0);
    target_02095860(file, unpacked);
    if (file)
      target_0200274c(file);
    file = unpacked;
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
