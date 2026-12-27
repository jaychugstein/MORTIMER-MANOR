#include "bot.h"
// Left + A + B from every kind of screen: two seconds and it's time to save and go
static void t_(const char*n){g_leave=false;int i=0;for(;i<150&&!g_leave;i++)F(i?0:K_L|K_A|K_B,K_L|K_A|K_B);printf("%-10s %s after %.1f s\n",n,g_leave?"leaves":"STUCK",i*.033f);g_leave=false;for(int k=0;k<3;k++)F(0,0);}
int main(void){motion=1;rr=5;g_begin(T_);W(100);t_("title");start();while(!ev(E_GEAR))do_hint();settle();t_("walking");map_open();W(3);t_("map");scene_begin(SC_INTRO);W(3);t_("film");s_mode=M_WALK;s_qa=s_qb=0;hunt_begin(G_CHEF,0,1);W(30);t_("hunting");s_mode=M_WALK;s_qa=s_qb=0;q_box("ONE . . . TWO",NULL);W(9);t_("spirit box");s_mode=M_WALK;s_qa=s_qb=0;for(int i=0;i<60;i++)F(0,K_L|K_A);printf("two of the three: %s\n",g_leave?"LEAVES":"stays");return 0;}
