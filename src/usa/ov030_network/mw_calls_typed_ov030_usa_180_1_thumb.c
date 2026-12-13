
typedef unsigned char u8;

extern int target_02223d0d();
extern int target_02224645();
extern int target_02224789();
extern int target_02224865();
extern void target_0207a620();

void  ov030_02224f44_usa_typed(char *a1, char a2, int a3)
{
  *(u8 *)a2 = a3;
  target_0207a620((int)a1, (void *)a2);
}

int  ov030_022245f0_usa_typed(int a1, unsigned char *a2, int a3, int a4)
{
  switch ( a1 )
  {
    case 0:
      target_02223d0d(2);
      return target_02224645(a2, a3, a4);
    case 1:
      target_02223d0d(3);
      return target_02224789(a2, a3, a4);
    case 2:
      target_02223d0d(5);
      return target_02224865(a2, a3, a4);
    default:
      return -1;
  }
}

