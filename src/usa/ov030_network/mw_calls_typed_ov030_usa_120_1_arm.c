/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_IsError ov030_02215b50_usa_typed
/* NAMES END */
typedef unsigned int u32;

int  DWCi_IsError()
{
  return (*(u32 *)0x2252840u) != 0;
}

