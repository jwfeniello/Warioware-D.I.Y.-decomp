/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WCM_SearchAsync target_02084f54
/* NAMES END */

typedef unsigned char u8;

typedef unsigned int uint;
typedef int bool;
typedef unsigned char undefined;
extern u8 target_0224bc40[];
extern void WCM_SearchAsync();

void ov030_0220e770_usa_ghidra(undefined *arg0,int arg1,int arg2,int arg3)

{
  if (0xc < arg2) {
    arg2 = 0xc;
  }
  WCM_SearchAsync((int)arg0,arg1,arg3 | *(uint *)(&(*(u8 *)target_0224bc40) + arg2 * 4));
  return;
}

