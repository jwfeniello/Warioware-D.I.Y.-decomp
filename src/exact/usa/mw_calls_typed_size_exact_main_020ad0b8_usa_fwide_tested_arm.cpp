/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FileSetOrientation main_020ad0b8_usa_fwide
/* NAMES END */
#pragma optimize_for_size off
typedef unsigned char u8;typedef unsigned int u32;
struct Flags {unsigned a:7,kind:3,orientation:2,rest:20;};struct File {unsigned handle;Flags flags;};
extern "C" int FileSetOrientation(File *f,int mode){
 int res;
 if(!f || !f->flags.kind)return 0;
 switch(f->flags.orientation){
 case 0:
  if(mode>0)f->flags.orientation=2;
  else if(mode<0)f->flags.orientation=1;
  res=mode;break;
 case 2:res=1;break;
 case 1:res=-1;break;
 }
 return res;
}
