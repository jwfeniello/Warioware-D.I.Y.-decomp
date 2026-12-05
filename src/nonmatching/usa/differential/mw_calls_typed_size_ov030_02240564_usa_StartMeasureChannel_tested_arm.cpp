typedef unsigned char u8;
extern "C" unsigned target_027ffc3c;extern "C" u8 target_022557c4[];extern "C" void target_02094c8c(void*),target_0223fcd0(int),target_0223fd4c(int);extern "C" int target_0224063c(int);
extern "C" int ov030_02240564_usa_StartMeasureChannel(){
 unsigned short address[3];target_02094c8c(address);
 *(unsigned *)((*(u8 **)(target_022557c4+4))+0x58)=target_027ffc3c+address[0]+address[1]+address[2];
 *(unsigned *)((*(u8 **)(target_022557c4+4))+0x58)=*(unsigned *)((*(u8 **)(target_022557c4+4))+0x58)*0x10dcd+12345;
 *(unsigned short *)((*(u8 **)(target_022557c4+4))+0x5c)=0;*(unsigned short *)((*(u8 **)(target_022557c4+4))+0x5e)=101;
 target_0223fcd0(3);int status=target_0224063c(1);
 if(status==24){target_0223fd4c(24);target_0223fcd0(9);return 0;}
 if(status==2)return 1;target_0223fd4c(status);target_0223fcd0(9);return 0;
}
