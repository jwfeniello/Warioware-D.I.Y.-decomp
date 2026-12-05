typedef unsigned char u8;struct Animation{u8 active,pad[27];};struct Object{u8 size,active;char name[20];Animation animation[4];u8 reserved[2];};
struct Game{u8 pad[0xb104];Object objects[15];};
extern "C" {extern char target_021a2760[];int target_02030964(Game*,signed char),target_0203187c(Game*,char*,int);unsigned target_0203135c(Game*),target_020ab40c(const char*);char* target_0200c3cc(void*,int);void target_02031964(Game*,char*,char*,int),target_0202d610(u8*,unsigned,unsigned,unsigned);}



extern "C" int main_0202ea98_usa_CreateMicrogameObject(Game* game,int index,int size){if(index<0||index>=15)return 0;
unsigned char valid=size>=0 && size<4?1:0;if(!(valid==1))return 0;
if(target_02030964(game,index))return 0;int side=size+1;
if(target_0203135c(game)<(unsigned short)(side*side))return 0;
Object& object=game->objects[index];object.active=1;object.size=size;
target_02031964(game,target_0200c3cc(target_021a2760,37),object.name,1);
for(int i=0;i<15;++i){if(!target_0203187c(game,object.name,index))break;Object* entry=game->objects+index;((u8*)entry)[target_020ab40c(entry->name)+1]++;}
for(int n=0;n<6;++n){
for(int i=0;i<6;++i){target_0202d610(((u8*)((u8*)(u8*)game+0xbb89+index*720+n*120)+i*8),0,4,0);target_0202d610(((u8*)((u8*)(u8*)game+0xbb89+index*720+n*120)+i*8),52,2,0);}
for(int i=0;i<6;++i){u8* entry=(u8*)game+0xbbb9+index*720+n*120+i*12;target_0202d610(entry,0,4,0);target_0202d610(entry,68,2,0);}}
for(int i=0;i<4;++i)object.animation[i].active=0;return 1;}