/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_ARClReadEx ov030_02241f84_usa_typed_bounded_names
#define HaltForever target_02094ec0
#define FS_OpenFile target_02098d78
#define FileResetSeekState target_02098dc0
#define archive_cmpBack target_022420ac
#define InitFileHandle target_02098a98
#define DWCi_QUElPopBack target_02242908
#define MI_UncompressLZ8 target_02095860
#define FileRead target_02098f14
/* NAMES END */
typedef unsigned int u32;

extern int HaltForever();
extern int FS_OpenFile();
extern int FileResetSeekState();
extern int archive_cmpBack();
extern int target_022438b4();
extern int target_022438d8();
extern unsigned int * InitFileHandle();
extern void * DWCi_QUElPopBack();
extern void MI_UncompressLZ8();
extern void FileRead();

int * DWCi_ARClReadEx(int *a1, unsigned int *a2, int a3)
{
  unsigned int v6; 
  int v7; 
  unsigned int v9; 
  unsigned int *v10; 
  unsigned int *v11; 
  unsigned int v12[18]; 

  DWCi_QUElPopBack(*(void **)((*(u32 *)0x22557d0u) + 132));
  InitFileHandle(v12);
  if ( FS_OpenFile(v12, (char *)a1) == 0 )
    HaltForever();
  v6 = v12[10] - v12[9];
  if ( a2 != 0 )
    *a2 = v6;
  if ( archive_cmpBack((unsigned char *)a1, (0x2251e54u), 2) != 0 )
    v7 = -4;
  else
    v7 = a3;
  v11 = (unsigned int *)target_022438b4(v6, v7);
  FileRead(v12, (int)v11, v6);
  FileResetSeekState(v12);
  if ( v7 > 0 )
    return (int *)v11;
  v9 = *v11 >> 8;
  if ( a2 != 0 )
    *a2 = v9;
  v10 = (unsigned int *)target_022438b4(v9, a3);
  MI_UncompressLZ8(v11, v10);
  target_022438d8((unsigned int *)&v11);
  return (int *)v10;
}

