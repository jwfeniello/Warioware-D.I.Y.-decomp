/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureSceneMode ov012_021e6d6c_usa_ConfigureSceneMode
#define RequestSceneMode target_02002298
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_0219f010[], target_020c0b55, target_020c0b56, target_021a2b67,
    target_021a2b68;
extern int target_021a2b94, target_021a2b98, target_021a2c60, target_021a2ca8,
    target_021a2cb0;
void RequestSceneMode(void *, int);
}

extern "C" void ConfigureSceneMode(u8 *s) {
  RequestSceneMode(*(void **)(s + 16), 4);
  target_021a2b94 = 0;
  target_021a2c60 = 2;
  target_020c0b55 = 1;
  switch (target_021a2cb0) {
  case 0: {
    int sel = 1;
    target_021a2b67 = 0;
    target_021a2b68 = target_020c0b56 = 0;
    if (target_021a2ca8)
      sel = 2;
    target_021a2b98 = sel;
    break;
  }
  case 1:
    target_021a2b67 = 1;
    target_020c0b56 = 1;
    target_021a2b68 = 1;
    target_021a2b98 = 3;
    break;
  }
  target_0219f010[0xd3] = 0;
}
