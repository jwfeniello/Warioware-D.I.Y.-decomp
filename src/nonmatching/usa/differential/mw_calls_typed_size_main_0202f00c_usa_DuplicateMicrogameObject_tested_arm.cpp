typedef unsigned char u8;
struct Object{u8 size,active;char name[20];u8 rest[114];};struct Game{u8 header[0xb104];Object objects[15];};
extern "C" {int target_02030964(Game*,int),target_02031458(Game*,int,int),target_0203187c(Game*,char*,int);unsigned target_02031188(Game*,int),target_0203135c(Game*);void target_0202ea98(Game*,int,int),target_02031964(Game*,char*,char*,int),target_0209561c(void*,int,int),target_0202f5e8(Game*,int,int,int,int,int,int,int);}




extern "C" int main_0202f00c_usa_DuplicateMicrogameObject(Game* game,int src,int dst){if(src<0||src>=15)return 0;if(dst<0||dst>=15)return 0;if(!target_02030964(game,src))return 0;if(target_02030964(game,dst))return 0;unsigned need=target_02031188(game,src);if(need>target_0203135c(game))return 0;target_0202ea98(game,dst,(*((Object*)game->objects+src)).size);Object* dest=game->objects+dst;target_02031964(game,(*((Object*)game->objects+src)).name,dest->name,1);for(int i=0;i<15;i++){if(!target_0203187c(game,dest->name,dst))break;target_02031964(game,((Object*)((u8*)game+0xb104+dst*136))->name,((Object*)((u8*)game+0xb104+dst*136))->name,1);}target_0209561c((u8*)game+0xbb89+dst*720,0,720);{int i=0;if(i<4){do{if(target_02031458(game,src,i))target_0202f5e8(game,src,dst,i,i,0,0,0);i++;}while(i<4);}}return 1;}