/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_OBJlFormGx ov030_022443a0_usa_typed
#define DWCi_QUElPopBack target_02242908
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern void * DWCi_QUElPopBack();
extern void * target_022438b4();

void  ov030_02243454_usa_typed(int a1)
{
  if ( (void *)a1 == (char *)(*(u32 *)0x22557e4u) + 1552 )
    *((u8 *)(*(u32 *)0x22557e4u) + 1660) = 1;
  else
    *((u8 *)(*(u32 *)0x22557e4u) + 1661) = 1;
}

void  ov030_022441c0_usa_typed()
{
  u32 *v0; 

  v0 = target_022438b4(16, 4);
  *v0 = 0;
  v0[1] = v0 + 2;
  v0[2] = v0;
  v0[3] = 0;
}

void  DWCi_OBJlFormGx(int a1)
{
  DWCi_QUElPopBack(*((void **)(*(u32 *)0x225580cu) + a1 + 512));
}

