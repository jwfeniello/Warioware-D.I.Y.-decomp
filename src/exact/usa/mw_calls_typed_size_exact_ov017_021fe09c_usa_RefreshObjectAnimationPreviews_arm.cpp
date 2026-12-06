typedef unsigned char u8;
extern "C" {
extern void *target_021cb850;
extern int target_021a2ba4;
int target_02031458(void *, int, int), target_02030fec(void *, int);
void target_02035d60(void *, int),
    target_021fe128(void *, void *, int, int, int);
}
struct Data { u8 b[40]; };
struct View { u8 b[0x170]; };
struct Scene { u8 pad[0x2500]; Data data[4]; u8 pad2[0xd370 - 0x2500 - 160]; View view[4]; };

extern "C" void ov017_021fe09c_usa_RefreshObjectAnimationPreviews(Scene *scene) {
  int i; void **g = &target_021cb850; for (i = 0; i < 4; ++i) {
    if (target_02031458(*g, target_021a2ba4, i)) {
      int size = target_02030fec(*g, target_021a2ba4);
      target_02035d60(&scene->data[i], size);
      target_021fe128(&scene->view[i], &scene->data[i], target_021a2ba4, i, 0);
    }
  }
}
