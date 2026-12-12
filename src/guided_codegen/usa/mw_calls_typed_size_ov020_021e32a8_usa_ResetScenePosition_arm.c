/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetScenePosition ov020_021e32a8_usa_ResetScenePosition
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
typedef struct {
  int x, y;
} Point;
typedef struct {
  Point positions[32];
} ScenePositions;
extern ScenePositions target_021e77e0;
void SetControlVisibility(void *, int);
typedef struct SceneStepObject SceneStepObject;
struct SceneStepObject {
  void (**methods)(SceneStepObject *);
};
void ResetScenePosition(SceneStepObject *obj) {
  u8 *self = (u8 *)obj;
  *(int *)(self + 0x411e4) = 0;
  *(int *)(self + 0x411e8) = 0;
  {
    Point p = {((ScenePositions *)&target_021e77e0)->positions[24].x,
               ((ScenePositions *)&target_021e77e0)->positions[24].y - 112};
    *(Point *)(self + 0x2760) = p;
  }
  obj->methods[44](obj);
}
