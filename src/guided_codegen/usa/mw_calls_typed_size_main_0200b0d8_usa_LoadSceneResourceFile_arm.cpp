/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSceneResourceFile main_0200b0d8_usa_LoadSceneResourceFile
#define LoadFile target_02001304
#define AllocWithFlags target_02002730
#define FreeHeapLocked target_0200274c
#define RegisterGraphicsResourceData target_02095860
#define FindBlockCHARAndInit target_020884bc
#define CopyWordQuad target_0200b19c
#define MemCopy32 target_020955c4
/* NAMES END */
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
void *LoadFile(const char *, int), *AllocWithFlags(unsigned, int);
void FreeHeapLocked(void *), RegisterGraphicsResourceData(const void *, void *),
    MemCopy32(const void *, void *, unsigned),
    FindBlockCHARAndInit(void *, void **), CopyWordQuad(Entry *, const Entry *);
}

extern "C" void LoadSceneResourceFile(Scene *scene, int id,
                                                        const char *path,
                                                        int mode,
                                                        u8 compressed) {
  void *file = LoadFile(path, 0);
  if (compressed) {
    void *unpacked = AllocWithFlags(*(unsigned *)file >> 8, 0);
    RegisterGraphicsResourceData(file, unpacked);
    if (file)
      FreeHeapLocked(file);
    file = unpacked;
  }
  void *data = 0;
  FindBlockCHARAndInit(file, &data);
  if (scene->count < 4) {
    Entry entry;
    entry.id = id;
    entry.mode = mode;
    entry.file = file;
    entry.data = data;
    CopyWordQuad(&scene->entries[scene->count++], &entry);
  }
}
