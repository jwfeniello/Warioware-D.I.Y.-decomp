/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSceneSprite main_020322c4_usa_InitSceneSprite
#define ConstructWidget_0200dc94 target_0200dc94
/* NAMES END */
typedef unsigned char u8;
struct SpriteFlags {
  u8 reserved : 4, a : 1, b : 1, c : 1, active : 1;
};
extern "C" {
extern u8 target_020c0e58[];
void ConstructWidget_0200dc94(u8 *);
}

extern "C" u8 *InitSceneSprite(u8 *sprite) {
  ConstructWidget_0200dc94(sprite);
  *(u8 **)sprite = target_020c0e58;
  *(int *)(sprite + 0xc8) = 0;
  *(u8 *)(sprite + 0xcc) = 0;
  *(int *)(sprite + 0xd0) = 24;
  *(short *)(sprite + 0xd4) = 3;
  *(short *)(sprite + 0xd6) = 768;
  *(short *)(sprite + 0xd8) = 0;
  *(int *)(sprite + 0xdc) = 1;
  *(int *)(sprite + 0xe0) = 0;
  *(int *)(sprite + 0xe4) = 0;
  *(int *)(sprite + 0xe8) = 0;
  *(u8 *)(sprite + 0xec) = 0;
  *(int *)(sprite + 0xf0) = 1;
  *(int *)(sprite + 0xf4) = -1;
  *(int *)(sprite + 0xf8) = 0;
  *(short *)(sprite + 0xfc) = 0;
  *(short *)(sprite + 0xfe) = 0;
  *(u8 *)(sprite + 0x101) = 0;
  *(u8 *)(sprite + 0x102) = 0;
  *(u8 *)(sprite + 0x103) = 0;
  *(int *)(sprite + 0x104) = 0;
  *(int *)(sprite + 0x108) = 0;
  ((SpriteFlags *)(sprite + 0x20))->active = 1;
  ((SpriteFlags *)(sprite + 0x20))->a = 0;
  ((SpriteFlags *)(sprite + 0x20))->b = 0;
  *(int *)(sprite + 0x10c) = 0;
  *(int *)(sprite + 0x110) = 0;
  *(int *)(sprite + 0x114) = 0;
  return sprite;
}
