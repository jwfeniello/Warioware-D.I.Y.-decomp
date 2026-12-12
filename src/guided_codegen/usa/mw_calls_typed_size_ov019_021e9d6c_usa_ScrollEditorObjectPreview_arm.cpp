/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollEditorObjectPreview ov019_021e9d6c_usa_ScrollEditorObjectPreview
#define InitPreviewDescriptor target_02016854
#define DrawEditorRegionPreviewBox target_022018bc
#define ApplyMicrogameObjectVelocity target_01ffd0e0
#define SubmitMicrogameObjectPosition target_01ffdcbc
#define StartEditorObjectMotionPreview target_021f908c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_020c94f4[];
void InitPreviewDescriptor(u8 *, u8 *, int, int), DrawEditorRegionPreviewBox(u8 *),
    target_01ffc2e4(u8 *, int), ApplyMicrogameObjectVelocity(u8 *, int),
    SubmitMicrogameObjectPosition(u8 *, int, int, int), StartEditorObjectMotionPreview(u8 *);
}
struct WidgetState {
  unsigned char pad : 3, active : 1, rest : 4;
};

extern "C" void ScrollEditorObjectPreview(u8 *editor,
                                                             u8 *widget) {
  *(int *)(target_020c94f4 + 476) =
      0 - (*(short *)(widget + 20) + *(short *)(widget + 56));
  *(int *)(target_020c94f4 + 480) =
      0 - (*(short *)(widget + 22) + *(short *)(widget + 58));
  *(int *)(target_020c94f4 + 500) =
      0 - (*(short *)(widget + 20) + *(short *)(widget + 56));
  *(int *)(target_020c94f4 + 504) =
      -24 - (*(short *)(widget + 22) + *(short *)(widget + 58));
  switch ((*(int *)(editor + 177968))) {
  case 9:
  case 22:
  case 45:
  case 51:
    InitPreviewDescriptor(editor + 0x2b990, editor + 0x2b8f8, 55, 1);
    DrawEditorRegionPreviewBox(editor);
    break;
  case 52:
    InitPreviewDescriptor(editor + 0x2b990, editor + 0x2b8f8, 39, 1);
    DrawEditorRegionPreviewBox(editor);
    break;
  }
  int mode = (*(int *)(editor + 177968));
  if (mode == 22)
    return;
  int index = (*(int *)(editor + 178024));
  u8 *item = editor + 0x5ed20 + index * 280;
  if (!((WidgetState *)(item + 32))->active || editor[0x2b83e])
    return;
  switch (mode) {
  case 45:
  case 9:
    if (*(int *)(item + 12) >= 0x3c000)
      StartEditorObjectMotionPreview(editor);
    break;
  case 51:
  case 52:
    target_01ffc2e4(editor + 0x2b99c, index);
    ApplyMicrogameObjectVelocity(editor + 0x2b99c, (*(int *)(editor + 178024)));
    SubmitMicrogameObjectPosition(editor + 0x2b99c, (*(int *)(editor + 178024)),
                    (*(int *)(editor + 178164)), 0);
    break;
  }
}
