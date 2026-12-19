/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsiXmlUtilParseElement target_02055260
/* NAMES END */

typedef int s32;

typedef int bool;
typedef unsigned char undefined;
extern s32 gsiXmlUtilParseElement();

int main_0205511c_usa_ghidra(undefined *arg0,int arg1,int arg2)

{
  int iVar1;
  int iStack_1c;
  
  iStack_1c = 0;
  if (0 < arg2) {
    do {
      iVar1 = gsiXmlUtilParseElement(arg0,arg1,arg2,(undefined *)&iStack_1c,-1);
      if (iVar1 == 0) {
        return 0;
      }
    } while (iStack_1c < arg2);
  }
  return 1;
}

