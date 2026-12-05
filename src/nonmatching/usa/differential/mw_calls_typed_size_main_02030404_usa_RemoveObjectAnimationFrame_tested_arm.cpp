typedef unsigned char u8;typedef unsigned short u16;
struct Animation{u8 count,tiles[4],name[23];};struct Object{u8 size,header[21];Animation animations[4];u8 end[2];};struct Game{u8 header[0x3104];u8 art[256][128];Object objects[15];};extern "C"{int target_02030964(Game*,int),target_02031458(Game*,int,int),target_020312bc(Game*);unsigned target_0203135c(Game*);void target_02095568(int,void*,int);}
extern "C" void target_02031728(Game*);


extern "C" int main_02030404_usa_RemoveObjectAnimationFrame(Game* game,int obj,int anim,int frame){if(frame<0||frame>=4)return 0;if(target_02031458(game,obj,anim)<=1)return 0;if(target_02031458(game,obj,anim)<=frame)return 0;Animation* entry=&game->objects[obj].animations[anim];while(frame<*(u8*)((u8*)game+0xb11a+obj*136+anim*28)-1){game->objects[obj].animations[anim].tiles[frame]=game->objects[obj].animations[anim].tiles[frame+1];++frame;}game->objects[obj].animations[anim].tiles[entry->count-1]=0;--entry->count;target_02031728(game);return 1;}