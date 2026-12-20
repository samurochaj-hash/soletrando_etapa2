/* Soletrando 3D - native PS1 starter, PSn00bSDK */
#include <psxgpu.h>
#include <psxetc.h>
#include <psxpad.h>
#include <stdint.h>
static uint8_t pad1[34],pad2[34];
static unsigned short previous;
static int selected;
static const char *words[]={"IDEIA","JIBOIA","MICRO-ONDAS","AUTOESCOLA"};
static int word;
static unsigned short buttons(void){
 if(pad1[0]!=0 || (pad1[1]&0xf0)!=0x40) return 0;
 return ~(pad1[2]|(pad1[3]<<8));
}
int main(void){
 ResetGraph(0); InitPAD(pad1,34,pad2,34); StartPAD(); ChangeClearPAD(0);
 FntLoad(960,0); FntOpen(16,16,288,208,0,512);
 while(1){
  unsigned short b=buttons(), pressed=b&~previous; previous=b;
  if(pressed & PADup) selected=(selected+1)%2;
  if(pressed & PADdown) selected=(selected+1)%2;
  if(pressed & PADR1) word=(word+1)%4;
  FntPrint("SOLETRANDO 3D\n\n%s TREINO\n%s PROXIMA PALAVRA\n\nPALAVRA: %s\n\nSETAS: MENU  R1: PALAVRA\n",selected==0?">":" ",selected==1?">":" ",words[word]);
  FntFlush(-1); VSync(0);
 }
 return 0;
}
