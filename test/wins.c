#include "bot.h"
// every window: walk up to it with the real buttons. does the lightning come, once?
static int bolts;static uint32_t lb;static void w_(void){if(s_bolt!=lb){lb=s_bolt;bolts++;}}
int main(void){shot=fopen("/tmp/wi.bin","wb");motion=1;rr=5;start();SV.ev|=1<<E_INTRO|1<<E_GEAR|1<<E_POWER|1<<E_CASE|1<<E_COATS;SV.sig=0xFF;SV.ghosts=0x1FE;SV.met=0x3FF;hook=w_;
for(int r=0;r<ROOMS_N;r++){SV.room=r;for(int x=0;x<ROOM[r].w;x++){if(!walk_ok(r,x,1)||!walk_ok(r,x,2))continue;SV.room=r;s_kx=x;s_ky=1;SV.f=S_U;s_mv=false;const int id=window_at();if(id<0)continue;T_+=9000;s_mode=M_WALK;s_qa=s_qb=0;put_at(x,2,S_D);s_din=s_ms-9000;W(20);s_sp=-1;lb=s_bolt;bolts=0;for(int q=0;q<30;q++){F(q==0?K_U:0,K_U);if(bolts==1&&s_ms==s_bolt){F(0,K_U);if(x!=7&&x!=9&&x!=10)snap();q++;}}const int b=bolts;for(int q=0;q<60;q++)F(0,0);printf("%-16s x %2d: %d strike%s, then standing there 2 s: %d more, led %d\n",ROOM[r].name,x,b,b==1?"":"S",bolts-b,LED[0][0]);}}return 0;}
