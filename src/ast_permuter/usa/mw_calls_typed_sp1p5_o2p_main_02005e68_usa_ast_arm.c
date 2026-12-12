/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeSoundDataBuffers main_02005e68_usa_ast
#define FreeHeapLocked target_0200274c
#define ReleaseHandle_0208dba4 target_0208dba4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

void FreeHeapLocked(void);
void ReleaseHandle_0208dba4(s32 *);

void FreeSoundDataBuffers(void *arg0)
{
  s32 *temp_r0;
  s32 var_r4;
  void *temp_r0_2;
  void *temp_r8;
  var_r4 = 0;
  do
  {
    temp_r8 = (arg0 + (var_r4 * 4)) + 0xD5030;
    temp_r0 = *((s32 **) (((u8 *) temp_r8) + 4));
    if (temp_r0 != 0)
    {
      ReleaseHandle_0208dba4(temp_r0);
    }
    temp_r0_2 = arg0;
    temp_r0_2 = temp_r0_2 + (var_r4 * 4);
    *((s32 **) (((u8 *) temp_r8) + 4)) = 0;
    if ((*((s32 *) (((u8 *) temp_r0_2) + 0xD4000))) != 0)
    {
      FreeHeapLocked();
      *((s32 *) (((u8 *) temp_r0_2) + 0xD4000)) = 0;
    }
    var_r4 += 1;
  }
  while (var_r4 < 2);
}

