/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ExitSceneToMode17 ov013_021e1a84_usa_typed_bounded
#define gSaveManagerHigh target_021cad24
#define gMusicSong target_021a2c1c
#define RequestSceneMode target_02002298
#define InitTempoTiming target_020346e8
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern u8 target_021a2b75[];
extern u8 gMusicSong[];
extern u8 target_021a2c20[];
extern u8 gSaveManagerHigh[];
extern void RequestSceneMode();
extern void InitTempoTiming();

void  ExitSceneToMode17(void *a1)
{
  InitTempoTiming((char *)a1 + 99884, 0);
  RequestSceneMode(*((void **)a1 + 4), 17);
  (*(u32 *)target_021a2c20) = (*(u32 *)(gSaveManagerHigh + 0xb2c));
  (*(u32 *)gMusicSong) = (*(u32 *)(gSaveManagerHigh + 0xb2c)) + 256;
  (*(u8 *)target_021a2b75) = 0;
}

