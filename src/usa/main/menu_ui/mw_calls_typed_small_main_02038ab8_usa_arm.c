/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSelectionPromptMessage main_02038ab8_usa_call
#define OpenObjectFrameCopyPrompt_02038b48 main_02038b48_usa_call
#define ClearTopScreenTilemap main_02038c68_usa_call
#define ScrollHelpTextAtNormalSpeed main_02038d58_usa_call
#define InitSceneMessageWindow main_02038de4_usa_call
#define ResetPromptText main_02039548_usa_call
#define SetPromptTextImmediate main_02039814_usa_call
#define ResetEditorIdleTimer main_02039d3c_usa_body
#define ConstructSavingWindow main_02039e10_usa_call
#define DoNothing_0203a400 main_0203a400_usa_call
#define DoNothing_0203a404 main_0203a404_usa_call
#define DoNothing_0203a408 main_0203a408_usa_call
#define DoNothing_0203a40c main_0203a40c_usa_call
#define DoNothing_0203a410 main_0203a410_usa_call
#define DoNothing_0203a414 main_0203a414_usa_call
#define DoNothing_0203a418 main_0203a418_usa_call
#define DoNothing_0203a41c main_0203a41c_usa_call
#define ResetKeyboardResult main_0203b330_usa_body
#define SetKeyboardText main_0203b350_usa_call
#define SetKeyboardTypedText main_0203b390_usa_call
#define SetPromptLayout target_02038880
#define DrawKeyboardText target_0203c5c4
#define ClearKeyboardCells target_0203c69c
#define ClearKeyboardText target_0203ca04
#define LoadKeyboardText target_0203caa0
#define ClearSequenceCounter target_02001c34
#define FillTilemapSequence target_02009770
#define GetMessageString target_0200c3cc
#define ConstructSprite target_02011718
#define SetupHelpTextLayer target_02016fe4
#define ScrollHelpText target_02017100
#define RestartHelpText target_02017330
#define ShowMessageBarText target_02039324
#define ShowTimedBarText target_0203956c
#define UpdateKeyboardOkButton target_0203c970
#define ClearKeyboardTypedText target_0203ca54
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int ClearSequenceCounter();
extern int FillTilemapSequence();
extern int GetMessageString();
extern int ConstructSprite();
extern int SetupHelpTextLayer();
extern int ScrollHelpText();
extern int RestartHelpText();
extern int SetPromptLayout();
extern int ShowMessageBarText();
extern int ShowTimedBarText();
extern int DrawKeyboardText();
extern int ClearKeyboardCells();
extern int UpdateKeyboardOkButton();
extern int ClearKeyboardText();
extern int ClearKeyboardTypedText();
extern int LoadKeyboardText();

int  ShowSelectionPromptMessage(int a1, int a2, int a3, short a4)
{
  int v7;

  v7 = GetMessageString((int)0x21a2760u, a2);
  return SetPromptLayout(
           a1,
           2,
           4,
           28,
           16,
           3,
           12,
           26,
           6,
           a3,
           v7,
           a4,
           0,
           1,
           2,
           11,
           12);
}

int  OpenObjectFrameCopyPrompt_02038b48(int a1, int a2, int a3, short a4)
{
  return SetPromptLayout(
           a1,
           2,
           4,
           28,
           16,
           3,
           12,
           26,
           6,
           a3,
           a2,
           a4,
           0,
           1,
           2,
           11,
           12);
}

int ClearTopScreenTilemap()
{
  return FillTilemapSequence((int)0x21a0af8u, 0, 0, 816, 0x20u, 3u);
}

u32 * ScrollHelpTextAtNormalSpeed(u32 *a1)
{
  ScrollHelpText(a1 + 2233, *(u32 *)((char *)a1 + *(u32 *)(*a1 - 12) + 28));
  a1[2248] = 1;
  return a1 + 2048;
}

int  InitSceneMessageWindow(int a1, int a2)
{
  SetupHelpTextLayer((u32 *)(a1 + 8932), 37, 1, (int)0x21a0a38u, 2, 21);
  *(u32 *)(a1 + 8996) = a2;
  RestartHelpText(a1 + 8932);
  *(u8 *)(a1 + 9012) = 1;
  *(u32 *)(a1 + 9000) = *(u32 *)(a1 + 8996);
  *(u32 *)(a1 + 9016) = 0;
  return a1 + 0x2000;
}

int  ResetPromptText(int a1)
{
  ShowMessageBarText(a1, *(u32 *)(a1 + 9168));
  *(u32 *)(a1 + 9172) = 0;
  return a1 + 0x2000;
}

int  SetPromptTextImmediate(int a1, unsigned char *a2)
{
  ShowTimedBarText((u16 *)a1, a2, 0);
  *(u32 *)(a1 + 9172) = *(u32 *)(a1 + 9168);
  return a1 + 0x2000;
}

int  ResetEditorIdleTimer(int a1)
{
  int result;

  result = a1 + 0x2000;
  *(u32 *)(result + 1216) = 600;
  return result;
}

int  ConstructSavingWindow(int a1)
{
  ConstructSprite(a1);
  *(u32 *)a1 = 0x20c1844u;
  ClearSequenceCounter((u32 *)(a1 + 372));
  *(u32 *)(a1 + 368) = 0;
  *(u8 *)(a1 + 392) = 0;
  *(u32 *)(a1 + 396) = 0;
  return a1;
}

void DoNothing_0203a400(void)
{
}

void DoNothing_0203a404(void)
{
}

void DoNothing_0203a408(void)
{
}

void DoNothing_0203a40c(void)
{
}

void DoNothing_0203a410(void)
{
}

void DoNothing_0203a414(void)
{
}

void DoNothing_0203a418(void)
{
}

void DoNothing_0203a41c(void)
{
}

u8 * ResetKeyboardResult(u8 *result)
{
  result[32] &= ~0x80u;
  result[46628] = 0;
  result[46629] = 0;
  return result;
}

int  SetKeyboardText(int a1, int a2)
{
  ClearKeyboardText(a1);
  LoadKeyboardText(a1, a2);
  ClearKeyboardCells(a1);
  DrawKeyboardText(a1, 0x21a0a38u);
  return UpdateKeyboardOkButton(a1);
}

int  SetKeyboardTypedText(int a1, int a2)
{
  ClearKeyboardText(a1);
  LoadKeyboardText(a1, a2);
  ClearKeyboardTypedText(a1);
  ClearKeyboardCells(a1);
  return DrawKeyboardText(a1, 0x21a0a38u);
}
