
typedef int s32;

typedef unsigned int uint;
typedef int bool;
typedef unsigned char undefined;
extern s32 target_02247158();

int ov030_0224740c_usa_ast(undefined *arg0, int arg1)
{
  int iVar1;
  uint uVar2;
  int iVar3;
  char acStack_24[4];
  iVar3 = 0;
  uVar2 = 0;
  acStack_24[0] = '\0';
  acStack_24[1] = 0;
  while ((acStack_24[uVar2 & 1] != '\r') || (acStack_24[(uVar2 - 1) & 1] != '\n'))
  {
    iVar1 = target_02247158(arg0, arg1, acStack_24 + (uVar2 & 1), 1, 0);
    if (((iVar1 + 1) - 1) <= (1 - 1))
    {
      return iVar1;
    }
    iVar3 = iVar3 + iVar1;
    uVar2 = uVar2 + 1;
  }

  return iVar3;
}

