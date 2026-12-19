/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructTutorialBalloon main_02043f0c_usa_typed
#define CopyRecordPreviewTiles main_02042790_usa_typed
#define UpdateMessageScrollPosition main_02044bfc_usa_typed
#define DestructSprite target_02012898
#define DestructDisplayContainer target_02012908
#define DestructImageBuffer target_01ff81fc
#define DestroyArray target_020b6020
#define DestructDisplayContainerBase target_02011b80
#define IsCreationHeaderValid target_0202da58
#define GetGamePreview target_0203152c
#define IsBalloonMoving target_02044aac
#define GetBalloonLeft target_02045cd4
#define FreeTextStringBuffer target_0200c05c
#define CenterSingleBalloonLine target_02045c94
#define CopyClampedBufferRange target_01ff8488
#define QueueCanvasToVram target_01ff87cc
#define ReleaseTutorialBalloon target_02044530
#define ResetBalloonPen target_02045c58
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern int ** DestructDisplayContainerBase();
extern int ** DestructDisplayContainer();
extern int DestructSprite();
extern int IsCreationHeaderValid();
extern int GetGamePreview();
extern int IsBalloonMoving();
extern int GetBalloonLeft();
extern void * DestructImageBuffer();
extern void * FreeTextStringBuffer();
extern void * CenterSingleBalloonLine();
extern void CopyClampedBufferRange();
extern void QueueCanvasToVram();
extern void ReleaseTutorialBalloon();
extern void ResetBalloonPen();
extern void DestroyArray();

int ** DestructTutorialBalloon(int **a1)
{
  *a1 = (int *)0x20c2164u;
  ReleaseTutorialBalloon(a1);
  FreeTextStringBuffer(a1 + 1252);
  DestroyArray((int)(a1 + 966), 3, 368, 0x02012898u);
  DestructDisplayContainer(a1 + 912);
  DestroyArray((int)(a1 + 728), 2, 368, 0x02012898u);
  DestructDisplayContainer(a1 + 674);
  DestructSprite((int)(a1 + 582));
  DestructSprite((int)(a1 + 490));
  DestructSprite((int)(a1 + 398));
  DestructDisplayContainer(a1 + 344);
  DestructSprite((int)(a1 + 252));
  DestructSprite((int)(a1 + 160));
  DestructDisplayContainer(a1 + 106);
  DestructImageBuffer(a1 + 84);
  DestructImageBuffer(a1 + 74);
  DestructImageBuffer(a1 + 64);
  DestructImageBuffer(a1 + 54);
  DestructDisplayContainerBase(a1);
  return a1;
}

void  CopyRecordPreviewTiles(void *a1, int a2)
{
  int v4; 

  if ( a2 != 0 && IsCreationHeaderValid((void *)a2) != 0 )
  {
    v4 = GetGamePreview(a2);
    CopyClampedBufferRange((char *)a1 + 272, 0, v4, 0, 3072);
    QueueCanvasToVram((char *)a1 + 272, *((u32 *)a1 + 54), 21504);
  }
}

void  UpdateMessageScrollPosition(void *a1)
{
  int v2; 
  int v3; 

  *((u8 *)a1 + 5120) &= ~8u;
  *((u8 *)a1 + 5107) = 0;
  if ( IsBalloonMoving(a1) == 0 && *((char *)a1 + 5105) > 0 )
  {
    v2 = 8 * *((unsigned char *)a1 + 5106) - 16;
    v3 = GetBalloonLeft(a1);
    (*(void ( **)(char *, int, int, int, int, int))(*((u32 *)a1 + 99) + 8))(
      (char *)a1 + 376,
      14,
      v3,
      4,
      v2,
      24);
  }
  ResetBalloonPen(a1);
  CenterSingleBalloonLine(a1);
}

