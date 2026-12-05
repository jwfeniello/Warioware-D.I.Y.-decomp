typedef unsigned char u8; typedef unsigned short u16;
struct Animation {u8 frameCount;u8 frames[4];char name[23];};
struct ArtObject {u8 size;u8 header[21];Animation animation[4];u8 tail[2];};
struct GameArt {u8 prefix[0xb104];ArtObject objects[15];};
extern "C"{int target_02030964(GameArt*,int),target_02031458(GameArt*,int,int),target_020312bc(GameArt*);unsigned target_0203135c(GameArt*);void target_02095568(unsigned,void*,unsigned),target_02031728(GameArt*);
extern u8 target_021a2760[]; const char* target_0200c3cc(void*,int);void target_02031a70(GameArt*,const char*,char*,int);int target_020318e8(GameArt*,char*,int,int),target_020ab40c(const char*);void target_0202e5d4(ArtObject*,int,int);int target_0202eed8(GameArt*,int,int);}




extern "C" int main_0202eed8_usa_AppendAnimationFrame(GameArt* art,int object,int animation){if(object<0 || object>=15)return 0;if(animation<0 || animation>=4)return 0;if(!target_02030964(art,object))return 0;u16 tiles=(u16)(((&art->objects[object])->size+1)*((unsigned)(&art->objects[object])->size+1));if(target_0203135c(art)<tiles)return 0;if(target_02031458(art,object,animation)>=4)return 0;int start=target_020312bc(art);((Animation*)&(&art->objects[object])->animation[animation])->frames[target_02031458(art,object,animation)]=start;target_02095568(0,(u8*)art+0x3104+start*128,tiles*128);++((Animation*)&(&art->objects[object])->animation[animation])->frameCount;return 1;}