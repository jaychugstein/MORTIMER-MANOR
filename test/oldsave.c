#include "bot.h"
// an 0.4 save, at every spot in every old room, still opens
int main(void){int n;long k=0;for(int r=0;r<ROOMS_N;r++)for(int x=0;x<22;x++)for(int y=0;y<11;y++){memset(&SV,0,sizeof SV);uint8_t *b=g_keep(&n);SV.ver=1;SV.aim=2;SV.room=r;SV.x=x;SV.y=y;SV.ev=1<<E_INTRO|1<<E_GEAR;SV.gold=77;(void)b;g_begin(T_);assert(SV.gold==77&&SV.room==r&&walk_ok(r,s_kx,s_ky));k++;}printf("%ld old saves opened, size %d\n",k,n);return 0;}
