/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;

extern int target_0204feec();

int  main_0206723c_usa_typed(void **a1, void *a2, int a3, int *a4)
{
  void **v4; 
  u32 v6[3]; 

  v4 = (void **)*a1;
  v6[1] = a2;
  v6[2] = a3;
  v6[0] = a1;
  return target_0204feec(v4[370], 0x02067220u, (int)v6, (int)v4) == 0;
}

