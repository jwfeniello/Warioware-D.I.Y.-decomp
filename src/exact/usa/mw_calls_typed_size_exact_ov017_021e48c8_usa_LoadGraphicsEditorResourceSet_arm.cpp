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

struct Scene{u8 pad[0x24f8];void*slots[3];Resource res[3];u8 pad2[0x1de34-0x2504-24];int set;};
extern "C" void ov017_021e48c8_usa_LoadGraphicsEditorResourceSet(Scene *scene) {
  target_0200136c(target_022054d4);
  for (int i = 0; i < 3; ++i) {
    if (scene->slots[i]) {
      target_0200274c(scene->slots[i]);
      scene->slots[i] = 0;
    }
    scene->slots[i] = target_02001304(target_0220313c[scene->set][i], 0);
    target_02089fc4(&scene->res[i], scene->slots[i]);
  }
}
