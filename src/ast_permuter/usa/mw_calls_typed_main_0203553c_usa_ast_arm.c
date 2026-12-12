/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructSceneControlBaseMembers main_0203553c_usa_ast
#define DestructWidget_02012898 target_02012898
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define DestructImageBuffer target_01ff81fc
#define ConstructVirtualBaseWithVtt target_02002090
#define DestructWidgetList_02011b80 target_02011b80
#define DestructWidgetList_02012908 target_02012908
#define DestroyWidgetPanelMembers target_02043f0c
#define DestructImageBufferC target_02008c44
#define DestructTextLabel target_0204364c
#define DestroySceneWidgetResources target_02035ad4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;
extern M2C_UNK ** ConstructVirtualBaseWithVtt();
extern M2C_UNK ** DestructWidgetList_02011b80();
extern M2C_UNK ** DestructWidgetList_02012908();
extern M2C_UNK ** DestroyWidgetPanelMembers();
extern s32 DestroySoundHandle();
extern s32 DestroyMemberAt20();
extern s32 DestructWidget_02012898();
extern u8 target_020c19f8[];
extern void * DestructImageBuffer();
extern void * DestructImageBufferC();
extern void * DestructTextLabel();
extern void DestroySceneWidgetResources();

undefined *DestructSceneControlBaseMembers(undefined *arg0, undefined *arg1)
{
  int iVar1;
  unsigned long new_var;
  iVar1 = (*((int *) arg0) = *((int *) arg1));
  new_var = iVar1;
  *((undefined4 *) (arg0 + (*((int *) (new_var + (-0xc)))))) = *((undefined4 *) (arg1 + 0x14));
  *((undefined4 *) (arg0 + 0x38)) = (u32) target_020c19f8;
  DestroySceneWidgetResources(arg0);
  DestructTextLabel(arg0 + 0x23e8);
  DestructImageBufferC(arg0 + 0x238c);
  DestructImageBuffer(arg0 + 0x2364);
  DestructImageBuffer(arg0 + 0x233c);
  DestroyWidgetPanelMembers(arg0 + 0xedc);
  DestroySoundHandle((int) (arg0 + 0xed4));
  DestroyMemberAt20((int) (arg0 + 0xe38));
  DestroySoundHandle((int) (arg0 + 0xe0c));
  DestroyMemberAt20((int) (arg0 + 0xd70));
  DestroySoundHandle((int) (arg0 + 0xd44));
  DestroyMemberAt20((int) (arg0 + 0xca8));
  DestructWidget_02012898((int) (arg0 + 0xb14));
  DestructWidget_02012898((int) (arg0 + 0x9a4));
  DestructWidget_02012898((int) (arg0 + 0x834));
  DestructWidget_02012898((int) (arg0 + 0x6c4));
  DestructWidget_02012898((int) (arg0 + 0x554));
  DestructWidget_02012898((int) (arg0 + 0x3e4));
  DestructWidget_02012898((int) (arg0 + 0x274));
  DestructWidgetList_02012908(arg0 + 0x19c);
  DestroySoundHandle((int) (arg0 + 0x128));
  DestroySoundHandle((int) (arg0 + 0x120));
  DestructWidgetList_02011b80(arg0 + 0x38);
  ConstructVirtualBaseWithVtt(arg0, arg1 + 8);
  return arg0;
}

