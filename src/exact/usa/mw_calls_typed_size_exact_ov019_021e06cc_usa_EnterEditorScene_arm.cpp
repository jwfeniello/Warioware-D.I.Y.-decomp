/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnterEditorScene ov019_021e06cc_usa_EnterEditorScene
#define SceneInit_021e078c target_021e078c
/* NAMES END */
typedef unsigned char u8;
struct Scene {
  u8 pad[0xb2c];
  u8 *data;
};
extern "C" {
extern u8 target_021a2b70, target_021b5d24[];
extern Scene target_021cad24;
extern int target_021a2c24;
void SceneInit_021e078c(u8 *);
}

extern "C" void EnterEditorScene(u8 *s) {
  if (target_021a2b70) {
    target_021cad24.data = target_021b5d24;
    target_021a2c24 = 4;
  }
  SceneInit_021e078c(s);
}
