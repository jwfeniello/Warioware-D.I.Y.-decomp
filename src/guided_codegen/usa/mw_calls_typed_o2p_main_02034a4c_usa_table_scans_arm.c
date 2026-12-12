/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadScriptTableAndCountEntries main_02034a4c_usa_table_scans
#define LoadFile target_02001304_a2
#define LoadTwoResources target_0200136c_a1
#define FreeHeapLocked target_0200274c_a1
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef int bool;
struct Data_LoadScriptTableAndCountEntries_arg0 {
  u8 padding_0[4];
  void *field_4;
  u8 padding_8[200];
  u32 field_d0;
  u8 padding_d4[4];
  u32 field_d8;
};
extern s32 LoadFile(s32, s32);
extern s32 LoadTwoResources(s32);
extern s32 FreeHeapLocked(s32);
extern u8 target_020b7d94[];
extern u8 target_020c1474[];

void LoadScriptTableAndCountEntries(struct Data_LoadScriptTableAndCountEntries_arg0 *arg0)

{
  void *pvVar1;
  int iVar2;

  if (arg0->field_4 != (void *)0x0) {
    FreeHeapLocked((int)arg0->field_4);
    arg0->field_4 = (void *)0x0;
  }
  LoadTwoResources(((u32)target_020c1474));
  pvVar1 = (void *)LoadFile(
      *(int *)(&(*(u8 *)target_020b7d94) + arg0->field_d0 * 4), 0);
  arg0->field_4 = pvVar1;
  arg0->field_d8 = 0;
  for (;;) {
    iVar2 = *(int *)((int)arg0->field_4 + arg0->field_d8 * 0x44);
    if (iVar2 == 0 || iVar2 == 0x4a)
      break;
    ++arg0->field_d8;
  }
}
