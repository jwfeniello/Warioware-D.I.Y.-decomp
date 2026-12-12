/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTilemapCellAddress main_020099ec_usa_GetTilemapCellAddress
#define LoadFile target_02001304
#define AllocWithFlags target_02002730
#define FreeHeapLocked target_0200274c
#define RegisterGraphicsResourceData target_02095860
#define GetNscrScreenData target_020885a0
#define AllocTilemapBuffer target_02008cb4
#define CopyGraphicsDataToVram target_02008f1c
/* NAMES END */
typedef unsigned char u8;typedef unsigned short u16;struct Tilemap{int pad;u8* data;u16 reserved,width,height,format;};struct Screen{u16 width,height,color,format;unsigned bytes;u8 tiles[1];};extern "C"{void* LoadFile(const char*,int),*AllocWithFlags(unsigned,int);void FreeHeapLocked(void*),RegisterGraphicsResourceData(void*,void*),GetNscrScreenData(void*,Screen**),AllocTilemapBuffer(Tilemap*,u16,u16),CopyGraphicsDataToVram(Tilemap*,int,void*,int,unsigned);}

#define BPP (map->format == 1 ? 1 : 2)
extern "C" u8 *GetTilemapCellAddress(Tilemap *map, unsigned x, unsigned y) {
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
