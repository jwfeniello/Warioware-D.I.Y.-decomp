typedef unsigned char u8;struct Widget{u8 pre[0x164];unsigned short lower:12,palette:4;u8 tail[10];};extern "C" u8 *target_021a2c1c;inline void setPalette(Widget*w,unsigned pal){w->palette=pal;}

extern "C" void ov018_021f4510_usa_UpdateSoundPatternHighlights_v0(u8*s){Widget*widgets=(Widget*)(s+0xe66c);for(int i=0;i<target_021a2c1c[6];i++){if(i<target_021a2c1c[2]){(widgets+i+25)->palette=0;}else{(widgets+i+25)->palette=2;}}}
