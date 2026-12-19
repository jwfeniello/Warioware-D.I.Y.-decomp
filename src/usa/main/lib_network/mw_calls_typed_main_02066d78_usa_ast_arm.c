/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpiInitProfiles main_02066d78_usa_ast
#define TableNew target_0204fbf4
#define gpiProfilesTableHash target_02066c40
#define gpiProfilesTableCompare target_02066c54
#define gpiProfilesTableFree target_02066c64
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

s32 TableNew();
s32 gpiProfilesTableHash();
s32 gpiProfilesTableCompare();
void gpiProfilesTableFree();

s32 gpiInitProfiles(void **arg0)
{
  s32 temp_r0;
  void *temp_r4;
  temp_r4 = *arg0;
  *((s32 *) (((u8 *) temp_r4) + 0x5D0)) = 0;
  *((s32 *) (((u8 *) temp_r4) + 0x5CC)) = 0;
  temp_r0 = (*((s32 *) (((u8 *) temp_r4) + 0x5C8)) = TableNew(0x20, 4, gpiProfilesTableHash, gpiProfilesTableCompare, gpiProfilesTableFree));
  if (temp_r0 != 0)
  {
    return 1;
  }
  return 0;
}

