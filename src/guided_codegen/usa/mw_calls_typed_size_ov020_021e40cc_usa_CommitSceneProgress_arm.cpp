/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitSceneProgress ov020_021e40cc_usa_CommitSceneProgress
#define PlaySoundEffectAlt target_02005bb0
#define SetSceneDirtyFlag target_020022b0
#define CommitSaveWithWorkerSync target_0202c25c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern int target_021a2c38, target_021a2c78;
extern u8 target_021a2b3c[], target_021a57a6[], target_021a2d24[];
void SetSceneDirtyFlag(u8 *), PlaySoundEffectAlt(u8 *, int), CommitSaveWithWorkerSync(u8 *);
struct SaveFlags {
  u8 pad[0xb08];
  u8 dirty;
};
extern SaveFlags target_021cad24;
}
extern "C" void CommitSceneProgress(u8 *self) {
  SetSceneDirtyFlag(*(u8 **)(self + 0x10));
  target_021a2b3c[5] |= 64;
  PlaySoundEffectAlt(self + 0x411c8, 0);
  PlaySoundEffectAlt(self + 0x411d0, 0);
  PlaySoundEffectAlt(self + 0x411c0, 0);
  int mode = target_021a2c38;
  if (mode == 2) {
    int index;
    u8 *table;
    index = target_021a2c78;
    table = target_021a57a6;
    if (table[index] != 2) {
      table[index] = 2;
      target_021cad24.dirty = 1;
    }
  } else if (mode == 10)
    target_021a57a6[target_021a2c78] = 2;
  if (mode != 10 && target_021cad24.dirty)
    CommitSaveWithWorkerSync(target_021a2d24);
}
