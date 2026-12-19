/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnterMainMenu ov001_021de9b8_usa_call
#define ResumeMainMenu ov001_021dea78_usa_call
#define RequestSceneModeOfButton ov001_021e0120_usa_call
#define PlayMusicOnce target_02005f30
#define LoadScreenSoundGroup target_0200604c
#define SetUpMainMenu target_021deaa4
#define RequestSceneMode target_02002298
#define ResetMenuSoundState target_02005f8c
#define StartSceneBase target_0203566c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int RequestSceneMode();
extern int PlayMusicOnce();
extern int ResetMenuSoundState();
extern int LoadScreenSoundGroup();
extern int StartSceneBase();
extern int SetUpMainMenu();

int  EnterMainMenu(int a1)
{
  *(u32 *)0x21a2b88u = 0;
  StartSceneBase();
  SetUpMainMenu(a1);
  LoadScreenSoundGroup(0x20ca010u, 11);
  return PlayMusicOnce(0x20ca010u, 0x14fu);
}

int  ResumeMainMenu(int a1)
{
  SetUpMainMenu(a1);
  LoadScreenSoundGroup(0x20ca010u, 11);
  return PlayMusicOnce(0x20ca010u, 0x14fu);
}

int  RequestSceneModeOfButton(int a1, int a2)
{
  ResetMenuSoundState(0x20ca010u, 16);
  return RequestSceneMode(*(u32 *)(a1 + 16), *(unsigned char *)(a2 + 188));
}
