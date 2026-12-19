/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define Crc8UpdateTable main_020a6200_usa_body
#define Crc32UpdateTable main_020a62fc_usa_body
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

int  Crc8UpdateTable(int result, char *a2, char *a3, unsigned int a4)
{
  char v4;
  unsigned int i;
  char v6;

  v4 = *a2;
  for ( i = 0; i < a4; v4 = *(u8 *)(result + (unsigned char)(v4 ^ v6)) )
  {
    v6 = *a3++;
    ++i;
  }
  *a2 = v4;
  return result;
}

int  Crc32UpdateTable(int result, unsigned int *a2, char *a3, unsigned int a4)
{
  unsigned int v4;
  unsigned int i;
  char v6;

  v4 = *a2;
  for ( i = 0; i < a4; v4 = *(u32 *)(result + 4 * (unsigned char)(v4 ^ v6)) ^ (v4 >> 8) )
  {
    v6 = *a3++;
    ++i;
  }
  *a2 = v4;
  return result;
}
