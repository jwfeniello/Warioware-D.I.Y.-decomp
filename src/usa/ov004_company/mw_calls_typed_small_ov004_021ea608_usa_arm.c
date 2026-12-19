/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeleteSoundControl_021ea608 ov004_021ea608_usa_call
#define DestroyAndFree_021ea638 ov004_021ea638_usa_call
#define OperatorDelete_02002878 target_02002878
#define DestroySoundHandle target_02005b70
#define DestructSpriteImage target_02009ec8
#define DestroyMemberAt20 target_0200cd04
#define DestructDisplayContainerBase target_02011b80
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int OperatorDelete_02002878();
extern int DestroySoundHandle();
extern int DestructSpriteImage();
extern int DestroyMemberAt20();
extern int DestructDisplayContainerBase();

int  DeleteSoundControl_021ea608(int a1)
{
  DestructSpriteImage(a1 + 200);
  DestroySoundHandle(a1 + 192);
  DestroyMemberAt20(a1 + 36);
  OperatorDelete_02002878(a1);
  return a1;
}

int  DestroyAndFree_021ea638(int a1)
{
  DestructDisplayContainerBase();
  OperatorDelete_02002878(a1);
  return a1;
}
