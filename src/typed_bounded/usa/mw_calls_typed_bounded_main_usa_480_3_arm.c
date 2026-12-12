/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructStreamObject main_02027bb8_usa_typed_bounded
#define ConstructStreamBase target_02027398
#define ConstructResourceHandle target_0200138c
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern int ConstructStreamBase();
extern u8 target_020c0b80[];
extern u8 target_020c0cbc[];
extern u8 target_020c0d10[];
extern void ConstructResourceHandle();

int  ConstructStreamObject(int *a1)
{
  ConstructResourceHandle(a1 + 8);
  ConstructStreamBase((int)a1, (int)((void *)target_020c0b80));
  *a1 = (int)((u32)target_020c0cbc);
  a1[8] = (int)((u32)target_020c0d10);
  a1[4] = 0;
  a1[5] = 0;
  a1[6] = 0;
  *((u8 *)a1 + 28) = 0;
  *((u8 *)a1 + 29) = 0;
  *((u8 *)a1 + 30) = 1;
  return (int)a1;
}

