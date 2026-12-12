/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartPendingConnectionOp main_02023ab0_usa_ast
#define MarkConnectionStateDone target_02023a14
#define SetPendingConnectionOp target_020239a8
#define SetPendingFlagFC6 target_02025320
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;

s32 target_02215a34(s32 *, u32 *);
s32 target_02215b30(void);
void SetPendingConnectionOp(u8 *, s32);
void MarkConnectionStateDone(u8 *);
void SetPendingFlagFC6(void *);

void StartPendingConnectionOp(u8 *arg0)
{
  s32 sp4;
  u32 sp0;
  s32 temp_r0_2;
  s32 var_r4;
  s32 temp_r0;
  s8 var_r0;
  s8 var_r2;
  s32 var_r6;
  if ((*((s32 *) (((u8 *) arg0) + 0xF84))) != 0)
  {
    MarkConnectionStateDone(arg0);
    return;
  }
  var_r4 = 0;
  var_r6 = 0;
  sp4 = 0;
  sp0 = 0;
  temp_r0 = target_02215a34(&sp4, &sp0);
  if (temp_r0 != 0)
  {
    var_r4 = 1;
    switch (sp0)
    {
      default:
        break;

      case 0:

      case 1:
        target_02215b30();
        break;

      case 2:
        var_r6 = 1;
        break;

      case 4:
        var_r6 = 1;
        break;

      case 5:
        var_r6 = 1;
        break;

      case 3:

      case 6:
        *((u8 *) (((u8 *) arg0) + 0xF8D)) = 1U;
        *((s8 *) (((u8 *) arg0) + 0xFBC)) = 0;
        var_r6 = 2;
        break;

      case 7:
        var_r6 = 3;
        break;

    }

  }
  else
  {
    temp_r0_2 = *((s32 *) (((u8 *) arg0) + 0xF88));
    if (temp_r0_2 != 0)
    {
      var_r4 = 1;
      switch (temp_r0_2)
      {
        case 4:
          *((u8 *) (((u8 *) arg0) + 0xF8D)) = 1U;
          *((s8 *) (((u8 *) arg0) + 0xFBC)) = 0;
          sp4 = 0;
          sp0 = 6;
          var_r6 = 4;
          break;

        case 5:
          sp4 = 0;
          sp0 = 7;
          var_r6 = 5;
          break;

        default:
          var_r6 = 1;
          break;

      }

    }
  }
  if (var_r4 != 0)
  {
    if ((*((u8 *) (((u8 *) arg0) + 0xF8D))) == 0)
    {
      var_r0 = 1;
    }
    else
    {
      var_r0 = 0;
    }
    *((s8 *) (((u8 *) arg0) + 0xF8C)) = var_r0;
    if (var_r6 != 0)
    {
      *((s32 *) (((u8 *) arg0) + 0xF90)) = temp_r0;
      *((s32 *) (((u8 *) arg0) + 0xF94)) = sp4;
      *((u32 *) (((u8 *) arg0) + 0xF98)) = sp0;
      if (!((var_r6 != 2) && (var_r6 != 4)))
      {
        var_r2 = 1;
      }
      else
      {
        var_r2 = 0;
      }
      *((s8 *) (((u8 *) arg0) + 0xF8F)) = var_r2;
      SetPendingConnectionOp(arg0, var_r6);
      MarkConnectionStateDone(arg0);
      SetPendingFlagFC6(arg0);
      *((s8 *) (((u8 *) arg0) + 0xFC7)) = 0;
    }
  }
}

