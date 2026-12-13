/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetCallbackFunction main_02089ff4_usa_typed
#define NNSi_G2dGetUnpackedFont target_0208bb2c
/* NAMES END */
typedef unsigned int u32;

extern int NNSi_G2dGetUnpackedFont();
extern unsigned int target_0207e57c();
extern unsigned int target_020817bc();

void  main_02082b30_usa_typed(void *a1)
{
  unsigned char *v2; 
  unsigned int v3; 
  unsigned char v4[28]; 

  v2 = *((unsigned char **)a1 + 3);
  if ( v2[1109] == 8 )
  {
    v4[0] = 21;
    v4[1] = 3;
    v4[2] = 0;
    v4[3] = 0;
    v4[4] = 2;
    v4[5] = 1;
    v4[6] = 0;
    v3 = target_020817bc(v2, v4);
    target_0207e57c((int)v4, v3, 0, 0, a1);
  }
  v2[1109] = 0;
}

int  SetCallbackFunction(int a1, int a2)
{
  NNSi_G2dGetUnpackedFont((void *)a2, (void **)a1);
  *(u32 *)(a1 + 4) = 0x0208bdbcu;
  return (int)0x0208bdbcu;
}

