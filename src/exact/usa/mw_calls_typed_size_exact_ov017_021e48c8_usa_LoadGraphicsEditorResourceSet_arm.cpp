/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadGraphicsEditorResourceSet ov017_021e48c8_usa_LoadGraphicsEditorResourceSet
#define LoadTwoResources target_0200136c
#define FreeHeapLocked target_0200274c
#define NNS_G2dFontInitAuto target_02089fc4
#define LoadFile target_02001304
/* NAMES END */
typedef unsigned char u8;
struct Resource {
  void *data;
  int size;
};
extern "C" {
extern char target_022054d4[];
extern const char *target_0220313c[][3];
void LoadTwoResources(const char *), FreeHeapLocked(void *),
    NNS_G2dFontInitAuto(Resource *, void *);
void *LoadFile(const char *, int);
}

struct Scene{u8 pad[0x24f8];void*slots[3];Resource res[3];u8 pad2[0x1de34-0x2504-24];int set;};
extern "C" void LoadGraphicsEditorResourceSet(Scene *scene) {
  LoadTwoResources(target_022054d4);
  for (int i = 0; i < 3; ++i) {
    if (scene->slots[i]) {
      FreeHeapLocked(scene->slots[i]);
      scene->slots[i] = 0;
    }
    scene->slots[i] = LoadFile(target_0220313c[scene->set][i], 0);
    NNS_G2dFontInitAuto(&scene->res[i], scene->slots[i]);
  }
}
