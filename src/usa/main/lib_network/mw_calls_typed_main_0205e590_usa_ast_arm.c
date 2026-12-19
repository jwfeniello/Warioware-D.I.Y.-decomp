/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define strncmp target_020ab684
#define strstr target_020ab7b4
#define gpiCallErrorCallback target_02061350
#define str_final_020c4988 target_020c4988
#define gsPlatformUtil_msleep target_020506bc
#define MemCopyBytes target_020a8c44
#define MemMove target_020a8c64
#define str_There_was_an_error_reading_from_the_server_020c495c target_020c495c
#define str_Out_of_memory_020c4990 target_020c4990
#define str_The_server_has_closed_the_connection target_020c49c8
#define str_bsi target_020c49c0
#define str_ka_final target_020c49f0
#define current_time target_02050664
#define gpiProcessRecvBuddyMessage target_0205eb30
#define gpiProcessRecvBuddyStatusInfo target_0205f760
#define gpiRecvToBuffer target_02060e18
#define gpiSendFromBuffer target_02060f68
#define gpiFindOperationByID target_02065750
#define gpiOperationsAreBlocking target_0206579c
#define gpiProcessOperation target_020657d8
#define gpiCheckForError target_02069ee4
#define gpiValueForKey target_02069fbc
#define StrToLongBase10 target_020ad0a4
#define gsirealloc target_02051214
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

M2C_UNK gsPlatformUtil_msleep();
M2C_UNK gpiCallErrorCallback();
M2C_UNK target_02063a80();
M2C_UNK target_0206a23c();
M2C_UNK target_0206a260();
M2C_UNK MemCopyBytes();
M2C_UNK MemMove();
extern M2C_UNK target_020c4958;
extern M2C_UNK str_There_was_an_error_reading_from_the_server_020c495c;
extern M2C_UNK str_Out_of_memory_020c4990;
extern M2C_UNK str_The_server_has_closed_the_connection;
extern s8 str_final_020c4988;
extern s8 target_020c49a0;
extern s8 target_020c49a8;
extern s8 target_020c49b0;
extern s8 target_020c49b8;
extern s8 str_bsi;
extern s8 str_ka_final;
s32 current_time();
s32 gpiProcessRecvBuddyMessage();
s32 gpiProcessRecvBuddyStatusInfo();
s32 gpiRecvToBuffer();
s32 gpiSendFromBuffer();
s32 gpiFindOperationByID();
s32 gpiOperationsAreBlocking();
s32 gpiProcessOperation();
s32 gpiCheckForError();
s32 gpiValueForKey();
s32 strncmp();
s32 StrToLongBase10();
s8 * gsirealloc();
s8 * strstr();
void target_02060b9c();

