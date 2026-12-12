/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsSpecialRoundMode ov020_021e4d1c_usa_typed_bounded
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 target_021a2c38[];
extern u8 target_021a2c80[];

int  IsSpecialRoundMode()
{
  int result; 

  if ( (*(u32 *)target_021a2c38) != 2 )
    return 0;
  switch ( (*(u32 *)target_021a2c80) )
  {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
      result = 1;
      break;
    default:
      result = 0;
      break;
  }
  return result;
}

