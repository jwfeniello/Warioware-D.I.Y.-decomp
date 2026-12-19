/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsCurrentEntryFlagSet ov002_021ec6a8_usa_ghidra_widths
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned int uint;
extern u8 target_021a2c04[];   /* gShopKind */
/* data_021a33da: gSaveManager + 0x6B6, SaveRecord.gameMakerOpen, one byte per
 * kind (wwdiy/save.h). */
extern u8 target_021a33da[];

/* Whether SaveRecord.gameMakerOpen[gShopKind] is set; always 0 for comics
 * (kind 2). SetMenuSecondaryActionButtons shows secondaryActionButtons[2]
 * only when it is. */
int IsCurrentEntryFlagSet(void)

{
  if ((*(s32 *)target_021a2c04) == 2) {
    return 0;
  }
  return (uint)(*(u8 *)((*(s32 *)target_021a2c04) + ((u32)target_021a33da)) != '\0');
}
