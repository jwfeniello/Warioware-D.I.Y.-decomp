/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSceneResourceMemory main_0200b1c0_usa_LoadSceneResourceMemory
#define AllocWithFlags target_02002730
#define RegisterGraphicsResourceData target_02095860
#define MemCopy32 target_020955c4
#define FindBlockCHARAndInit target_020884bc
#define CopyWordQuad target_0200b19c
#define LoadFile target_02001304
#define FreeHeapLocked target_0200274c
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

extern "C" void LoadSceneResourceMemory(
    Scene *scene, int id, const unsigned *source, int mode, u8 compressed) {
  void *file;
  if (compressed) {
    file = AllocWithFlags(*source >> 8, 0);
    RegisterGraphicsResourceData(source, file);
  } else {
    unsigned n = source[2];
    file = AllocWithFlags(n, 0);
    MemCopy32(source, file, n);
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
