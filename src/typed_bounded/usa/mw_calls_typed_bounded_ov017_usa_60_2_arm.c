/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetAnimationSpeedIcon ov017_021f4334_usa_typed_bounded
#define SetEntryAnimation target_02011960
#define GetObjectAnimationByte15 target_020310a4
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern int GetObjectAnimationByte15();
extern int _s32_div_f();
extern u8 target_021a2bcc[];
extern u8 target_021a2c8c[];
extern u8 target_021cad24[];
extern u8 target_021ff900[];
extern void SetEntryAnimation();

void  SetAnimationSpeedIcon(void *a1)
{
  int v2; 

  v2 = GetObjectAnimationByte15((*(u32 *)(target_021cad24 + 0xb2c)), (*(u32 *)target_021a2bcc), (*(u32 *)target_021a2c8c));
  switch ( v2 )
  {
    case 0:
    case 1:
      SetEntryAnimation((char *)a1 + 84136, 0, 0);
      break;
    case 2:
      SetEntryAnimation((char *)a1 + 84136, 0, 1);
      break;
    case 3:
    case 4:
      SetEntryAnimation((char *)a1 + 84136, 0, 2);
      break;
    default:
      break;
  }
  *((u32 *)a1 + 21097) = _s32_div_f(251658240, ((u32 *)target_021ff900)[v2]);
}

