/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetGraphicsEditTargetData ov017_021f5ec8_usa_typed_bounded
#define GetOffset100 target_02031490
#define GetObjectFrameTiles_02031498 target_02031498
#define GetRecordSlotData target_02032274
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern int GetOffset100();
extern int GetObjectFrameTiles_02031498();
extern int GetRecordSlotData();
extern u8 target_021a2bcc[];
extern u8 target_021a2c88[];
extern u8 target_021a2c8c[];
extern u8 target_021cad24[];

int  GetGraphicsEditTargetData(unsigned int a1, unsigned int a2, int a3)
{
  int result; 

  switch ( a2 )
  {
    case 0u:
    case 3u:
      result = GetOffset100((void *)(*(u32 *)(target_021cad24 + 0xb2c)));
      break;
    case 1u:
    case 4u:
      result = GetObjectFrameTiles_02031498((*(u32 *)(target_021cad24 + 0xb2c)), (*(u32 *)target_021a2bcc), (*(u32 *)target_021a2c8c), a3);
      break;
    case 2u:
    case 5u:
      result = GetRecordSlotData((*(u32 *)(target_021cad24 + 0xb2c)), (*(u32 *)target_021a2c88));
      break;
    default:
      result = 0;
      break;
  }
  return result;
}

