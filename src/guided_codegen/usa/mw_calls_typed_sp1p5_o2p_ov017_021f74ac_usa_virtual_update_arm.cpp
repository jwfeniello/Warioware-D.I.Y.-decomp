typedef unsigned char u8;
typedef unsigned int u32;
extern "C" {
void target_02038cf0(void);
void target_02038d58(void *);
void target_02038d04(void *);
void target_02038d8c(void *);
void target_020378f8(void *,int,int);
int target_0200aa84(void *);
void target_01ff87fc(void *,int,int,int,int);
void target_02039d4c(void *,int);
}

struct Component { virtual int entry0(); virtual int entry1(); virtual int entry2(); virtual int update(int); };

extern "C" void ov017_021f74ac_usa_virtual_update(u8 *self) {
 target_02038cf0();
 int offset = (*(int **)self)[-3];
 ((Component *)(self+0x38))->update(*(int *)(self+offset+28));
 if (((u32)(self[0x8a48] << 28) >> 31) != 0) target_02038d58(self);
 else target_02038d04(self);
 target_02038d8c(self);
 offset = (*(int **)self)[-3];
 target_020378f8(self,32,*(int *)(self+offset+28));
 int angle = target_0200aa84(self+0xbbe0) << 7;
 offset = (*(int **)self)[-3];
 int value = *(int *)(self+offset+32);
 u32 phase = (u32)((value / 4) << 28) >> 18;
 target_01ff87fc(self+0x25a0,56,phase,angle,1024);
 target_01ff87fc(self+0x25a0,56,phase,angle+1024,1024);
 target_02039d4c(self,0);
}
