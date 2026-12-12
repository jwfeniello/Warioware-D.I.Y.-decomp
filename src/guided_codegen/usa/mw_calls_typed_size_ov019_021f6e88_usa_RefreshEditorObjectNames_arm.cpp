/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshEditorObjectNames ov019_021f6e88_usa_RefreshEditorObjectNames
#define GetMessageString target_0200c3cc
#define GetObjectNameString target_02031018
#define HasObjectAnimationFrames target_0203099c
#define DrawSpriteText_020376c4 target_020376c4
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_021a2760[], *target_021cb850;
u8 *GetMessageString(u8 *, int), *GetObjectNameString(u8 *, int, int);
int HasObjectAnimationFrames(u8 *, int, int);
void DrawSpriteText_020376c4(u8 *, u8 *, int), SetControlVisibility(u8 *, int),
    SetEntryAnimation(u8 *, int, int);
}
struct Widget {
  u8 pad[32], flags, rest[335];
};
struct Scene {
  u8 prefix[0x1b5f0];
  Widget items[12];
};
struct ObjectMenu {
  u8 prefix[0x185a8];
  Widget items[32];
};

extern "C" {
extern u8 target_021cad24[], target_021a2d24[];
}
struct Storage {
  u8 pad[0xb2c];
  u8 *record;
};

extern "C" void RefreshEditorObjectNames(u8 *s) {
  for (int i = 0; i < 4; ++i) {
    u8 *name = GetMessageString(target_021a2760, 36);
    if (HasObjectAnimationFrames((*(u8 **)(target_021a2d24 + 0x28b2c)),
                        *(int *)(s + 0x2b768), i))
      name = GetObjectNameString((*(u8 **)(target_021a2d24 + 0x28b2c)),
                             *(int *)(s + 0x2b768), i);
    DrawSpriteText_020376c4((u8 *)&((ObjectMenu *)s)->items[i + 28], name, 14);
  }
}
