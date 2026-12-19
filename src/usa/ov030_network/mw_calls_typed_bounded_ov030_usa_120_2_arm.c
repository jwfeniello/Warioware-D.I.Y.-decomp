/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCs_ClearSendPool ov030_02221b5c_usa_typed_bounded
#define DWC_Free target_02215c0c
#define DWCi_ICONlEnd target_0222a4a4
#define DWCi_ChangeScene target_0222de28
#define DWCi_TSKlDelete target_02244c28
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern int target_0220c4a8();
extern int target_0220c578();
extern int DWC_Free();
extern u8 target_02253194[];
extern u8 target_0225577c[];
extern void DWCi_ICONlEnd();
extern void DWCi_ChangeScene();
extern void target_0223537c();
extern void target_0223d1e0();
extern void target_0223d248();
extern void DWCi_TSKlDelete();

void  DWCs_ClearSendPool()
{
  int *i; 

  for ( i = (int *)(*(u32 *)target_02253194); (*(u32 *)target_02253194) != 0; i = (int *)(*(u32 *)target_02253194) )
  {
    (*(u32 *)target_02253194) = i[3];
    DWC_Free(4, i[1], i[2]);
    DWC_Free(4, (int)i, 0);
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
    DWCi_ICONlEnd();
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
    DWCi_ChangeScene((int *)0x0223a5fcu);
    DWCi_TSKlDelete(0, (void *)a1);
  }
}

