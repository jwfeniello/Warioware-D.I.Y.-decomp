/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneAnimatedSprites ov023_021ecc08_usa_fields
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define AttachChildToVector_02010eb0 target_02010eb0
#define UpdateAnimationTimer target_0200d814
#define SetSpriteAnimParams target_020118bc
/* NAMES END */
typedef unsigned int u32;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
extern void SetSpriteAnimationIndex();
extern void UpdateAnimationTimer();
extern void SetControlVisibility();
extern void AttachChildToVector_02010eb0();
extern void SetSpriteAnimParams();

void UpdateSceneAnimatedSprites(undefined *arg0)

{
  int iVar1;
  
  *(undefined2 *)(arg0 + 0x44328) = 0xdd;
  *(undefined2 *)(arg0 + 0x4432a) = 0x70;
  SetControlVisibility(arg0 + 0x44314,1);
  SetSpriteAnimationIndex(arg0 + 0x443dc,0x16);
  UpdateAnimationTimer(arg0 + 0x44338);
  *(undefined2 *)(arg0 + 0x44498) = 0x29;
  *(undefined2 *)(arg0 + 0x4449a) = 0x2b;
  SetControlVisibility(arg0 + 0x44484,1);
  SetSpriteAnimationIndex(arg0 + 0x4454c,0x17);
  UpdateAnimationTimer(arg0 + 0x444a8);
  *(undefined2 *)(arg0 + 0x44608) = 0x2b;
  *(undefined2 *)(arg0 + 0x4460a) = 0x8c;
  SetControlVisibility(arg0 + 0x445f4,1);
  SetSpriteAnimationIndex(arg0 + 0x446bc,0x18);
  UpdateAnimationTimer(arg0 + 0x44618);
  *(undefined2 *)(arg0 + 0x44778) = 0x87;
  *(undefined2 *)(arg0 + 0x4477a) = 0x6f;
  SetControlVisibility(arg0 + 0x44764,1);
  SetSpriteAnimationIndex(arg0 + 0x4482c,0x11);
  UpdateAnimationTimer(arg0 + 0x44788);
  *(undefined2 *)(arg0 + 0x448d0) = 0x28;
  *(undefined2 *)(arg0 + 0x44ea8) = 0xb1;
  *(undefined2 *)(arg0 + 0x44eaa) = 0x89;
  SetSpriteAnimationIndex(arg0 + 0x44f5c,0xe);
  SetControlVisibility(arg0 + 0x44e94,1);
  *(undefined2 *)(arg0 + 0x44d38) = 0x7b;
  *(undefined2 *)(arg0 + 0x44d3a) = 0x46;
  SetSpriteAnimationIndex(arg0 + 0x44dec,0x15);
  SetControlVisibility(arg0 + 0x44d24,1);
  SetSpriteAnimParams(arg0 + 0x451c0,*(int *)(arg0 + 0x422f4),*(int *)(arg0 + 0x422f8),0);
  *(undefined2 *)(arg0 + 0x4532c) = 0x18;
  SetSpriteAnimationIndex(arg0 + 0x45288,0);
  SetControlVisibility(arg0 + 0x451c0,0);
  SetSpriteAnimParams(arg0 + 0x45330,*(int *)(arg0 + 0x422f4),*(int *)(arg0 + 0x422f8),0);
  *(undefined2 *)(arg0 + 0x4549c) = 0x28;
  SetSpriteAnimationIndex(arg0 + 0x453f8,0);
  SetControlVisibility(arg0 + 0x45330,0);
  SetSpriteAnimParams(arg0 + 0x454a0,*(int *)(arg0 + 0x422f4),*(int *)(arg0 + 0x422f8),0);
  *(undefined2 *)(arg0 + 0x4560c) = 0x28;
  SetSpriteAnimationIndex(arg0 + 0x45568,0);
  SetControlVisibility(arg0 + 0x454a0,0);
  SetSpriteAnimParams(arg0 + 0x45610,*(int *)(arg0 + 0x422f4),*(int *)(arg0 + 0x422f8),0);
  *(undefined2 *)(arg0 + 0x4577c) = 0x18;
  SetSpriteAnimationIndex(arg0 + 0x456d8,0);
  SetControlVisibility(arg0 + 0x45610,0);
  iVar1 = 0;
  do {
    AttachChildToVector_02010eb0(arg0 + 0x262c,((unsigned char (*)[0x170])(arg0 + 0x44314))[iVar1]);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 4);
  AttachChildToVector_02010eb0(arg0 + 0x262c,arg0 + 0x44e94);
  AttachChildToVector_02010eb0(arg0 + 0x262c,arg0 + 0x44d24);
  AttachChildToVector_02010eb0(arg0 + 0x262c,arg0 + 0x451c0);
  AttachChildToVector_02010eb0(arg0 + 0x262c,arg0 + 0x45330);
  AttachChildToVector_02010eb0(arg0 + 0x262c,arg0 + 0x454a0);
  AttachChildToVector_02010eb0(arg0 + 0x262c,arg0 + 0x45610);
  *(undefined4 *)(arg0 + 0x45018) = 0;
  *(undefined4 *)(arg0 + 0x45004) = 0xffffffff;
  *(undefined4 *)(arg0 + 0x45008) = 0xffffffff;
  arg0[0x4501c] = 0;
  arg0[0x46068] = 0;
  return;
}

