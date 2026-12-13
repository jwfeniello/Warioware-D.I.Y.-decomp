/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TransferScrollButtonHandlerNext ov005_021f71b0_usa_point_update
#define SelectTransferScrollTarget target_021f37a0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned int undefined4;

extern u32 SelectTransferScrollTarget();
extern u8 target_021a2b90[];
extern u8 target_02204fa0[];

void TransferScrollButtonHandlerNext(void *param_1, int param_2, u32 slot_2, undefined4 slot_3)

{

  int iVar1;
  
  SelectTransferScrollTarget(param_1,(void *)param_2,*(int *)((*(s32 *)target_021a2b90) + 0xf68) + 1,slot_3);
  {
      struct Point { int x,y; } point;
      point.x = (*(u32 *)(target_02204fa0+0x520));
      point.y = ((*(s32 *)(target_02204fa0+0x524)) + -0x70);
      *(struct Point *)&(*(undefined4 *)(param_2 + 0x74)) = point;
  }
  {
      struct Point { int x,y; } point;
      point.x = (*(u32 *)(target_02204fa0+0x518));
      point.y = ((*(s32 *)(target_02204fa0+0x51c)) + -0x70);
      *(struct Point *)&(*(undefined4 *)(param_2 + 0x7c)) = point;
  }
  {
      struct Point { int x,y; } point;
      point.x = (*(u32 *)(target_02204fa0+0x28));
      point.y = ((*(s32 *)(target_02204fa0+0x2c)) + -0x70);
      *(struct Point *)&(*(undefined4 *)(param_2 + 0x5c)) = point;
  }
  *(undefined4 *)((*(s32 *)target_021a2b90) + 0xf80) = 8;
  return;
}
