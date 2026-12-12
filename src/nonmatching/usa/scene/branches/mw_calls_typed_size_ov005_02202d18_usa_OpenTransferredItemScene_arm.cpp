/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenTransferredItemScene ov005_02202d18_usa_OpenTransferredItemScene
#define RequestSceneMode target_02002298
#define GetTransferBuffer_02202904 target_02202904
#define DoNothing_02027bb4 target_02027bb4
/* NAMES END */
typedef unsigned char u8;
struct Flag {
  u8 low : 7, active : 1;
};
extern "C" {
extern u8 target_021cad24[], target_0219f010[], target_021a2b3c[];
extern int target_021a2c24, target_020c0b70, target_021a2c44, target_021a2c54,
    target_021a2c6c, target_021a2c70, target_021a2c78, target_021a2c80,
    target_020c0b74, target_021a2cac, target_021a2c38;
void *GetTransferBuffer_02202904(u8 *, int, int *);
void DoNothing_02027bb4(), RequestSceneMode(void *, int);
}

extern "C" void OpenTransferredItemScene(u8 *s, int type) {
  *(void **)(target_021cad24 + 0xb2c) = GetTransferBuffer_02202904(s, type, 0);
  target_0219f010[0xd3] = 0;
  target_021a2b3c[5] |= 128;
  target_021a2c24 = 5;
  switch (type) {
  case 0:
    DoNothing_02027bb4();
    RequestSceneMode(*(void **)(s + 16), 19);
    target_020c0b70 = 120;
    target_021a2c44 = 0;
    target_021a2c54 = 0;
    target_021a2c6c = 0;
    target_021a2c70 = 0;
    target_021a2c78 = 0;
    target_021a2c80 = 0;
    target_020c0b74 = 0;
    target_021a2cac = 0;
    target_021a2c38 = 7;
    break;
  case 1:
    RequestSceneMode(*(void **)(s + 16), 25);
    break;
  case 2:
    RequestSceneMode(*(void **)(s + 16), 27);
    break;
  }
}