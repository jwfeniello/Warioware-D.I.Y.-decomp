/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadTileResourcePairMain ov024_021ef4d0_usa_record_copies
#define CopyTilesWithDefault target_01ff87cc_a3
#define LoadTileResourceAt target_02008fac_a3
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef int bool;

struct Data_CopyTilesWithDefault_arg0 {
  u8 padding_0[4];
  u32 field_4;
  u32 field_8;
};
struct Data_LoadTileResourceAt_arg2 {
  u8 padding_0[4];
  u32 field_4;
  u16 field_8;
};
struct Data_LoadTileResourceAt_arg0 {
  u8 padding_0[4];
  u32 field_4;
};
struct Data_func_ov024_021ef4d0_arg0 {
  u8 padding_0[280416];
  u32 field_44760;
};
extern u8 target_020c94f4[];
extern u8 target_021a0af8[];
extern u8 target_021ef924[];
extern void CopyTilesWithDefault(struct Data_CopyTilesWithDefault_arg0 *, s32, s32);
extern void LoadTileResourceAt(struct Data_LoadTileResourceAt_arg0 *, s32,
                               struct Data_LoadTileResourceAt_arg2 *);

struct FlagRecordV {
  char pad[0x10];
  volatile u32 flags;
};

void LoadTileResourcePairMain(
    struct Data_func_ov024_021ef4d0_arg0 *arg0, int arg1)

{
  arg0->field_44760 = 0xffffffff;
  if (arg1 < 0) {
    ((struct FlagRecordV *)target_020c94f4)->flags =
        ((struct FlagRecordV *)target_020c94f4)->flags & 0xfffffffb;
    return;
  }
  ((struct FlagRecordV *)target_020c94f4)->flags =
      ((struct FlagRecordV *)target_020c94f4)->flags | 4;
  CopyTilesWithDefault(
      (struct Data_CopyTilesWithDefault_arg0
           *)(arg0[1].padding_0 +
              *(int *)(&(*(u8 *)target_021ef924) + arg1 * 4) * 0x28 + 4),
      0x16, 0);
  LoadTileResourceAt((struct Data_LoadTileResourceAt_arg0 *)((u32)target_021a0af8),
                     0,
                     (struct Data_LoadTileResourceAt_arg2 *)(arg0[1].padding_0 +
                                                        arg1 * 0x14 + 0x130));
  return;
}
