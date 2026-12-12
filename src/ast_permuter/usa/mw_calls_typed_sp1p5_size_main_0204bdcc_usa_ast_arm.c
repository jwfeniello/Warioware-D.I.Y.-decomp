/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetScriptObjectMessage main_0204bdcc_usa_ast
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetMenuMessageTextExpanded target_02043ae4
#define ResolveScriptVariableOperandS32 target_0204ce94
#define DynamicCast target_020b6384
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;

extern M2C_UNK gMessageBank;
extern s32 GetMessageString();
extern s32 SetMenuMessageTextExpanded();
extern s32 ResolveScriptVariableOperandS32();
extern s32 DynamicCast();
extern s32 target_020c0544;
extern s32 target_020c165c;
extern u32 target_021cc99c;

s32 GetScriptObjectMessage(void **arg0)
{
  s32 sp0;
  s32 *var_r4;
  var_r4 = *((s32 **) (((u8 *) arg0) + 8));
  if (var_r4 != 0)
  {
    var_r4 = (s32 *) DynamicCast(var_r4, &target_020c0544, &target_020c165c, -1);
  }
  if (var_r4 == 0)
  {
    return 1;
  }
  sp0 = 0;
  ResolveScriptVariableOperandS32(arg0, &sp0, &target_021cc99c);
  if (sp0 != (-1))
  {
    if ((*((u8 *) (((u8 *) arg0) + 0xD5))) == 0)
    {
      *((u8 *) (((u8 *) arg0) + 0xD5)) = 1U;
      SetMenuMessageTextExpanded((s32) (((void *) var_r4) + 0x23E8), (s32) GetMessageString((s32) (&gMessageBank), sp0));
    }
    if ((((u32) ((*((u8 *) (((u8 *) var_r4) + 0x24B4))) << 0x1D)) >> 0x1F) == 0)
    {
      return 0;
    }
  }
  *((u8 *) (((u8 *) arg0) + 0xD5)) = 0U;
  return 0;
  return 0;
  *((u8 *) (((u8 *) arg0) + 0xD5)) = 0U;
}

