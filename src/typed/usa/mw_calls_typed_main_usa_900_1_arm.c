/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructTextKeyboardScene main_0203d70c_usa_typed
#define DestructWidget_02012898 target_02012898
#define DestructWidgetList_02012908 target_02012908
#define DestroyArray target_020b6020
#define DestructWidgetList_02011b80 target_02011b80
#define DestroySoundHandle target_02005b70
#define ReleaseTextKeyboardResources target_0203dc58
/* NAMES END */
typedef unsigned int u32;

extern int ** DestructWidgetList_02011b80();
extern int ** DestructWidgetList_02012908();
extern int DestroySoundHandle();
extern int DestructWidget_02012898();
extern void ReleaseTextKeyboardResources();
extern void DestroyArray();

int ** DestructTextKeyboardScene(int **a1)
{
  *a1 = (int *)0x20c1d70u;
  ReleaseTextKeyboardResources(a1);
  DestroySoundHandle((int)(a1 + 9838));
  DestructWidget_02012898((int)(a1 + 9733));
  DestructWidget_02012898((int)(a1 + 9641));
  DestructWidget_02012898((int)(a1 + 9549));
  DestroyArray((int)(a1 + 8813), 8, 368, 0x02012898u);
  DestructWidgetList_02012908(a1 + 8759);
  DestructWidgetList_02012908(a1 + 8705);
  DestructWidget_02012898((int)(a1 + 8613));
  DestructWidget_02012898((int)(a1 + 8521));
  DestroyArray((int)(a1 + 58), 91, 372, 0x0203d6e4u);
  DestructWidgetList_02011b80(a1);
  return a1;
}

