/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DoNothing_021f5ba0 ov018_021f5ba0_usa_call
#define DestructSoundTransferPanel ov018_021f7da0_usa_call
#define DestructSoundTransferPanelDeleting_021f7eac ov018_021f7eac_usa_call
#define HideSoundOptionControls ov018_021f99f8_usa_call
#define DestructDisplayContainer target_02012908
#define DestroyArray target_020b6020
#define SetControlVisibility target_0200ea20
#define DestructTilemap target_02008c44
#define DestructDisplayContainerBase target_02011b80
#define ReleaseSongGeneratorPanel target_021f8528
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int OperatorDelete_02002878();
extern int DestructTilemap();
extern int SetControlVisibility();
extern int DestructDisplayContainerBase();
extern int DestructDisplayContainer();
extern int DestroyArray();
extern int ReleaseSongGeneratorPanel();

void DoNothing_021f5ba0(void)
{
}

u32 * DestructSoundTransferPanel(u32 *a1)
{
  *a1 = 0x220c528u;
  ReleaseSongGeneratorPanel();
  DestroyArray(a1 + 2835, 6, 368, 0x2012898u);
  DestructDisplayContainer(a1 + 2781);
  DestroyArray(a1 + 2505, 3, 368, 0x2012898u);
  DestructDisplayContainer(a1 + 2451);
  DestroyArray(a1 + 2175, 3, 368, 0x2012898u);
  DestructDisplayContainer(a1 + 2121);
  DestroyArray(a1 + 1293, 9, 368, 0x2012898u);
  DestructDisplayContainer(a1 + 1239);
  DestroyArray(a1 + 687, 6, 368, 0x2012898u);
  DestructDisplayContainer(a1 + 633);
  DestroyArray(a1 + 173, 5, 368, 0x2012898u);
  DestructDisplayContainer(a1 + 119);
  DestructDisplayContainer(a1 + 65);
  DestructTilemap(a1 + 59);
  DestructDisplayContainerBase(a1);
  return a1;
}

u32 * DestructSoundTransferPanelDeleting_021f7eac(u32 *a1)
{
  *a1 = 0x220c528u;
  ReleaseSongGeneratorPanel();
  DestroyArray(a1 + 2835, 6, 368, 0x2012898u);
  DestructDisplayContainer(a1 + 2781);
  DestroyArray(a1 + 2505, 3, 368, 0x2012898u);
  DestructDisplayContainer(a1 + 2451);
  DestroyArray(a1 + 2175, 3, 368, 0x2012898u);
  DestructDisplayContainer(a1 + 2121);
  DestroyArray(a1 + 1293, 9, 368, 0x2012898u);
  DestructDisplayContainer(a1 + 1239);
  DestroyArray(a1 + 687, 6, 368, 0x2012898u);
  DestructDisplayContainer(a1 + 633);
  DestroyArray(a1 + 173, 5, 368, 0x2012898u);
  DestructDisplayContainer(a1 + 119);
  DestructDisplayContainer(a1 + 65);
  DestructTilemap(a1 + 59);
  DestructDisplayContainerBase(a1);
  OperatorDelete_02002878(a1);
  return a1;
}

int  HideSoundOptionControls(int a1)
{
  SetControlVisibility(a1 + 476, 0);
  SetControlVisibility(a1 + 2532, 0);
  SetControlVisibility(a1 + 4956, 0);
  SetControlVisibility(a1 + 8484, 0);
  SetControlVisibility(a1 + 9804, 0);
  return SetControlVisibility(a1 + 11124, 0);
}
