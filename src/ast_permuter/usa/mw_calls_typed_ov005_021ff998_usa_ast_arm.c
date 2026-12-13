/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTransferChannelStatus ov005_021ff998_usa_ast
#define gMpMgr target_021a2b34
#define HasTransferField0C target_0201daf4
#define GetTransferStateByte target_0201dc54
#define GetTransferChannelMode target_0201dc78
#define CountActiveChannels target_0201e204
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern void *gMpMgr;
s32 HasTransferField0C();
s32 GetTransferStateByte();
s32 GetTransferChannelMode();
u32 CountActiveChannels();

s32 GetTransferChannelStatus(void *arg0)
{
  s32 temp_r0;
  u8 temp_r4;
  s32 var_r5;
  s32 var_r6;
  s32 var_r7;
  void *temp_r8;
  temp_r8 = gMpMgr;
  var_r5 = 0;
  temp_r4 = *((u8 *) (((u8 *) arg0) + 0x28E82));
  var_r6 = 0;
  var_r7 = 0;
  if (GetTransferStateByte(temp_r8) != 0)
  {
    return -1;
  }
  if (HasTransferField0C(temp_r8) == 0)
  {
    return 0x7007B;
  }
  temp_r0 = GetTransferChannelMode(temp_r8);
  switch (temp_r0)
  {
    case 5:
      var_r7 = 1;
      break;

    case 4:
      var_r6 = 1;
      break;

    case 1:
      var_r5 = 1;
      break;

  }

  if (CountActiveChannels(temp_r8) < 2U)
  {
    var_r6 = 1;
  }
  if (((*((u8 *) (((u8 *) arg0) + 0x28E8C))) == 0) && ((*((u8 *) (((u8 *) (*((void **) (((u8 *) arg0) + 0x28E7C)))) + 1))) == 0))
  {
  }
  else
  {
    var_r7 = 1;
  }
  if (temp_r4 == 0)
  {
    var_r6 = 0;
  }
  if (var_r5 != 0)
  {
    return 0x7007C;
  }
  if (var_r6 != 0)
  {
    return 0x7007A;
  }
  if (var_r7 != 0)
  {
    return 0x7007B;
  }
  return -1;
}

