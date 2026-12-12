/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectMenuCategoryAndRefresh ov002_021e7088_usa_typed_bounded
#define SetMenuEntryAnimationState target_021eb1ec
#define RefreshMenuEntryAndChildren target_021ea6d4
#define RefreshMenuSlotVisibility target_021e72a0
#define SelectFourOptionMenuEntry target_021e7ba8
#define SelectMenuCategory target_021e7d4c
#define SelectSingleMenuOption target_021e7f88
#define RefreshMenuEntryDisplay target_021e812c
#define SetSceneTransitionMode target_021e8fe4
#define OpenRecordTileMenu target_021e907c
#define ConfigureRecordMenuActions target_021e97e8
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 target_021a2bdc[];
extern u8 target_021a2be0[];
extern u8 target_021a2c7c[];
extern u8 target_021a2cc0[];
extern u8 target_021a2cc4[];
extern void RefreshMenuSlotVisibility();
extern void SelectFourOptionMenuEntry();
extern void SelectMenuCategory();
extern void SelectSingleMenuOption();
extern void RefreshMenuEntryDisplay();
extern void SetSceneTransitionMode();
extern void OpenRecordTileMenu();
extern void ConfigureRecordMenuActions();
extern void RefreshMenuEntryAndChildren();
extern void SetMenuEntryAnimationState();

void  SelectMenuCategoryAndRefresh(void *a1, unsigned int a2)
{
  switch ( a2 )
  {
    case 1u:
      SelectFourOptionMenuEntry(a1, (*(u32 *)target_021a2bdc), 1);
      RefreshMenuEntryAndChildren(a1, (char *)a1 + 66164);
      break;
    case 2u:
      SetMenuEntryAnimationState(a1, 1, 1);
      SelectMenuCategory(a1, (*(u32 *)target_021a2be0), 1);
      RefreshMenuEntryAndChildren(a1, (char *)a1 + 67116);
      break;
    case 3u:
      SetMenuEntryAnimationState(a1, 1, 1);
      SelectSingleMenuOption(a1, (*(u32 *)target_021a2be0), 1);
      RefreshMenuEntryAndChildren(a1, (char *)a1 + 67116);
      break;
    case 4u:
      RefreshMenuSlotVisibility(a1, 0, 0, 0);
      ConfigureRecordMenuActions(a1, 1, 1);
      RefreshMenuEntryAndChildren(a1, (char *)a1 + 68068);
      break;
    case 5u:
      SetMenuEntryAnimationState(a1, 1, 1);
      RefreshMenuEntryDisplay(a1, (*(u32 *)target_021a2c7c), (*(u32 *)target_021a2cc0), (*(u32 *)target_021a2cc4));
      break;
    case 6u:
      SetMenuEntryAnimationState(a1, 1, 1);
      SetSceneTransitionMode(a1, (*(u32 *)target_021a2c7c));
      break;
    case 7u:
      SetMenuEntryAnimationState(a1, 1, 1);
      OpenRecordTileMenu(a1, (*(u32 *)target_021a2cc4));
      break;
    default:
      return;
  }
}

