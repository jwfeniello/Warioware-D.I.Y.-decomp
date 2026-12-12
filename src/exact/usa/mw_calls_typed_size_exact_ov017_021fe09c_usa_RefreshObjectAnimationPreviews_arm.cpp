/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshObjectAnimationPreviews ov017_021fe09c_usa_RefreshObjectAnimationPreviews
#define GetObjectAnimationByte16 target_02031458
#define GetObjectAnimationByte target_02030fec
#define InitFramePreviewCanvas target_02035d60
#define DrawObjectFrameTilePreview target_021fe128
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern void *target_021cb850;
extern int target_021a2ba4;
int GetObjectAnimationByte16(void *, int, int), GetObjectAnimationByte(void *, int);
void InitFramePreviewCanvas(void *, int),
    DrawObjectFrameTilePreview(void *, void *, int, int, int);
}
struct Data { u8 b[40]; };
struct View { u8 b[0x170]; };
struct Scene { u8 pad[0x2500]; Data data[4]; u8 pad2[0xd370 - 0x2500 - 160]; View view[4]; };

extern "C" void RefreshObjectAnimationPreviews(Scene *scene) {
  int i; void **g = &target_021cb850; for (i = 0; i < 4; ++i) {
    if (GetObjectAnimationByte16(*g, target_021a2ba4, i)) {
      int size = GetObjectAnimationByte(*g, target_021a2ba4);
      InitFramePreviewCanvas(&scene->data[i], size);
      DrawObjectFrameTilePreview(&scene->view[i], &scene->data[i], target_021a2ba4, i, 0);
    }
  }
}
