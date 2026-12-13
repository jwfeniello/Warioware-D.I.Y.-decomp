/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructMenuWidget main_0203aa6c_usa_typed
#define InitSceneScriptControls main_02039d9c_usa_typed
#define DestructWidget_02012898 target_02012898
#define DestroyArray target_020b6020
#define DestructImageBuffer target_01ff81fc
#define DestructDisplayContainerBase target_02011b80
#define DestroySoundHandle target_02005b70
#define ReleaseKeyboardSprites target_0203b2e8
#define SetUpTutorialBalloon target_020440cc
/* NAMES END */
typedef unsigned int u32;

extern int ** DestructDisplayContainerBase();
extern int DestroySoundHandle();
extern int DestructWidget_02012898();
extern void * DestructImageBuffer();
extern void ReleaseKeyboardSprites();
extern void SetUpTutorialBalloon();
extern void DestroyArray();

int ** DestructMenuWidget(int **a1)
{
  *a1 = (int *)0x20c1b7cu;
  ReleaseKeyboardSprites(a1);
  DestructWidget_02012898((int)(a1 + 11480));
  DestructWidget_02012898((int)(a1 + 11388));
  DestructWidget_02012898((int)(a1 + 11296));
  DestructWidget_02012898((int)(a1 + 11204));
  DestructWidget_02012898((int)(a1 + 11112));
  DestructWidget_02012898((int)(a1 + 11020));
  DestroyArray((int)(a1 + 7708), 36, 368, 0x02012898u);
  DestructWidget_02012898((int)(a1 + 7616));
  DestroyArray((int)(a1 + 6696), 10, 368, 0x02012898u);
  DestroyArray((int)(a1 + 6420), 3, 368, 0x02012898u);
  DestroyArray((int)(a1 + 440), 65, 368, 0x02012898u);
  DestroySoundHandle((int)(a1 + 438));
  DestroyArray((int)(a1 + 78), 36, 40, 0x01ff81fcu);
  DestructImageBuffer(a1 + 68);
  DestructImageBuffer(a1 + 58);
  DestructDisplayContainerBase(a1);
  return a1;
}

void  InitSceneScriptControls(void *a1)
{
  SetUpTutorialBalloon((char *)a1 + 3804, *((u32 *)a1 + 70), *((u32 *)a1 + 71), 0);
}

