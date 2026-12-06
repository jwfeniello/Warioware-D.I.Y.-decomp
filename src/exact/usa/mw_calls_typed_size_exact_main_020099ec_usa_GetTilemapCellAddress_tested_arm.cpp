typedef unsigned char u8;typedef unsigned short u16;struct Tilemap{int pad;u8* data;u16 reserved,width,height,format;};struct Screen{u16 width,height,color,format;unsigned bytes;u8 tiles[1];};extern "C"{void* target_02001304(const char*,int),*target_02002730(unsigned,int);void target_0200274c(void*),target_02095860(void*,void*),target_020885a0(void*,Screen**),target_02008cb4(Tilemap*,u16,u16),target_02008f1c(Tilemap*,int,void*,int,unsigned);}

#define BPP (map->format == 1 ? 1 : 2)
extern "C" u8 *main_020099ec_usa_GetTilemapCellAddress(Tilemap *map, unsigned x, unsigned y) {
  if (map->width <= 32)
    return map->data + x * BPP + (y * BPP) * map->width;
  if (map->width / 32 <= x / 32) {
    unsigned h = map->height;
    return map->data + (x % 32) * BPP + (y * BPP) * (map->width % 32) + (x / 32) * (BPP * (h * 32));
  }
  {
    unsigned h = map->height;
    return map->data + (x % 32) * BPP + (y * BPP) * 32 + (x / 32) * (BPP * (h * 32));
  }
}
