/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_ChangeScene target_0222de28
/* NAMES END */

typedef unsigned char u8;

extern signed char target_0223e804();
extern void DWCi_ChangeScene();
extern void target_0223d1e0();
extern void target_0223e7c0();

void  ov030_0222f278_usa_typed()
{
  int v0; 

  v0 = target_0223e804();
  if ( v0 != 0 )
  {
    if ( v0 != 1 )
      return;
    target_0223d1e0(14);
    (*(u8 *)0x2255704u) = 1;
  }
  else
  {
    target_0223d1e0(7);
  }
  target_0223e7c0();
  DWCi_ChangeScene((int *)0x0222f2c8u);
}

