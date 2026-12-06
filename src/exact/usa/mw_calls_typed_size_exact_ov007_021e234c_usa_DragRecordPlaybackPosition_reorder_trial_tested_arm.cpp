typedef unsigned char u8;extern "C"{extern u8 target_020c97d8[];unsigned short*target_020059b4(void*);void target_02005ba4(void*,int);}
extern "C"{void target_020346e8(void*,int),target_02034728(void*,int);}

extern "C" void ov007_021e234c_usa_DragRecordPlaybackPosition_v7(u8*s){
  int duration;
  int x=*(int*)(s+0x11f60)+(*target_020059b4(target_020c97d8)-*(int*)(s+0x11f54));
  if(x>119)x=119;
  if(x<15)x=15;
  u8*record=*(u8**)(s+0x11fb0);
  duration=(record[258]*0xf0000)/512;
  int fraction=((x-15)<<12)/104;
  int frames=duration*fraction;
  int step=((frames/8)/(record[257]*10+60))*120;
  target_020346e8(s+0x11f14,0);
  for(int i=0;i<4;i++)target_02034728(s+0x11f14,step/4);
  int previous;
  do{
    previous=*(int*)(s+0x11f20);
    target_02034728(s+0x11f14,0);
  }while(previous!=*(int*)(s+0x11f20));
  previous=*(int*)(s+0x1904c);
  if(previous!=x&&previous!=-1){
    int i=0;
    while(i<24){
      int q=(i*104)/24;
      if((previous<q+15&&x>=q+15)||(previous>=q+15&&x<q+15)){
        target_02005ba4(s+0xf350,58);
        break;
      }
      i++;
    }
  }
  *(int*)(s+0x1904c)=x;
}
