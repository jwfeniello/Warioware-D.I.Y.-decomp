extern "C" {
void *target_02090f3c();
void *target_02090f90();
void *target_02090fe4();
void *target_020910dc();
void *target_02090f70();
void *target_02090fc4();
void *target_02091068();
void *target_02091160();
}

extern "C" void *main_02009d54_usa_GetBackgroundMapAddress(unsigned flags) {
  switch (flags & 48) {
  case 16: {
    if ((flags & 12) == 4) {
      switch (flags & 3) {
      case 0:
        return target_02090f3c();
      case 1:
        return target_02090f90();
      case 2:
        return target_02090fe4();
      case 3:
        return target_020910dc();
      }
    }
    break;
  }
  case 32: {
    if ((flags & 12) == 4) {
      switch (flags & 3) {
      case 0:
        return target_02090f70();
      case 1:
        return target_02090fc4();
      case 2:
        return target_02091068();
      case 3:
        return target_02091160();
      }
    }
    break;
  }
  }
  return 0;
}
