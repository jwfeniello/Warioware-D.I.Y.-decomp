/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitGameStartup main_02027c18_usa_layout_values
#define InitLidCallbacks target_02026910
#define InitGameSystems target_02027f3c
#define WaitRtcCommand_c5c0 target_0209c634
#define gRandom target_01ffe200
#define gBackupDevice target_0219f920
#define SeedMicrogameRandomState target_01ff813c
#define InitCartridgeDevice target_02006cb0
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern int InitLidCallbacks();
extern int InitGameSystems();
extern int WaitRtcCommand_c5c0();
extern u8 gRandom[];
extern u8 gBackupDevice[];
extern u8 target_021a2b3c[];
extern void SeedMicrogameRandomState();
extern void InitCartridgeDevice();

int  InitGameStartup(void *a1)
{
  int v3[3]; 

  *((u32 *)a1 + 5) = 0;
  WaitRtcCommand_c5c0(v3);
  SeedMicrogameRandomState(((void *)gRandom), v3[2] + 60 * v3[1] + 3600 * v3[0]);
  InitCartridgeDevice(((void *)gBackupDevice));
  InitLidCallbacks((int)((void *)target_021a2b3c));
  return InitGameSystems((int)a1, 0);
}
