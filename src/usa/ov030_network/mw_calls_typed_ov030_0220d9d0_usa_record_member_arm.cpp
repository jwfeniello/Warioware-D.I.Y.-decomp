
typedef unsigned char u8;

typedef unsigned int uint;
struct Data_func_ov030_0220d9d0_arg0 {
    u8 padding_0[20];
    u8 field_14;
    u8 field_15;
    u8 field_16;
    u8 padding_17[11];
    u8 field_22;
};

struct GameObject_ov030_0220d9d0_usa_record_member : Data_func_ov030_0220d9d0_arg0 { int update(void); };
inline int GameObject_ov030_0220d9d0_usa_record_member::update(void) {

  int iVar1;
  uint uVar2;
  
  uVar2 = (uint)this->field_22;
  if (uVar2 == 0) {
    uVar2 = (uint)this->field_15;
  }
  if (this->field_16 < 10) {
    if (this->field_14 == '\x03') {
      return -0xc79c - uVar2;
    }
    if (this->field_14 == '\x04') {
      return -0xc800 - uVar2;
    }
    return -0xc864 - uVar2;
  }
  if (this->field_16 < 0xd) {
    return -52000 - uVar2;
  }
  iVar1 = *(int *)(this->padding_0 + 0x10);
  if (iVar1 == 0) {
    return -50000 - uVar2;
  }
  if (iVar1 == -1) {
    return -0xcb84 - uVar2;
  }
  if (iVar1 == -2) {
    return -0xcbe8 - uVar2;
  }
  if (iVar1 == -3) {
    return -0xcc4c - uVar2;
  }
  if (iVar1 == -4) {
    return -53000 - uVar2;
  }
  if (iVar1 == -5) {
    return -0xcf6c - uVar2;
  }
  if (iVar1 == -6) {
    iVar1 = -0xcfd0 - uVar2;
  }
  return iVar1;
}
extern "C" int ov030_0220d9d0_usa_record_member(struct Data_func_ov030_0220d9d0_arg0 *arg0) {
    return ((GameObject_ov030_0220d9d0_usa_record_member *)arg0)->update();
}

