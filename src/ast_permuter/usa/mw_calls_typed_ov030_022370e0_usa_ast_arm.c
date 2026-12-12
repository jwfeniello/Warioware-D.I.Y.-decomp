/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

extern int target_0208f7e8();
extern int target_0208f824();
extern u8 target_0224ec94[];
extern u8 target_0225574c[];

void ov030_022370e0_usa_ast()
{
  int v0;
  int v1;
  int v2;
  int v3;
  if ((*(((u8 *) (*((u32 *) (target_0225574c + 0x8)))) + 68)) != 0)
  {
    v0 = target_0208f7e8((unsigned short) (*((u16 *) (target_0225574c + 0x4))), 29);
    v1 = target_0208f824((unsigned short) (*((u16 *) (target_0225574c + 0x4))), 29);
    v2 = v1 - 51;
    v2 = (v2 << 16) & 0x1FF0000;
    v3 = (v1 - 51) + ((u8 *) target_0224ec94)[v0];
    *((volatile u32 *) 0x4000010u) = v2;
    *((volatile u32 *) 0x4000018u) = (v3 << 16) & 0x1FF0000;
    *(((u8 *) (*((u32 *) (target_0225574c + 0x8)))) + 68) = 0;
  }
}

