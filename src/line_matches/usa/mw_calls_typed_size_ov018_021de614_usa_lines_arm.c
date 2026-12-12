/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMusicTrackPanAndPitch_021de614 ov018_021de614_usa_lines
#define NNS_SndPlayerSetVolume target_0208c368
#define SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define _s32_div_f target_020b3f68
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
typedef signed char s8;

extern int NNS_SndArcPlayerStartSeqArcEx();
extern u8 target_021fb120[];
extern u8 target_021fb128[];
extern unsigned long long _s32_div_f();
extern void NNS_SndPlayerSetVolume();
extern void SndPlayerSetTrackPan();
extern void NNS_SndPlayerSetTempoRatio();

void  UpdateMusicTrackPanAndPitch_021de614(int a1, int a2, int a3, unsigned char a4, void *a5, int a6, unsigned char a7)
{
  unsigned char *v7; 
  unsigned short v9; 

  v7 = (unsigned char *)(a1 + 7 + 276 * a2);
  NNS_SndArcPlayerStartSeqArcEx(a5, a6, -1, -1, 6, a4 + 14 * v7[270]);
  if ( a7 != 0 )
  {
    NNS_SndPlayerSetVolume(a5, 127);
    SndPlayerSetTrackPan((void **)a5, 0xFFFF, 0);
  }
  else
  {
    NNS_SndPlayerSetVolume(a5, ((u8 *)target_021fb128)[v7[260]]);
    SndPlayerSetTrackPan((void **)a5, 0xFFFF, ((s8 *)target_021fb120)[v7[265]]);
  }
  v9 = _s32_div_f((10 * a3 + 60) << 8, 120);
  NNS_SndPlayerSetTempoRatio(a5, v9);
}

