/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ProcessScriptOperandWidth main_0200b9d8_usa_operand_width
/* NAMES END */
typedef unsigned int u32;

void  ProcessScriptOperandWidth(int a1, void *a2)
{
  unsigned char *v2;

  if ( a1 == 26 )
  {
    v2 = *((unsigned char **)a2 + 4);
    *((unsigned char **)a2 + 4) = (v2 + *v2) - 1;
    if ( v2[1] == 255 && v2[2] == 0 )
    {
      switch ( v2[4] )
      {
        case 0u:
          *((u32 *)a2 + 7) = 2;
          break;
        case 2u:
          *((u32 *)a2 + 7) = 5;
          break;
        case 3u:
          *((u32 *)a2 + 7) = 8;
          break;
        case 4u:
          *((u32 *)a2 + 7) = 11;
          break;
        default:
          return;
      }
    }
  }
}
