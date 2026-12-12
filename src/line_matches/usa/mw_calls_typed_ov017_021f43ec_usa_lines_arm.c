/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetCanvasFrameSprites ov017_021f43ec_usa_lines
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;

extern void SetSpriteAnimationIndex();

void  SetCanvasFrameSprites(void *a1)
{
  switch ( (*(u32 *)0x21a2c94u) )
  {
    case 0:
    case 1:
    case 2:
      SetSpriteAnimationIndex((char *)a1 + 115784, 103);
      *((u16 *)a1 + 57802) = 96;
      *((u16 *)a1 + 57803) = 96;
      SetSpriteAnimationIndex((char *)a1 + 116152, 103);
      *((u16 *)a1 + 57986) = 96;
      *((u16 *)a1 + 57987) = 96;
      break;
    case 4:
      SetSpriteAnimationIndex((char *)a1 + 115784, 104);
      *((u16 *)a1 + 57802) = 128;
      *((u16 *)a1 + 57803) = 96;
      SetSpriteAnimationIndex((char *)a1 + 116152, 103);
      *((u16 *)a1 + 57986) = 128;
      *((u16 *)a1 + 57987) = 96;
      break;
    default:
      break;
  }
}

