/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadTileResourcePairSub ov024_021ef564_usa_record_copies
#define gScreens target_020c94f4
#define QueueCanvasToVram target_01ff87cc_a3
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
struct Data_func_ov024_021ef564_arg0 {
  u8 padding_0[280420];
  u32 field_44764;
};
extern u8 gScreens[];
extern u8 target_021a0b48[];
extern u8 target_021ef924[];
extern void QueueCanvasToVram(struct Data_CopyTilesWithDefault_arg0 *, s32, s32);
extern void LoadTileResourceAt(struct Data_LoadTileResourceAt_arg0 *, s32,
                               struct Data_LoadTileResourceAt_arg2 *);

struct FlagRecordV {
  char pad[0x138];
  volatile u32 flags;
};

void LoadTileResourcePairSub(
    struct Data_func_ov024_021ef564_arg0 *arg0, int arg1)

{
  arg0->field_44764 = 0xffffffff;
  if (arg1 < 0) {
    ((struct FlagRecordV *)gScreens)->flags =
        ((struct FlagRecordV *)gScreens)->flags & 0xfffffffb;
    return;
  }
  ((struct FlagRecordV *)gScreens)->flags =
      ((struct FlagRecordV *)gScreens)->flags | 4;
  QueueCanvasToVram(
      (struct Data_CopyTilesWithDefault_arg0 *)(arg0[1].padding_0 +
                                         *(int *)(&(*(u8 *)target_021ef924) +
                                                  arg1 * 4) *
                                             0x28),
      0x26, 0);
  LoadTileResourceAt((struct Data_LoadTileResourceAt_arg0 *)((u32)target_021a0b48),
                     0,
                     (struct Data_LoadTileResourceAt_arg2 *)(arg0[1].padding_0 +
                                                        arg1 * 0x14 + 300));
  return;
}
