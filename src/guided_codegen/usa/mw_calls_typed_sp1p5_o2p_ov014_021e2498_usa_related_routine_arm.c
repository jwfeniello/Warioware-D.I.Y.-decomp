/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyRecordSlotDataFromSource ov014_021e2498_usa_related_routine
#define GetRecordSlotData target_02032274
#define IsRecordSlotUsed target_021e2330
#define ClearRecordSlotIfUnused target_021e2378
#define MemCopy32 target_020955c4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;
#define NULL 0

extern s32 target_021b5d24;
s32 GetRecordSlotData(s32, s32);
s32 IsRecordSlotUsed(void *, M2C_UNK *, s32);
s32 ClearRecordSlotIfUnused(void *, s32);
void MemCopy32(u32 *, s32, u32);

s32 CopyRecordSlotDataFromSource(void *arg0, s32 *source, s32 arg1, s32 arg2)
{
  s32 temp_r4;
  s32 *new_var;
  if (source == NULL) return 0;
  if ((arg1 < 0) || (arg1 >= 4))
  {
    return 0;
  }
  if ((arg2 < 0) || (arg2 >= 4))
  {
    return 0;
  }

  if (IsRecordSlotUsed(arg0, source, arg1) == 0)
  {
    return 0;
  }
  new_var = &target_021b5d24;
  if (IsRecordSlotUsed(arg0, new_var, arg2) != 0)
  {
    return 0;
  }
  ClearRecordSlotIfUnused(arg0, arg2);
  temp_r4 = GetRecordSlotData((s32) new_var, arg2);
  MemCopy32((u32 *) GetRecordSlotData((s32) source, arg1), temp_r4, 0xC00U);
  return 1;
}