s32 main_0205e590_usa_ast(s32 **arg0)
{
  void *sp10;
  s32 spC;
  s32 sp8;
  s32 *temp_r8;
  s32 temp_r0;
  s32 temp_r0_10;
  s32 temp_r0_2;
  s32 temp_r0_3;
  s32 temp_r0_4;
  s32 temp_r0_5;
  s32 temp_r0_8;
  s32 temp_r9;
  s32 var_r1;
  s8 *temp_r0_7;
  s8 *temp_r0_9;
  s8 *temp_r10;
  s8 *temp_r10_2;
  s8 *temp_r1;
  s32 temp_r0_6;
  s8 *var_r10;
  sp8 = 0;
  temp_r8 = *arg0;
  temp_r9 = current_time();
  loop_1:
  target_02063a80(arg0, ((u8 *) temp_r8) + 0x210);

  if (((s32) (*((s32 *) (((u8 *) temp_r8) + 0x218)))) > 0)
  {
    *((s32 *) (((u8 *) temp_r8) + 0x630)) = temp_r9;
  }
  temp_r0_5 = gpiSendFromBuffer(arg0, *((s32 *) (((u8 *) temp_r8) + 0x1F0)), ((u8 *) temp_r8) + 0x210, &sp8, 1, &target_020c4958);
  if (temp_r0_5 != 0)
  {
    return temp_r0_5;
  }
  temp_r0_4 = gpiRecvToBuffer(arg0, *((s32 *) (((u8 *) temp_r8) + 0x1F0)), ((u8 *) temp_r8) + 0x1F8, &spC, &sp8, &target_020c4958);
  if (temp_r0_4 != 0)
  {
    if (temp_r0_4 != 3)
    {
      return temp_r0_4;
    }
    target_0206a23c(arg0, 5, &str_There_was_an_error_reading_from_the_server_020c495c);
    gpiCallErrorCallback(arg0, 3, 1);
    return 3;
  }
  var_r10 = strstr(*((s8 **) (((u8 *) temp_r8) + 0x1F8)), &str_final_020c4988);
  if (var_r10 != 0)
  {
    loop_11:
    *((s32 *) (((u8 *) temp_r8) + 0x630)) = temp_r9;

    *var_r10 = 0;
    var_r1 = var_r10 - (*((s8 **) (((u8 *) temp_r8) + 0x1F8)));
    spC = var_r1;
    if (var_r1 > ((s32) (*((s32 *) (((u8 *) temp_r8) + 0x20C)))))
    {
      if (var_r1 < 0x800)
      {
        var_r1 = 0x800;
      }
      temp_r0_6 = (*((u32 *) (((u8 *) temp_r8) + 0x20C))) + var_r1;
      *((s32 *) (((u8 *) temp_r8) + 0x20C)) = temp_r0_6;
      temp_r0_7 = gsirealloc(*((s8 **) (((u8 *) temp_r8) + 0x208)), ((u8 *) temp_r0_6) + 1);
      if (temp_r0_7 == 0)
      {
        target_0206a260(arg0, &str_Out_of_memory_020c4990);
        return 1;
      }
      *((s8 **) (((u8 *) temp_r8) + 0x208)) = temp_r0_7;
      goto block_17;
    }
    block_17:
    MemCopyBytes(*((s8 **) (((u8 *) temp_r8) + 0x208)), *((s8 **) (((u8 *) temp_r8) + 0x1F8)), spC + 1);

    temp_r1 = ((u8 *) var_r10) + 7;
    temp_r0_8 = (*((s32 *) (((u8 *) temp_r8) + 0x200)) = (*((s32 *) (((u8 *) temp_r8) + 0x200))) - (temp_r1 - (*((s8 **) (((u8 *) temp_r8) + 0x1F8)))));
    MemMove(*((s8 **) (((u8 *) temp_r8) + 0x1F8)), temp_r1, ((u8 *) temp_r0_8) + 1);
    temp_r10 = *((s8 **) (((u8 *) temp_r8) + 0x208));
    temp_r0_9 = strstr(temp_r10, &target_020c49a0);
    if (temp_r0_9 != 0)
    {
      if (gpiFindOperationByID(arg0, &sp10, StrToLongBase10(((u8 *) temp_r0_9) + 4)) != 0)
      {
        temp_r0_3 = gpiProcessOperation(arg0, sp10, *((s8 **) (((u8 *) temp_r8) + 0x208)));
        if (temp_r0_3 != 0)
        {
          return temp_r0_3;
        }
      }
      goto block_32;
    }
    if (gpiCheckForError(arg0, temp_r10, 1) != 0)
    {
      return 4;
    }
    temp_r10_2 = *((s8 **) (((u8 *) temp_r8) + 0x208));
    if (strncmp(temp_r10_2, &target_020c49a8, 4) == 0)
    {
      temp_r0_2 = gpiProcessRecvBuddyMessage(arg0, temp_r10_2);
      if (temp_r0_2 != 0)
      {
        return temp_r0_2;
      }
      goto block_32;
    }
    if (strncmp(temp_r10_2, &target_020c49b0, 4) != 0)
    {
      if (strncmp(temp_r10_2, &target_020c49b8, 4) == 0)
      {
        gpiValueForKey(temp_r10_2, &target_020c49b8, ((u8 *) temp_r8) + 0x610, 0x19);
        goto block_32;
      }
      if (strncmp(temp_r10_2, &str_bsi, 5) == 0)
      {
        temp_r0 = gpiProcessRecvBuddyStatusInfo(arg0, temp_r10_2);
        if (temp_r0 != 0)
        {
          return temp_r0;
        }
      }
      goto block_32;
    }
    block_32:
    var_r10 = strstr(*((s8 **) (((u8 *) temp_r8) + 0x1F8)), &str_final_020c4988);

    if (var_r10 == 0)
    {
      goto block_33;
    }
    goto loop_11;
  }
  block_33:
  if ((sp8 != 0) && ((*((s32 *) (((u8 *) temp_r8) + 0x1F4))) != 5))
  {
    target_0206a23c(arg0, 7, &str_The_server_has_closed_the_connection);
    gpiCallErrorCallback(arg0, 3, 1);
    return 0;
  }

  temp_r0_10 = gpiOperationsAreBlocking(arg0);
  if (temp_r0_10 != 0)
  {
    gsPlatformUtil_msleep(0xA);
  }
  if (temp_r0_10 == 0)
  {
    if (((u32) (temp_r9 - (*((s32 *) (((u8 *) temp_r8) + 0x630))))) > 0x1D4C0U)
    {
      target_02060b9c(arg0, ((u8 *) temp_r8) + 0x210, &str_ka_final);
      *((s32 *) (((u8 *) temp_r8) + 0x630)) = temp_r9;
    }
    return 0;
  }
  goto loop_1;
}

