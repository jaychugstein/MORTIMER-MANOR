#include "bot.h"
// SPIRIT BOX in the menu tells him again, with no tuning; and a reloaded game doesn't ring the same thing twice
int main(void){motion=1;rr=5;start();while(!gh(G_CHEF))do_hint();settle();int g=0;while(s_told!=hint_now()&&g++<9000){if(ringing())F(K_B,0);else if(s_mode==M_WALK&&s_qa>=s_qb)F(0,0);else step_any();}settle();printf("told %d, on the map %d\n",s_told==hint_now(),s_hfull==hint_now());
for(int k=0;k<3;k++){F(K_B,0);F(0,0);F(K_A,0);F(0,0);s_row=0;F(K_A,0);for(int i=0;i<4;i++)F(0,0);printf("mode %d (talk is %d, box is %d): %s\n",s_mode,M_TALK,M_BOX,s_qa<=s_qb&&s_qa?s_q[s_qa-1].s:"");settle();}
save_t q=SV;g_begin(T_);SV=q;s_mode=M_WALK;s_qa=s_qb=0;put_at(SV.x,SV.y,S_D);int b=0;for(int i=0;i<1200;i++){F(0,0);b+=ringing();}printf("40 s after coming back: rang %d\n",b>0);return 0;}
