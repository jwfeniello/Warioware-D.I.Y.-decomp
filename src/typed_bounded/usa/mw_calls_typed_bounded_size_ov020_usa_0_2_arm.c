/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetSceneRoundValue ov020_021e4c80_usa_typed_bounded
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 target_021a2c38[];
extern u8 target_021a2c78[];
extern u8 target_021a2c80[];

int  GetSceneRoundValue()
{
  int result; 

  if ( (*(u32 *)target_021a2c38) != 2 )
    return 0;
  switch ( (*(u32 *)target_021a2c78) )
  {
    case 5:
    case 6:
    case 14:
    case 15:
    case 18:
    case 19:
      result = 1;
      break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
      result = (*(u32 *)target_021a2c78) == (*(u32 *)target_021a2c80);
      break;
    default:
      result = 0;
      break;
  }
  return result;
}

