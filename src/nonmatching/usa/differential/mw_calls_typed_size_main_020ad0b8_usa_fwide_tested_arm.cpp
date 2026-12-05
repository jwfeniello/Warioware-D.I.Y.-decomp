typedef unsigned char u8;typedef unsigned int u32;
struct Flags {unsigned a:7,kind:3,orientation:2,rest:20;};struct File {unsigned handle;Flags flags;};
extern "C" int main_020ad0b8_usa_fwide(File *f,int mode){
 if(!f || !f->flags.kind)return 0;
 switch(f->flags.orientation){
 case 0:if(mode>0)f->flags.orientation=2;else if(mode<=-1)f->flags.orientation=1;break;
 case 1:mode=-1;break;case 2:mode=1;break;
 }return mode;
}
