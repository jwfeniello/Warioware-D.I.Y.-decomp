/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef unsigned char u8;

extern int target_0220c4a8();
extern int target_0220c578();
extern int target_02215c0c();
extern u8 target_02253194[];
extern u8 target_0225577c[];
extern void target_0222a4a4();
extern void target_0222de28();
extern void target_0223537c();
extern void target_0223d1e0();
extern void target_0223d248();
extern void target_02244c28();

void  ov030_02221b5c_usa_typed_bounded()
{
  int *i; 

  for ( i = (int *)(*(u32 *)target_02253194); (*(u32 *)target_02253194) != 0; i = (int *)(*(u32 *)target_02253194) )
  {
    (*(u32 *)target_02253194) = i[3];
    target_02215c0c(4, i[1], i[2]);
    target_02215c0c(4, (int)i, 0);
  }
  (*(u32 *)target_02253194) = 0;
  (*(u32 *)(target_02253194 + 0x4)) = 0;
}

void  ov030_0223a6ec_usa_typed_bounded(int a1)
{
  int v1; 
  int v3; 

  if ( (*(u32 *)(target_0225577c + 0x4)) == 0 || (v1 = target_0220c4a8()) != 0 )
  {
    target_0222a4a4();
    target_0223d248();
    if ( (*(u32 *)(target_0225577c + 0x4)) != 0 && v1 > 0 )
    {
      (*(u8 *)target_0225577c) = 1;
      target_0223d1e0(17);
    }
    else
    {
      if ( (*(u32 *)(target_0225577c + 0x4)) != 0 )
        v3 = target_0220c578();
      else
        v3 = -50199;
      if ( v3 >= -10 )
        v3 = -50199;
      target_0223537c(v3);
      target_0223d1e0(18);
    }
    target_0222de28((int *)0x0223a5fcu);
    target_02244c28(0, (void *)a1);
  }
}

