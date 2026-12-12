/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenBoundedSceneEditor ov015_021e0330_usa_OpenBoundedSceneEditor
#define gGraphicsEditTarget target_021a2c94
#define gGraphicsPartX target_021a2bc4
#define gGraphicsPartY target_021a2b8c
#define gGraphicsPartWidth target_021a2c84
#define gGraphicsPartHeight target_021a2bc0
#define gGraphicsEditObject target_021a2bcc
#define gGraphicsEditAnimation target_021a2c8c
#define gGraphicsEditFrame target_021a2c88
#define GetBoundedSceneEditorEntry target_021e1a48
#define RequestSceneMode target_02002298
#define CopyObjectFrameTileRegion target_0202cfec
#define ClearSceneFlagIfAllowed target_0202ed64
#define GetBuiltinGameBPath target_0202d284
#define IsSceneRecordSlotFree target_02030b08
/* NAMES END */
typedef unsigned char u8;
struct Bounds {
  int id, palette, layer;
  short left, top, right, bottom;
};
extern "C" {
extern int gGraphicsEditTarget, gGraphicsPartX, gGraphicsPartY, gGraphicsPartWidth,
    gGraphicsPartHeight, gGraphicsEditObject, gGraphicsEditAnimation, gGraphicsEditFrame,
    target_021a2bbc, target_020c0b68, target_020c0b6c;
extern u8 target_021a2b63, *target_021cb850;
Bounds *GetBoundedSceneEditorEntry(u8 *);
void RequestSceneMode(void *, int),
    CopyObjectFrameTileRegion(u8 *, int, int, int, int, int, int, int),
    ClearSceneFlagIfAllowed(u8 *, int);
int GetBuiltinGameBPath(int, int), IsSceneRecordSlotFree(u8 *, int);
}

extern "C" void OpenBoundedSceneEditor(u8 *s) {
  RequestSceneMode(*(void **)(s + 16), 11);
  Bounds *p = GetBoundedSceneEditorEntry(s);
  if (p->id >= 0)
    gGraphicsEditTarget = 4;
  else
    gGraphicsEditTarget = 3;
  gGraphicsPartX = p->left / 8;
  gGraphicsPartY = p->top / 8;
  gGraphicsPartWidth = p->right / 8;
  gGraphicsPartHeight = p->bottom / 8;
  target_021a2b63 = 0;
  gGraphicsEditObject = p->id;
  gGraphicsEditAnimation = p->palette;
  gGraphicsEditFrame = p->layer;
  target_021a2bbc = target_020c0b68 + (*(int *)(s + 0x21aa0) * 5 + 0x340006);
  target_020c0b6c = GetBuiltinGameBPath(0, *(int *)(s + 0x21aa0));
  u8 **owner = &target_021cb850;
  bool missing = IsSceneRecordSlotFree(*owner, target_020c0b68) == 0;
  if (missing) {
    CopyObjectFrameTileRegion(*owner, p->id, p->palette, p->layer, p->left,
                    p->top, p->right, p->bottom);
    ClearSceneFlagIfAllowed(*owner, target_020c0b68);
  }
}
