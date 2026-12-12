/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallSetSceneChildVisibility main_02033590_usa_m2c
#define ProcessField116C main_020343f4_usa_m2c
#define GetSpriteTileOffsetForEngine target_020168f8
#define SetSceneChildVisibility target_0203378c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

 GetSpriteTileOffsetForEngine();
 SetSceneChildVisibility();

void CallSetSceneChildVisibility(void) {
    SetSceneChildVisibility();
}

void ProcessField116C(s32 arg0) {
    GetSpriteTileOffsetForEngine(arg0 + 0x116C);
}

