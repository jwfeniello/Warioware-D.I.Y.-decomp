/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LookupSaveArchiveTable0 main_0202d188_usa_typed_bounded
#define LookupSaveArchiveTable1 main_0202d1dc_usa_typed_bounded
#define LookupSaveArchiveTable2 main_0202d230_usa_typed_bounded
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 target_020ba018[];
extern u8 target_020ba024[];
extern u8 target_020ba030[];
extern u8 target_020ba03c[];
extern u8 target_020ba048[];
extern u8 target_020ba054[];
extern u8 target_020ba158[];
extern u8 target_020ba2c0[];
extern u8 target_020ba428[];

int  LookupSaveArchiveTable0(int a1, int a2)
{
  switch ( a1 )
  {
    case 0:
      return (int)((u32 *)target_020ba428)[a2];
    case 1:
      return (int)((u32 *)target_020ba158)[a2];
    case 2:
      return (int)((u32 *)target_020ba2c0)[a2];
    default:
      return 0;
  }
}

int  LookupSaveArchiveTable1(int a1, int a2)
{
  switch ( a1 )
  {
    case 0:
      return (int)((u32 *)target_020ba048)[a2];
    case 1:
      return (int)((u32 *)target_020ba03c)[a2];
    case 2:
      return (int)((u32 *)target_020ba024)[a2];
    default:
      return 0;
  }
}

int  LookupSaveArchiveTable2(int a1, int a2)
{
  switch ( a1 )
  {
    case 0:
      return (int)((u32 *)target_020ba054)[a2];
    case 1:
      return (int)((u32 *)target_020ba030)[a2];
    case 2:
      return (int)((u32 *)target_020ba018)[a2];
    default:
      return 0;
  }
}

