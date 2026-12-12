/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceScriptCommand main_02034ec0_usa_ast
#define CopyRecord target_02034ca8_a3
#define IsMenuStateIdle target_02034e88
#define ResetScriptSceneResources target_02034e08
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

s32 *  CopyRecord(s32 *, s32 *, s32);
s32 IsMenuStateIdle(void *);
void ResetScriptSceneResources(void *);

void AdvanceScriptCommand(void *arg0)
{
  s32 temp_r2;
  if (IsMenuStateIdle(arg0) != 0)
  {
    ResetScriptSceneResources(arg0);
    return;
  }
  temp_r2 = (*((s32 *) (((u8 *) arg0) + 0xD4)) = (*((s32 *) (((u8 *) arg0) + 0xD4))) + 1);
  CopyRecord(arg0 + 8, (s32 *) ((temp_r2 * 0x44) + (*((s32 *) (((u8 *) arg0) + 4)))), temp_r2);
}

