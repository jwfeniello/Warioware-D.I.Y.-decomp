/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define swap_byte main_02071460_usa_call
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

char * main_020531cc_usa_body(char *result, char *a2)
{
  char v2;

  v2 = *result;
  *result = *a2;
  *a2 = v2;
  return result;
}

char * swap_byte(char *result, char *a2)
{
  char v2;

  v2 = *result;
  *result = *a2;
  *a2 = v2;
  return result;
}
