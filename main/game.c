// MORTIMER MANOR: one house, twelve little spirits, eight big ghosts, and a chair you shouldn't sit in. By Jay Chugstein. MIT License.
#include "game.h"
#include "gfx.h"
#include "jay.h"
#include "lift.h"
#include "pic.h"
#include "world.h"
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define PI 3.1415927f
#define VER 1
uint8_t LED[9][3]; bool g_leave, g_nochip, g_busy, g_mute, g_save;
enum { O_MUTE = 1, O_DARK = 2 };
typedef struct { uint8_t ver, opt, aim, room, x, y, f, lift, crown, ante; uint16_t items, notes, spirits, ports, ghosts, gold, met, sig; uint32_t ev, jewels, secs; uint64_t doors, seen; uint8_t look[48]; /* new things only ever go on the end, so an old save still works */ uint16_t secrets, known; uint32_t more; uint8_t tm[24], look2[16], look3[40], fed, extra; /* how long each one took to catch, in fifths of a second */ } save_t; _Static_assert(THINGS_N <= 832 && offsetof(save_t, secrets) == 104, "an old save wouldn't fit"); static save_t SV;
enum { M_TITLE, M_WALK, M_DOOR, M_TALK, M_FOUND, M_HUNT, M_BOX, M_MENU, M_SCENE, M_LIFT, M_CLOCK, M_SAFE, M_PIANO, M_HATS, M_KNOCK, M_JOKE, M_STILL }; static int s_mode, s_back, s_after, s_live, s_riding, s_dirn;
static uint32_t s_ms, s_t, s_rnd = 7, s_gin, s_shock, s_quake, s_honk, s_ring, s_poket; static float s_dt, s_px, s_py, s_walk, s_beam, s_turn, s_pitch, s_pull = 1, s_spx, s_spy; static int s_kx, s_ky, s_poke = -1, s_liftgate, s_sp = -1, s_float = -1; static uint32_t s_floatt, s_blink2, s_puff; static bool s_calmroom, s_waslit; static bool stone_free(int i); static bool s_mv, s_snap, s_dusk, s_hidejay;
static bool ev(int e) { return SV.ev >> e & 1; } static bool gh(int g) { return SV.ghosts >> g & 1; } static bool lamp(void) { return SV.extra & 1; } static bool set_done(int k) { return (SV.jewels >> (k * 6) & 63) == 63; }
static void T_note(int x, int y, int c) { box(x - 1, y - 5, 5, 7, 0); box(x, y - 1, 2, 2, c); box(x + 2, y - 4, 1, 4, c); dot(x + 3, y - 3, c); } static void PO_tri(int x, int y) { for (int i = 0; i < 3; i++) box(x - i, y + 2 - i, i * 2 + 1, 1, 1); }
#include "shape.h"
#include "sound.h"
static void a_huh(void); static void a_spark(float u);
#include "house.h"
#include "gear.h"
#include "scene.h"
#include "menu.h"
// ---------------------------------------------------------------- things that happen one after another
enum { Q_SAY, Q_ASK, Q_CALL, Q_FOUND, Q_SCENE, Q_WAIT, Q_BOXQ }; typedef struct { uint8_t op, a, b; uint16_t ms; const char *s, *t; void (*f)(void); } step_t; static step_t s_q[40]; static int s_qa, s_qb; static uint32_t s_qw;
static void q_(step_t s) { if (s_qa == s_qb) s_qa = s_qb = 0; if (s_qb < 40) s_q[s_qb++] = s; } static void q_say(int who, const char *s) { q_((step_t){ .op = Q_SAY, .a = who, .s = s }); } static void q_ask(int who, const char *s) { q_((step_t){ .op = Q_ASK, .a = who, .s = s }); } static void q_call(void (*f)(void)) { q_((step_t){ .op = Q_CALL, .f = f }); } static void q_found(int k, int i) { q_((step_t){ .op = Q_FOUND, .a = k, .b = i }); } static void q_scene(int s) { q_((step_t){ .op = Q_SCENE, .a = s }); } static void q_wait(int ms) { q_((step_t){ .op = Q_WAIT, .ms = ms }); } static void q_box(const char *s, const char *t) { q_((step_t){ .op = Q_BOXQ, .s = s, .t = t }); }
static void job_say(const char *s) { static char b[130]; snprintf(b, sizeof b, "%s", s); q_say(W_NONE, b); }
static void set_ev(int e) { SV.ev |= 1u << e; g_save = true; }
static int s_jobn; static uint32_t s_jobt; static bool s_jobd; static lift_t s_lift; static uint32_t s_hum, s_banner, s_steps, s_idle;
static void keep_got(int k);
static void little_(int n)      // who the little ones are. he gets there a bit at a time
{
    switch (n) {
    case 1: q_say(W_JAY, "So small. It forgot its own name. It only remembered the thing it lost."); q_say(W_NONE, "You open the tank. It hops out, says 'excuse me', and hurries off to the dining room."); break;
    case 4: q_say(W_JAY, "That one asked me something, on the way in. 'Is dinner over?'|...What dinner?"); break;
    case 8: q_say(W_JAY, "They all say the same thing. 'Thank you for having me.'|That's what you say when you leave a party."); break;
    case 12: q_say(W_JAY, "That's all twelve little ones! The PolterPoom is purring. It pulls much harder now."); q_box("TWELVE . . . GUESTS . . . TWELVE . . . GHOSTS", NULL);
        q_say(W_JAY, "Twelve little ghosts. Twelve guests. ...It's THEM.|They promised to stay with somebody, and they never left.|They waited so long, all they had left was the one thing they loved."); q_say(W_NONE, "In the dining room, twelve small guests fold up their napkins. They go off to the ballroom, and sit down to wait."); break; }
}
static void found_(int k, int i)
{
    s_fk = k; s_fi = i; s_fp = 0; s_fin = s_ms; s_back = M_WALK; s_mode = M_FOUND; g_save = true; switch (k) {
    case F_JEWEL: SV.jewels |= 1u << i; a_jewel(i / 6); if (set_done(i / 6)) { q_found(F_SET, i / 6); if (i / 6 == 3) set_ev(E_TREAS); } break; case F_NOTE: SV.notes |= 1u << i; a_paper(); if (SV.notes == 0xFFFF && ev(E_END)) q_scene(SC_EDIE); break; case F_ITEM: SV.items |= 1u << i; a_item(); if (i == I_RED_KEY) q_say(W_JAY, "Whoa. The lights went red. They get stronger and weaker when I move.|I've seen a red door in this house. Right at the top of the stairs. What's in there?"); break;
    case F_SPIRIT: SV.spirits |= 1u << i; a_item(); little_(bits(SV.spirits)); break; case F_PORT: SV.ports |= 1u << i; a_item(); q_say(W_NONE, PORT[i][1]); if (SV.ports == 0xFFF) q_say(W_JAY, "Something went DING, a long way off. The elevator has a new button. It just says '?'."); break;
    case F_STONE: a_huh(); break; case F_KEEP: SV.more |= 1u << i; a_item(); keep_got(i); break; case F_BOSS: SV.ghosts |= 1u << i; a_set(); break; case F_GEAR: a_item(); break; case F_LAMP: SV.extra |= 1; a_item(); break; case F_COIN: if (i == 2) SV.items |= 1u << I_MOON_SEAL; if (i == 5 || i == 6) SV.items |= 1u << I_STAR_SEAL; if (i == 7) SV.items |= 1u << I_SUN_SEAL; a_coin(i); break; case F_SET: a_set(); break; }
}

#include "light.h"
static int secret_(void); static void wake_(void);
// ---------------------------------------------------------------- going from room to room
static void inn_(int r, int s, int p, int *x, int *y, int *f) { const room_t *R = &ROOM[r]; *x = s == S_L ? 0 : s == S_R ? R->w - 1 : p; *y = s < S_L ? drow_(r, s, p) : p; *f = s ^ 1; }
static int s_dr, s_dx, s_dy, s_df, s_dk; static uint32_t s_din; static bool s_dhalf;
static void put_at(int x, int y, int f) { s_kx = SV.x = x; s_ky = SV.y = y; SV.f = f; s_px = x * 16; s_py = y * 16; s_mv = false; s_snap = true; static const float A[4] = { -PI / 2, PI / 2, PI, 0 }; s_beam = A[f]; }
static void go_(int r, int x, int y, int f, int kind) { s_dr = r; s_dx = x; s_dy = y; s_df = f; s_dk = kind; s_din = s_ms; s_dhalf = false; s_mode = M_DOOR; }
static void gone_(void) { if (!roamer() || ghost_in(SV.room) == G_LADY) return; show_(620); a_vanish(); s_dash = s_ms + 1300; run_off(); s_rnext = s_ms + 9000; }
static void hello_(int g) { static const char *const L[G_N] = { "", "WHO RANG FOR DINNER? WHAT DINNER? WHO AM I? AND WHY DO I HAVE A SPOON?", "I KNOW THIS SONG. HOW DO I KNOW THIS SONG? DON'T LOOK AT ME!", "A RING. WHOSE RING? WHY AM I WEARING THIS DRESS?", "TALLY HO! I'M HUNTING FOR SOMETHING! I FORGET WHAT! HOLD STILL!", "MRRROW. (SHE HASN'T FORGOTTEN ANYTHING. SHE ISN'T TELLING.)", "WE FORGOT WHICH ONE IS WHICH! CATCH US AND TELL US!", "YOU RANG, YOUNG MASTER? ...NOW WHY DID I CALL YOU THAT?", "" }; show_(1500); if (*L[g]) q_say(W_GHOST + g, L[g]); if (*L[g]) q_call(gone_); if (g == G_CHEF) { q_wait(900); q_say(W_JAY, "Hey! He went invisible! That's cheating!"); q_say(W_JAY, "Wait. The lights on this thing. They're pointing at something. Left, right, faster when I'm close..."); q_say(W_NONE, "Follow the lights. When a little POOM pops up over your head, the ghost is close.|Raise your POOM like you're taking a picture. Keep the ghost in the middle. Bring it down to stop."); } if (g == G_TWINS) q_say(W_JAY, "Two of them. I bet only one counts at a time."); }
static void sneeze_(void) { s_sp = 0; s_spx = PX_SNEEZE * 16 + 8; s_spy = PY_SNEEZE * 16 + 8; s_gin = s_ms; a_boo(); s_shock = s_ms + 900; s_live = 0; }
static void ante_next(void) { static const uint8_t X[3] = { PX_ANTE_A, PX_ANTE_B, PX_ANTE_C }; s_sp = 20 + SV.ante; s_spx = X[SV.ante % 3] * 16 + 8; s_spy = PY_ANTE_A * 16 + 14; s_gin = s_ms; a_boo(); }
static uint32_t s_digt; static void ball_ask(void); static void nibbles_(void) { s_sp = 30; s_spx = (s_kx > PX_POOL_L + 1 ? PX_POOL_L : PX_POOL_R) * 16; s_spy = PY_POOL_L * 16 + 14; s_gin = s_ms; s_shock = s_ms + 700; a_boo(); s_quake = s_ms + 400; } static void spirit_out(int id, int x, int y) { s_sp = id; s_spx = x * 16 + 8; s_spy = y * 16 + 8; s_gin = s_ms; s_shock = s_ms + 700; a_boo(); }
static void arrive_(void)
{
    const int r = SV.room; const bool first = !(SV.seen >> r & 1); SV.seen |= 1ull << r; s_sp = -1; s_live = 0; s_calmroom = calm_(r) && secret_() < 0; s_banner = s_ms; s_idle = s_ms; g_save = true; if (s_tune.n && !ev(E_END)) hush_(); const int g = ghost_in(r); if (g) { s_gin = s_ms; if (!(SV.met >> g & 1)) { SV.met |= 1 << g; a_wail(g); q_wait(500); hello_(g); } }
    if (r == R_HALL1 && !(SV.spirits & 1) && !ev(E_GEAR)) { if (first) { q_wait(700); q_say(W_NONE, "The plant in the corner sneezes."); q_call(sneeze_); q_wait(500); q_say(W_JAY, "That was a ghost.|That was an actual GHOST.|Okay. Okay. The note said coats. Find the coats."); } }
    if (r == R_ANTE && !ev(E_ANTE)) { if (first) q_say(W_NONE, "The candles go out, one by one. You are not alone in here."); q_call(ante_next); }
    if (first && r == R_BALC) q_say(W_JAY, "I can see the whole foyer from up here. And that door is VERY red."); if (first && r == R_WINE) q_say(W_JAY, "The wine cellar. Something's dripping. Please be wine."); if (first && r == R_ROOF) q_say(W_JAY, "The roof! I can see everything. The garden, the graves... and it's a very long way down."); if (first && r == R_HEDGE) q_say(W_JAY, "A garden inside a garden. And that's not a shed."); if (first && r == R_CLAND) q_say(W_JAY, "It's black down here. Good thing the PolterPoom has a flashlight."); if (first && r == R_YARD) q_say(W_JAY, "The back yard. A fountain, a gate, and... a graveyard. Of course there's a graveyard."); if (first && r == R_GRAVE) q_say(W_JAY, "Nobody panic. It's just stones, and mud, and one hand. ONE HAND?"); if (first && r == R_STUDY) q_say(W_JAY, "A secret room! I knew it. Nobody builds a wall that boring."); if (first && r == R_EAST) q_say(W_JAY, "The east wing. Even the suits of armour want me to go back.");
    if (r == R_BALLROOM && ev(E_END)) { static bool up; if (!up) { up = true; s_panat = s_ms; } TUNE(TU_EDIE, 200, true, 30); }
    if (r == R_BALLROOM && !gh(G_LADY)) { if (!ev(E_THIRTEEN)) { set_ev(E_THIRTEEN); s_panat = s_ms; q_wait(3400); q_scene(SC_BALL); q_call(ball_ask); } else if (!ev(E_DINNER)) { q_say(W_LADY, "BACK AGAIN? YOUR SOUP IS GETTING COLD."); q_call(ball_ask); } }
}
static void lock_say(int l)
{
    a_locked(); static const char *const L[] = { "Locked. It smells like soup in there.", "", "", "", "Locked. The keyhole is very, very polished.", "", "", "", "", "", "Locked. The lock is black iron, cold as a grave.", "", "", "", "", "Locked. The door is bright red. So is the keyhole. Somebody really wants you to notice." }; q_say(W_NONE, l == E_LADDER + 32 ? "An iron ladder, folded up, way out of reach. Somebody would have to push it down from the roof." : l == E_ANTE + 32 ? "It won't open. Something in this room is holding it shut." : l == E_TREAS + 32 ? "A vault door, set with six empty stones. DIAMONDS ONLY, it says." : l < 16 && L[l] && *L[l] ? L[l] : "It's locked.");
}
static void coin_got(int c) { q_found(F_COIN, c); }
static void fed_done(void)      // the big door, chewing
{
    if (SV.fed == 0xFF) { set_ev(E_EASTOPEN); q_say(W_NONE, "The door licks its lips. 'Delicious,' it says. 'She's down the hall. Be nice.'"); return; } const int n = bits(SV.fed); static const char *const D_[7] = { "GULP. A little light comes on. The big door licks its lips.", "It chews that one for a while. It likes the old ones.", "BURP. 'Scuse me,' says the door.", "Half way. Behind the door, something shuffles a bit closer.", "The door opens one eye, looks at you, and closes it again.", "Cold air comes out from underneath. And music, from a long way off.", "The whole door is shaking. One more. Just ONE more." }; static char b[150]; snprintf(b, sizeof b, "%s|It wants %d more.", D_[n - 1], 8 - n); q_say(W_NONE, b);
}
static void feed_(void) { s_fed0 = SV.fed; SV.fed |= coins(); g_save = true; q_scene(SC_SEALS); q_call(fed_done); }
static void climb_(int to, int x, int y) { SV.room = to; s_kx = SV.x = x; s_ky = SV.y = y; s_mv = true; arrive_(); if (to == R_FOYER) s_banner = s_ms - 5000; }      // top of the stairs. you just keep walking
static void through_(int d, int side)
{
    const door_t *D = &DOOR[d]; const int to = side ? D->a : D->b; int x, y, f; inn_(to, side ? D->sa : D->sb, side ? D->pa : D->pb, &x, &y, &f); if (!ev(E_GEAR)) { if (!ev(E_CASE)) { a_no(); q_say(W_JAY, "I should look around in here first. I put it down on that little stool, by the front door."); return; } if (to != R_FOYER && to != R_BALC && to != R_PARLOUR && to != R_HALL1 && to != R_CLOAK && to != R_DINING) { a_no(); q_say(W_JAY, ev(E_COATS) ? "The note says it went to dinner. So, the dining room." : "The note says it's asleep with the coats. Since when does it sleep?"); return; } }
    if (!door_open(d)) { if (D->lock == E_EASTOPEN + 32) { if (coins() & ~SV.fed) { feed_(); return; } a_locked(); static char fb_[170]; const int n = 8 - bits(SV.fed); snprintf(fb_, sizeof fb_, n == 8 ? "A huge door, with eight little slots in it, just the size for a coin. It's breathing.|It looks hungry." : "The big door sniffs you. No coins. It still wants %d more.", n); q_say(W_NONE, fb_); return; } if (D->lock == E_LADDER + 32 && SV.room == R_ROOF) { set_ev(E_LADDER); a_slam(); s_quake = s_ms + 500; q_say(W_NONE, "There's a ladder up here, folded against the wall. You give it a good kick. CLANG! It drops all the way down to the garden."); return; } if (D->lock < 32 && has(D->lock)) { SV.doors |= 1ull << d; if (D->lock == I_RED_KEY) s_redt = s_ms; a_unlock(); g_save = true; q_wait(420); return; } if (D->lock == E_STUDY + 32) return; lock_say(D->lock); return; }
    if (D->look == 3) { climb_(to, x, y); return; } if (D->look == 1) { go_(to, x, y, f, 1); q_scene(SC_SHELF); s_mode = M_WALK; return; } a_door(); go_(to, x, y, f, 0);
}
static void arrive_now(void) { SV.room = s_dr; put_at(s_dx, s_dy, s_df); arrive_(); }
// ---------------------------------------------------------------- the elevator
static const uint8_t LROOM[6] = { R_CLAND, R_FOYER, R_HALL2, R_HALL3, R_ATTIC, R_MHALL }; static int s_lsel, s_lto; static float s_lpos; static uint32_t s_lin;
static bool lift_has(int i) { return i < 3 || (i == 3 && has(I_BUTTON_3)) || (i == 4 && has(I_ATTIC_KEY)) || (i == 5 && SV.ports == 0xFFF); }
static void lift_open(void) { s_mode = M_LIFT; s_lin = s_ms; s_riding = 0; for (int i = 0; i < 6; i++) if (LROOM[i] == SV.room) SV.lift = i; s_lsel = s_lto = SV.lift; s_lpos = s_lsel; a_ding(); if (!ev(E_LIFTUSED)) set_ev(E_LIFTUSED); }
static void lift_step(uint8_t hit)
{
    if (s_riding) { const float d = s_lto - s_lpos; const float v = 1.15f * s_dt; if (s_riding == 1) { if (fabsf(d) <= v) { s_lpos = s_lto; s_riding = 2; s_lin = s_ms; a_ding(); } else s_lpos += d > 0 ? v : -v; static uint32_t hm; if (s_ms - hm > 200) { hm = s_ms; a_hum(d > 0); } } else if (s_ms - s_lin > 600) { SV.lift = s_lto; const int r = LROOM[s_lto]; s_dr = r; s_dx = ROOM[r].lift; s_dy = 1; s_df = S_D; s_dk = 0; s_dhalf = false; s_din = s_ms - 260; s_mode = M_DOOR; s_riding = 0; } return; }
    if (hit & (K_U | K_D)) { int i = s_lsel; do i += hit & K_U ? 1 : -1; while (i >= 0 && i < 6 && !lift_has(i)); if (i >= 0 && i < 6) { s_lsel = i; a_tick(); } else a_no(); } if (hit & K_B) { a_no(); s_mode = M_WALK; } if (hit & K_A) { if (s_lsel == SV.lift) { a_no(); s_mode = M_WALK; } else { s_lto = s_lsel; s_riding = 1; s_dirn = s_lto > SV.lift ? 1 : -1; s_lin = s_ms; a_door(); } }
}
static void lift_draw(void)
{
    static const char C[6] = { 'B', '1', '2', '3', '4', '?' }; box(0, 0, 128, 64, 0); const int q = s_riding == 1 ? (int)(s_ms / 60 & 1) : 0; rim_(3, 2, 74, 60, 0); clip_on(4, 3, 72, 58); const float o = s_riding ? s_riding == 2 ? 0 : 1 : ease((s_ms - s_lin) / 300.f) * 0; (void)o;
    for (int f = 0; f < 6; f++) { const int y = 3 + ir((s_lpos - f) * 62); if (y > 62 || y < -64) continue; box(4, y + 58, 72, 1, 1); box(4, y + 61, 72, 1, 1); rim_(22, y + 8, 36, 50, 0); disc_(40, y + 18, 5, 1); { char c[2] = { C[f], 0 }; T(c, 40 - Tw(c) / 2, y + 15, 0); } box(26, y + 30, 28, 1, 1); for (int i = 0; i < 3; i++) box(28 + i * 9, y + 34, 5, 20, i == (f + (int)(s_ms / 900)) % 3); if (f == 0) for (int j = 0; j < 6; j++) for (int x = 6 + (j & 1) * 5; x < 74; x += 12) if (x < 18 || x > 60) box(x, y + 8 + j * 8, 6, 1, 1); if (f == 5) for (int i = 0; i < 9; i++) dot(8 + i * 29 % 66, y + 6 + i * 17 % 46, s_ms / 300 + i & 1); if (f == 4) { line(4, y + 20, 20, y, 1); line(75, y + 20, 60, y, 1); } if (f == 1 || f == 2) for (int k = 0; k < 2; k++) { candle_(13 + k * 54, y + 30); } if (f == 3 && s_ms / 1100 % 3 == 0) { disc_(12, y + 28, 2, 1); disc_(17, y + 28, 2, 1); } }
    clip_off(); for (int x = 9; x < 76; x += 15) { box(x - 1, 3, 3, 58, 0); box(x, 3, 1, 58, 1); } for (int k = 0; k < 2; k++) for (int x = 4; x < 76; x += 5) line(x, 20 + k * 26 + q, x + 4, 24 + k * 26 + q, 1); box(3, 2, 74, 1, 1); { s_ox = s_oy = 0; box(30, 38 + q, 20, 24, 0); jay_(0, 0, 32, 40 + q); }
    rim_(82, 2, 43, 60, 0); for (int i = 0; i < 6; i++) { const int x = 95 + (i & 1) * 17, y = 51 - (i >> 1) * 15; const bool h = lift_has(i), sel = i == s_lsel; char c[2] = { C[i], 0 }; if (!h) { if (i < 5) { ring_(x, y, 5, 1); box(x - 1, y - 1, 3, 1, 1); } continue; } disc_(x, y, 6, sel); if (!sel) ring_(x, y, 6, 1); T(c, x - Tw(c) / 2, y - 3, !sel); if (sel && s_ms / 250 & 1 && !s_riding) ring_(x, y, 7.6f, 1); } { rim_(89, 4, 29, 10, 0); char c[2] = { C[(int)(s_lpos + .5f)], 0 }; T(c, 103 - Tw(c) / 2, 6, 1); if (s_riding == 1 && s_ms / 160 & 1) for (int k = 0; k < 2; k++) for (int j = 0; j < 3; j++) box((k ? 111 : 95) - j, s_dirn > 0 ? 7 + j : 10 - j, j * 2 + 1, 1, 1); } }

// ---------------------------------------------------------------- clock, safe, piano
static int s_hr = 4, s_dg[4], s_ds, s_pi; static float s_hand = 4; static uint32_t s_pt;
static void clock_draw(void) { box(0, 0, 128, 64, 0); s_hand += (s_hr - s_hand) * .25f; const int X = 64, Y = 27; ring_(X, Y, 25, 1); ring_(X, Y, 23, 1); static const char *const N[12] = { "XII", "I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX", "X", "XI" }; for (int i = 0; i < 12; i++) { const float a = i * PI / 6 - PI / 2; S(N[i], X + ir(cosf(a) * 18) - Sw(N[i]) / 2, Y + ir(sinf(a) * 18) - 2, 1); } const float a = s_hand * PI / 6 - PI / 2; ln_(X, Y, X + cosf(a) * 11, Y + sinf(a) * 11, 1); ln_(X + 1, Y, X + 1 + cosf(a) * 11, Y + sinf(a) * 11, 1); ln_(X, Y, X, Y - 13, 1); disc_(X, Y, 2, 1); for (int q = 0; q < 2; q++) { const int x = q ? 116 : 11; for (int j = 0; j < 5; j++) box(q ? x - j : x + j - 0, 27 - j, 1, j * 2 + 1, 1); } foot_("Left, right: set it.  A: done"); }
static void clock_ok(void) { a_bell(); set_ev(E_STUDY); s_quake = s_ms + 700; } static void clock_step(uint8_t hit) { if (hit & (K_L | K_D)) { s_hr = (s_hr + 11) % 12; s_hand = s_hr + 1; a_tick(); } if (hit & (K_R | K_U)) { s_hr = (s_hr + 1) % 12; s_hand = s_hr - 1; a_tick(); } if (hit & K_B) { s_mode = M_WALK; a_no(); } if (hit & K_A) { s_mode = M_WALK; if (s_hr == 0) { q_call(clock_ok); q_wait(900); q_say(W_NONE, "TWELVE. Behind the shelves, something very heavy goes CLUNK. One of the bookcases is standing on a round plate."); } else { a_ding(); q_say(W_NONE, "It chimes, politely. Nothing happens. It must want one special hour."); } } }
static void safe_draw(void) { box(0, 0, 128, 64, 0); rim_(12, 1, 104, 50, 0); rim_(15, 4, 98, 44, 0); for (int i = 0; i < 4; i++) { const int x = 24 + i * 15; rim_(x, 15, 13, 21, i == s_ds); char c[2] = { '0' + s_dg[i], 0 }; J(c, x + 6 - Jw(c, 1) / 2, 19, i != s_ds, 1); if (i == s_ds) { for (int j = 0; j < 3; j++) { box(x + 6 - j, 10 + j, j * 2 + 1, 1, 1); box(x + 6 - j, 40 - j, j * 2 + 1, 1, 1); } } } const float a = (s_dg[0] + s_dg[1] + s_dg[2] + s_dg[3]) * .7f; ring_(98, 25, 9, 1); for (int k = 0; k < 3; k++) ln_(98 - cosf(a + k * PI / 3) * 12, 25 - sinf(a + k * PI / 3) * 12, 98 + cosf(a + k * PI / 3) * 12, 25 + sinf(a + k * PI / 3) * 12, 1); disc_(98, 25, 3, 1); foot_("What year was the dinner?"); }
static void safe_ok(void) { set_ev(E_SAFE); a_unlock(); } static void safe_step(uint8_t hit) { if (hit & (K_L | K_R)) { s_ds = (s_ds + (hit & K_R ? 1 : 3)) & 3; a_tick(); } if (hit & (K_U | K_D)) { s_dg[s_ds] = (s_dg[s_ds] + (hit & K_U ? 1 : 9)) % 10; a_tick(); } if (hit & K_B) { s_mode = M_WALK; a_no(); } if (hit & K_A) { s_mode = M_WALK; if (s_dg[0] == 1 && s_dg[1] == 8 && s_dg[2] == 9 && s_dg[3] == 2) { q_call(safe_ok); q_wait(400); q_say(W_NONE, "1892. The safe sighs and opens."); q_found(F_ITEM, I_SILVER_KEY); } else { a_locked(); q_say(W_NONE, "Nothing. The safe looks a little smug."); } } }
static const uint8_t SONG[8] = { K_L, K_D, K_U, K_R, K_L, K_U, K_D, K_R };
static void piano_draw(void) { box(0, 0, 128, 64, 0); for (int j = 0; j < 5; j++) box(6, 8 + j * 5, 116, 1, 1); for (int i = 0; i < 8; i++) { const int k = SONG[i], x = 14 + i * 14, y = k == K_L ? 26 : k == K_D ? 21 : k == K_U ? 13 : 8; const bool cur = i == s_pi, was = i < s_pi; const int u = was && i == s_pi - 1 && s_ms - s_pt < 200 ? 2 : 0; disc_(x, y - u, 4, 0); disc_(x, y - u, 3.4f, 1); if (!was) { const int dx = k == K_L ? -1 : k == K_R ? 1 : 0, dy = k == K_U ? -1 : k == K_D ? 1 : 0; for (int q = -1; q < 2; q++) { dot(x + dx * (1 - abs(q)) + (dy ? q : 0), y + dy * (1 - abs(q)) + (dx ? q : 0), 0); } } box(x + 3, y - 11 - u + 2, 1, 10, 1); if (cur && s_ms / 200 & 1) box(x - 3, 32, 7, 2, 1); } for (int i = 0; i < 16; i++) { rim_(i * 8, 37, 9, 27, 1); box(i * 8 + 8, 37, 1, 27, 0); if (i % 7 != 2 && i % 7 != 6) box(i * 8 + 6, 37, 5, 14, 0); } if (s_ms - s_pt < 240) { const int k = s_pi ? SONG[s_pi - 1] : 0, i = k == K_L ? 3 : k == K_D ? 6 : k == K_U ? 9 : 12; box(i * 8 + 1, 53, 7, 10, 0); } }
static void played_(void) { set_ev(E_PLAYED); SV.met |= 1 << G_MAESTRO; s_gin = s_ms; a_wail(G_MAESTRO); hello_(G_MAESTRO); } static void piano_step(uint8_t hit) { if (hit & K_B) { s_mode = M_WALK; a_no(); return; } const uint8_t k = hit & (K_L | K_R | K_U | K_D); if (!k) return; if (k & SONG[s_pi]) { const int n = SONG[s_pi]; a_till = 0; a_key(n == K_L ? 0 : n == K_D ? 1 : n == K_U ? 2 : 3); s_pt = s_ms; if (++s_pi == 8) { s_mode = M_WALK; q_wait(700); q_say(W_NONE, "The last note doesn't stop. Somebody is sitting beside you."); q_call(played_); } } else { a_no(); s_pi = 0; } }
// ---------------------------------------------------------------- touching things
static char s_said[300]; static const char *part_(int i, bool second) { const char *s = THING[i].say, *h = strchr(s, '#'); if (!h) return s; if (second) return h + 1; snprintf(s_said, sizeof s_said, "%.*s", (int)(h - s), s); return s_said; }
static char s_hold[2][300]; static int s_holdn; static const char *keep_(const char *s) { s_holdn ^= 1; snprintf(s_hold[s_holdn], 300, "%s", s); return s_hold[s_holdn]; }
static void breathe_(void) { s_breath = s_ms + 40000; }
static void raise_(void);
static void gear_ok(void) { set_ev(E_GEAR); set_ev(E_CASE); set_ev(E_COATS); s_told = hint_now(); s_callend = s_ms; } static void case_ok(void) { set_ev(E_CASE); a_giggle(); } static void coats_ok(void) { set_ev(E_COATS); a_giggle(); } static void tub_ok(void) { set_ev(E_RING); } static void fuse_ok(void) { set_ev(E_FUSEIN); } static void hand_ok(void) { set_ev(E_HANDLEIN); } static void power_ok(void) { set_ev(E_POWER); s_quake = s_ms + 500; }
static void relit_(void) { set_ev(E_RELIT); s_quake = s_ms + 500; } static void black_(void) { set_ev(E_BLACK); s_bolt = s_ms; s_quake = s_ms + 600; a_thunder(); }
static void dig_(void) { s_digt = s_ms + 1400; a_spin(); }
static void appear_(int e, int g) { set_ev(e); SV.met |= 1 << g; s_gin = s_ms; s_shock = s_ms + 700; a_wail(g); q_wait(400); hello_(g); }
static void ring_ok(void) { appear_(E_RINGIN, G_BRIDE); } static void horn_ok(void) { appear_(E_HORN, G_COLONEL); } static void fish_ok(void) { appear_(E_FISHED, G_CAT); } static void wind_ok(void) { appear_(E_WOUND, G_TWINS); TUNE(TU_EDIE, 210, true, 26); }
#include "lead.h"
static void a_moo_(void) { a_moo(); } static void bell_ok(void) { set_ev(E_BELL); s_ring = s_ms + 2600; a_bigbell(); s_quake = s_ms + 500; } static void dbell_ok(void) { set_ev(E_DBELL); s_quake = s_ms + 500; a_slam(); }
static void wake_(void) { SV.seen |= 1ull << R_FOYER; SV.room = s_dr = R_FOYER; put_at(PX_FOYER_WAKE, PY_FOYER_WAKE, S_D); s_din = s_ms; arrive_(); } static void lady_up(void) { set_ev(E_DINNER); s_gin = s_ms; a_wail(G_LADY); }
static void asked_(void) { if (s_yes) { set_ev(E_SAT); q_scene(SC_SIT); q_call(wake_); q_say(W_JAY, "I'm in the foyer. I'm wearing a party hat. Let's never speak of this again."); } else { q_say(W_JAY, "No thank you, ma'am. I'm just here about a house."); q_say(W_LADY, "NOBODY TAKES HER CHAIR!"); q_call(lady_up); } } static void ball_ask(void) { q_ask(W_NONE, "The empty chair slides out, all by itself. It looks very comfy. Sit down?"); q_call(asked_); }
static void soup_(void) { if (s_yes) { q_say(W_JAY, "...Needs salt. And possibly a priest."); } else q_say(W_JAY, "Smart. Moving on."); }
static void crown_(void) { SV.crown ^= 1; g_save = true; a_crown(); }
#include "twist.h"
static void keep_out(int i)      // the ghost, and whether you've brought what it wants
{
    const int k = THING[i].id; static char b[2][110]; if (!got_keep(k)) { a_wail(G_SPIRIT); q_say(W_NONE, "Something in there sighs. It won't come out. It's lost something."); if (!heard_(k)) { s_call = 100 + k; s_ringt = 0; s_rings = 0; } else q_say(W_NONE, keep_(job_(k))); return; }
    if (tw_start(k, i)) return; char o[24]; int n = 0; for (; KEEP_N[k][n] && n < 23; n++) o[n] = KEEP_N[k][n] == ' ' ? ' ' : KEEP_N[k][n] + 32; o[n] = 0; snprintf(b[0], sizeof b[0], "You hold out the %s.|Something grabs the other end!", o); q_say(W_NONE, b[0]); q_scene(SC_ALARM); q_((step_t){ .op = Q_CALL, .f = NULL, .a = 99, .ms = i });
}
static void keep_got(int k)
{
    if (heard_(k)) { q_say(W_NONE, keep_(job_(k))); return; } static const char *const L[3] = { "Somebody loved this once. It's still warm. Better hang on to it.", "It hums when you hold it. Somebody must be missing this.", "It's freezing cold, and it doesn't want to be put down. Whose is it?" }; q_say(W_NONE, L[k % 3]); s_pref = k; s_callend = s_ms;
}
static void act_(int i)
{
    const thing_t *t = &THING[i]; switch (t->act) {
    case A_POOL: if (has(I_STAR_SEAL)) { q_say(W_NONE, "Just water now. Nice, actually."); break; } if (!gh(G_TWINS)) { q_say(W_NONE, "The water is green and perfectly still. You put a toe in. Something puts a toe back."); break; } q_say(W_NONE, "A gold coin is shining at the bottom. You reach for it. The bottom moves."); q_call(nibbles_); break;
    case A_STONE: q_found(F_STONE, stone_(i)); if (STONE[stone_(i)].who == 91 && !ev(E_END)) q_say(W_JAY, "Edie Mortimer. Nine years old. ...Who puts fresh flowers here?"); if (stone_(i) == 1 && gh(G_BRIDE) && !has(I_MOON_SEAL)) { q_say(W_JAY, "Violet Hart. This is it. Sorry about the flowers, Violet."); q_call(dig_); q_wait(1500); coin_got(2); } if (t->has && !got_(t)) { q_say(W_NONE, part_(i, false)); if (t->has == H_JEWEL) q_found(F_JEWEL, t->id); else keep_out(i); } break;
    case A_CASE: q_say(W_NONE, part_(i, ev(E_CASE))); if (ev(E_CASE)) { if (!ev(E_GEAR)) q_say(W_NONE, "The crayon note says: HIDE AND SEEK! IT IS ASLEEP WITH THE COATS."); break; } q_call(case_ok); q_say(W_JAY, "Hide and seek? With who?|The front door's locked, and I'm the only one here.|...I'm the only one here, right?"); break;
    case A_COATS: if (ev(E_GEAR) || ev(E_COATS)) { q_say(W_NONE, part_(i, false)); if (!ev(E_GEAR)) q_say(W_NONE, "The note in the pocket says: TOO SLOW! IT GOT HUNGRY. IT WENT TO DINNER."); break; } q_say(W_NONE, "It's full of coats. They hug you. You check every pocket. Nothing, but there's another crayon note: TOO SLOW! IT GOT HUNGRY. IT WENT TO DINNER."); q_call(coats_ok); q_say(W_JAY, "Whoever this is, they're winning. There's a little star drawn on it, too."); break;
    case A_DBELL: if (!ev(E_GEAR)) { q_say(W_NONE, "A long table, set for thirteen. In the middle is a big silver dish with a lid on it. The lid is humming."); q_say(W_NONE, "You lift the lid. It's your device! It's warm. It was never warm at home. You push the button..."); q_scene(SC_BOOT); q_found(F_GEAR, 0); q_call(gear_ok); q_say(W_JAY, "POLTERPOOM. It works! It just needed ghosts!|So it's a ghost vacuum? I just point it at them?|This is not how I thought today would go. There's gravy on it."); q_say(W_NONE, "It starts to crackle, like a radio. Somebody wants to talk to you."); q_box("JAY . . . YOU . . . FOUND . . . IT", NULL); q_say(W_JAY, "Miss Mortimer? Is that you? Where are you?"); q_say(W_NONE, "There was a little silver bell under the lid, too. It would be rude not to ring it."); break; } if (ev(E_DBELL)) { a_bell(); q_say(W_NONE, part_(i, true)); break; } a_bell(); q_say(W_NONE, "DING. It's a lovely clear sound."); q_call(dbell_ok); q_wait(500); q_say(W_NONE, "CRASH! In the kitchen, somebody just dropped every pot in the house."); break;
    case A_STOVE: q_ask(W_NONE, "A pot of soup, still bubbling after all these years. Taste it?"); q_call(soup_); break; case A_CAR: s_honk = s_ms + 400; a_moo(); q_say(W_NONE, part_(i, looked(i))); break;
    case A_FUSEBOX: if (blackout()) { q_say(W_NONE, "The big lever has dropped. Something small giggles behind the boiler. You heave it back up."); q_scene(SC_POWER); q_call(relit_); break; } if (ev(E_POWER)) { q_say(W_NONE, "It hums like it never stopped."); break; } if (!ev(E_FUSEIN) && has(I_FUSE)) { q_say(W_NONE, "You push the fuse in. One light comes on."); q_call(fuse_ok); a_spark(.5f); if (!has(I_LEVER_HANDLE) && !ev(E_HANDLEIN)) q_say(W_NONE, "But the big lever has no handle."); } if (!ev(E_HANDLEIN) && has(I_LEVER_HANDLE)) { q_say(W_NONE, "The handle fits right on. It's a good, heavy one."); q_call(hand_ok); if (!has(I_FUSE)) q_say(W_NONE, "But there's still a fuse missing."); } if (has(I_FUSE) && has(I_LEVER_HANDLE)) { q_scene(SC_POWER); q_call(power_ok); q_say(W_JAY, "Let there be light! And an elevator!"); } else if (!has(I_FUSE) && !has(I_LEVER_HANDLE)) q_say(W_NONE, "THE FUSE BOX. One fuse is missing, and the big lever has no handle."); else if ((ev(E_FUSEIN) && !has(I_LEVER_HANDLE)) || (ev(E_HANDLEIN) && !has(I_FUSE))) q_say(W_NONE, has(I_FUSE) ? "It still needs a handle for the lever." : "It still needs a fuse."); break;
    case A_CLOCK: if (ev(E_STUDY)) { q_say(W_NONE, "Midnight, and proud of it."); break; } s_mode = M_CLOCK; a_tick(); break;
    case A_SAFE: if (ev(E_SAFE)) { q_say(W_NONE, "Empty. It looks embarrassed."); break; } s_mode = M_SAFE; s_ds = 0; a_tick(); break;
    case A_PIANO: if (ev(E_PLAYED)) { a_key(s_ms / 100 & 3); q_say(W_NONE, "Plink. It was happier with him."); break; } if (!has(I_SHEET_MUSIC)) { a_key(1); q_say(W_NONE, "A grand old piano. It wants a song, and you only know the one about the shark."); break; } q_say(W_NONE, "You put the sheet music up. Play the arrows, left to right."); s_mode = M_WALK; q_((step_t){ .op = Q_CALL, .f = NULL, .a = M_PIANO }); break;
    case A_TUB: if (ev(E_RING)) { q_say(W_NONE, "Empty. It gurgles hello."); break; } q_say(W_NONE, "Black, cold bath water. Something is shining under the plug. You reach in..."); a_drain(); q_wait(1100); q_call(tub_ok); q_found(F_ITEM, I_WEDDING_RING); q_say(W_NONE, "The drain says 'thank you'."); break;
    case A_MIRROR: if (gh(G_BRIDE)) { q_say(W_NONE, "Just you in there now. She left it very clean."); break; } if (!has(I_WEDDING_RING)) { q_say(W_NONE, "There's a woman in the mirror, holding up her left hand. She points at her empty finger."); break; } if (!ev(E_RINGIN)) { q_say(W_NONE, "You hold the ring up to the glass. A hand comes out and takes it."); q_call(ring_ok); } break;
    case A_MOOSE: if (ev(E_HORN)) { q_say(W_NONE, "The moose looks relieved. He never liked that horn either."); break; } q_say(W_NONE, "A moose. A hunting horn is hanging from his antlers. You take a big breath..."); q_call(a_moo_); q_wait(700); q_call(horn_ok); break;
    case A_BOWL: if (ev(E_FISHED)) { q_say(W_NONE, "DUCHESS, it says. Licked clean."); break; } if (!has(I_FISH)) { q_say(W_NONE, "An empty bowl. DUCHESS, it says on the side. You can hear purring, but not a happy kind."); break; } q_say(W_NONE, "You put the fish in the bowl. The purring gets louder. And closer."); q_call(fish_ok); break;
    case A_MUSICBOX: if (ev(E_WOUND)) { if (gh(G_TWINS)) TUNE(TU_EDIE, 210, false, 30); q_say(W_NONE, "It's playing Edie's lullaby."); break; } if (!has(I_WINDING_KEY)) { q_say(W_NONE, "A music box, with two tiny dancers. The winding key is missing."); break; } q_say(W_NONE, "You wind it up. It feels like a bad idea. You wind it up anyway."); q_call(wind_ok); break;
    case A_TOWERBELL: if (ev(E_BELL)) { a_bigbell(); s_ring = s_ms + 2000; q_say(W_NONE, "DONG. You felt that one in your teeth."); break; } if (!has(I_BELL_CLAPPER)) { q_say(W_NONE, "The great bell of Mortimer Manor. It has nothing inside to go DING with."); break; } q_say(W_NONE, "The clapper hooks right in. You pull the rope."); q_call(bell_ok); q_wait(1600); q_say(W_NONE, "Far below, in the dining room, somebody straightens his tie."); break;
    case A_TELE: q_scene(SC_TELE); q_say(W_JAY, ev(E_END) ? "Hi, Edie. Thanks for the house." : "Edie. Is that her little girl? ...I wonder where she went."); break; case A_THRONE: q_say(W_NONE, SV.crown ? "You put the crown back. For now." : "A velvet throne, and on it, a crown in just your size."); q_call(crown_); break;
    case A_LAMP: if (lamp()) { q_say(W_NONE, "A little table, with a clean round spot in the dust."); break; } q_say(W_NONE, "A lantern, on a little table by the window. It's lit. It's been lit since 1892.|There's a tag on it: SO YOU CAN FIND YOUR WAY HOME. - CLARA."); q_found(F_LAMP, 0); q_say(W_JAY, "It's not even hot.|...Who are you, Clara?"); q_say(W_NONE, "It lights up the darkest room in the house. And when a ghost is hiding near you, you'll see it shimmer."); break;
    case A_TABLE: if (gh(G_LADY)) { q_say(W_NONE, "Edie's chair. It's still a little bit warm."); break; } if (!ev(E_DINNER)) ball_ask(); break; }
}
static void a_prop(int spr)      // everything makes some sort of noise
{
    switch (spr) { case SP_SBED: case SP_BIGBED2: case SP_BIGBED3: case SP_COUCH: case SP_SOFAB: case SP_ARML: case SP_ARMR: if (st_(4, 260)) { gl_(0, 90, 520, 900, 34); gl_(100, 150, 900, 600, 26); } break; case SP_GUITAR: case SP_HARP: if (st_(4, 700)) for (int k = 0; k < 5; k++) nt_(k * 70, 420, hz_(k * 4 + (spr == SP_HARP ? 6 : 1)), 36); break; case SP_DRUMS: if (st_(4, 420)) { snd(0, 50, 700, 400, 50, 4); snd(140, 50, 700, 400, 46, 4); snd(290, 120, 3000, 2600, 34, 4); } break; case SP_TUBA: a_moo(); break;
    case SP_CHEST: case SP_CHESTO: case SP_CRATE: case SP_WARDROBE: case SP_DRESSER: case SP_CASES: case SP_COUNTER: case SP_COFFIN: a_door(); break; case SP_BARREL: case SP_PILLAR: case SP_ARMOUR: a_locked(); break; case SP_GLOBE: if (st_(4, 500)) for (int k = 0; k < 9; k++) nt_(k * k * 6, 12, 1500, 26); break; case SP_BOOKS: case SP_PARCELS: a_paper(); break; case SP_TRAINS: if (st_(4, 420)) { nt_(0, 120, 1760, 40); nt_(150, 240, 1760, 42); } break; case SP_BIKE: a_ding(); break; case SP_CANDLE: case SP_SCONCE: case SP_FLAMP: case SP_LAMP: a_spark(.2f); break; case SP_ROCKH: if (st_(4, 600)) for (int k = 0; k < 4; k++) gl_(k * 150, 90, k & 1 ? 620 : 500, k & 1 ? 500 : 620, 26); break; case SP_COINS: a_gold(); break; default: break; }
}
static bool mute_(int i) { const thing_t *t = &THING[i]; if (t->act || t->has || *t->say) return false; if (ev(E_END)) for (int k = 0; k < NEWS_N; k++) if (NEWS[k].i == i) return false; return true; }      // plain furniture: it makes its little sound, and nobody has to read about it
// walk right up to a window and the lightning answers. once each time he walks up, never while he just stands there
static int window_at(void)
{
    if (SV.f != S_U || s_mv) return -1; const room_t *R = &ROOM[SV.room]; for (int i = R->t0; i < R->t0 + R->tn; i++) { const thing_t *t = &THING[i]; if ((t->spr == SP_WINDOW || t->spr == SP_OCULUS) && s_kx >= t->x && s_kx < t->x + t->w && s_ky == t->y + 1) return SV.room * 32 + t->x; }
    if (R->wall == WL_GLASS && s_ky == 1 && thing_at(SV.room, s_kx, 0, false) < 0) { int sd; if (way_(SV.room, s_kx, s_ky, S_U, &sd) < 0) return SV.room * 32 + s_kx / 4; }      // a whole wall of glass
    return -1;
}
static void window_step(void)
{
    static int was = -1, hit = -1; static uint32_t came, struck; if (s_mode != M_WALK || s_qa < s_qb) return; const int w = window_at(); if (w != was) { was = w; came = w >= 0 && !ev(E_END) && s_ms - struck > (w == hit ? 6000u : 1200u) ? s_ms : 0; }
    if (came && s_ms - came > 220) { came = 0; hit = w; struck = s_bolt = s_ms; a_thunder(); }
}
static uint32_t s_asked; static void askup_(void)      // A only shows you what to do. A again does it for you. the same as On The Prowl
{
    if (s_asked && s_ms - s_asked < 2800) { s_asked = 0; raise_(); if (s_mode == M_HUNT) lift_button(&s_lift, true); return; } s_asked = s_ms; a_ask();
}
static void touch_(int i)
{
    const thing_t *t = &THING[i]; const bool was = looked(i), got = got_(t); s_poke = i; s_poket = s_ms; *lookb_(i) |= 1 << (i & 7); if (t->has == H_PORTRAIT) { if (!ev(E_GEAR)) q_say(W_NONE, "A painting. The eyes follow you. All of them do."); else if (got) q_say(W_NONE, PORT[t->id][1]); else askup_(); return; } if (ev(E_END) && (!t->has || got)) for (int k = 0; k < NEWS_N; k++) if (NEWS[k].i == i) { q_say(W_NONE, NEWS[k].say); return; }
    if (t->act) { act_(i); return; } if (t->has == H_SPIRIT && !got && !ev(E_GEAR)) { a_giggle(); q_say(W_NONE, "Something in there giggles. It won't come out."); return; }
    if (t->has == H_NONE) a_prop(t->spr); if (!*t->say) return; if (t->has && got) { q_say(W_NONE, part_(i, true)); return; } q_say(W_NONE, part_(i, t->has ? false : was)); switch (t->has) { case H_JEWEL: q_found(F_JEWEL, t->id); break; case H_NOTE: q_found(F_NOTE, t->id); break; case H_ITEM: q_found(F_ITEM, t->id); break; case H_SPIRIT: s_spx = i; keep_out(i); break; case H_KEEP: q_found(F_KEEP, t->id); break;
    default: break; }
}
// what the friends have noticed since you last talked
static const struct { uint8_t who; const char *say; } HEARD[] = {
    { 0, "IS BRANDT AWAKE? GOOD. TELL HIM HE STILL HAS MY LADLE." },
    { 0, "THE CAT IS BACK? HIDE THE FISH. HIDE ALL THE FISH." },
    { 0, "FINCH TASTED MY SOUP. ONE EYEBROW WENT UP. ONE! I NEARLY CRIED." },
    { 0, "YOU FED THE BIG DOOR? AND YOU DIDN'T USE ANY SALT?" },
    { 0, "I KNOW THAT LIGHT! MISS CLARA SNUCK DOWN HERE WITH IT EVERY NIGHT, FOR THE COOKIES." },
    { 0, "YOU'RE GOING TO SEE HER? TAKE SOUP. SHE HASN'T EATEN SINCE 1892." },
    { 0, "THIRTEEN PLATES WENT OUT. THIRTEEN CAME BACK EMPTY. THIRTEEN!" },
    { 0, "MADAM LAUGHED AT DINNER. OUT LOUD! I DROPPED A WHOLE POT." },
    { 1, "MISS VIOLET WANTS A WEDDING MARCH. I HAVE BEEN READY FOR A HUNDRED YEARS." },
    { 1, "THERE IS A BAT IN MY TUBA. THE TWINS SAY HE CAME WITH IT." },
    { 1, "SOMEBODY RANG THE TOWER BELL. A LITTLE FLAT. I LIKED IT." },
    { 1, "SHE USED TO SING BY THAT LANTERN. HER SISTER STOOD IN THE HALL, PRETENDING NOT TO LISTEN." },
    { 1, "IF SHE ASKS YOU TO DANCE, START WITH YOUR LEFT FOOT." },
    { 1, "THERE IS DANCING IN THE BALLROOM! GO AND SEE. YOU CAN'T BE WORSE THAN PIKE." },
    { 1, "MADAM SANG TODAY. IT WAS TERRIBLE. IT WAS WONDERFUL." },
    { 2, "THE COLONEL SAYS HE'LL WALK ME DOWN THE AISLE. THE MOOSE IS THE BEST MAN." },
    { 2, "FINCH IRONED MY VEIL. HE DIDN'T SAY A WORD. HE JUST DID IT." },
    { 2, "A RED KEY? CLARA PAINTED HER DOOR RED TO ANNOY HER SISTER. IT WORKED." },
    { 2, "SHE LEFT A LIGHT ON? ALL THIS TIME? OH, I'M GOING TO CRY ON MY DRESS." },
    { 2, "DON'T BE AFRAID OF HER. SHE ONLY MISSES SOMEBODY. I KNOW WHAT THAT'S LIKE." },
    { 2, "THE CLOCKS ARE GOING AGAIN! MAYBE THE MAIL IS, TOO. I'M WRITING TO WILLIAM." },
    { 2, "TWO SISTERS, FRIENDS AGAIN. THAT'S BETTER THAN A WEDDING. ALMOST." },
    { 3, "THE DUCHESS SLEPT ON THE BEAR. THE BEAR IS BEING VERY BRAVE ABOUT IT." },
    { 3, "YOU WENT OUT ON THE ROOF? IN THE RAIN? GOOD MAN!" },
    { 3, "HALF THE LITTLE ONES FOUND ALREADY! YOU'VE GOT A NOSE FOR IT, SIR!" },
    { 3, "WHERE DID YOU GET THAT? CLARA WALKED OUT INTO A STORM, ALL ALONE. BRAVER THAN I EVER WAS." },
    { 3, "SHE'S NOT WICKED, YOU KNOW. SHE'S SAD. IT LOOKS THE SAME IN THE DARK." },
    { 3, "I DANCED WITH LADY MORTIMER! I STEPPED ON HER FEET! SHE HASN'T GOT ANY!" },
    { 3, "THEY HUNG THE LANTERN UP. I SALUTED IT. SO DID THE MOOSE." },
    { 4, "MRRP. (SHE BROUGHT YOU A SPOON. FINCH IS LOOKING FOR THAT SPOON.)" },
    { 4, "PRRT. (SHE'S WEARING A DOLL'S HAT. SHE HAS DECIDED TO ALLOW IT.)" },
    { 4, "MROW! (SHE RUBS HER FACE ALL OVER THE LANTERN. SHE KNOWS WHOSE IT IS.)" },
    { 4, "PRRRRRR. (EDIE IS SCRATCHING HER EARS. NOW YOU CAN SEE IT, TOO.)" },
    { 4, "PRRR. (SHE SLEEPS UNDER THE LANTERN NOW. IT'S HERS. EVERYTHING IS HERS.)" },
    { 5, "WE PUT A HAT ON THE DUCHESS! SHE LET US! SHE NEVER LETS ANYBODY!" },
    { 5, "YOU MET OLD NIBBLES? HE ONLY BITES IF YOU'RE BORING!" },
    { 5, "IF YOU KNOCK ON THE BIG DOOR'S NOSE, IT SNEEZES." },
    { 5, "AUNT CLARA MADE SHADOW PUPPETS WITH THAT! THIS IS A DOG. THIS IS A WORSE DOG." },
    { 5, "WE'RE PLAYING HIDE AND SEEK WITH EDIE! WE'VE BEEN LOOKING FOR AN HOUR!" },
    { 5, "LADY MORTIMER SMILED AT US! WE THOUGHT WE WERE IN TROUBLE!" },
    { 6, "I HAVE COUNTED THE SPOONS, SIR. THERE ARE TWELVE. THERE SHOULD BE THIRTEEN." },
    { 6, "A RED KEY, SIR? TOP OF THE GRAND STAIRS. I'VE JUST CHANGED THE SHEETS." },
    { 6, "YOU FOUND MY NOTE, SIR. I KEPT THAT SECRET FOR A LONG TIME. IT WAS HEAVY." },
    { 6, "MISS CLARA SAID IT WOULDN'T GO OUT. I CHECKED EVERY NIGHT, SIR. SHE WAS RIGHT." },
    { 6, "MADAM IS AT THE END OF THE HALL. BE KIND, SIR. SHE HAS FORGOTTEN HOW." },
    { 6, "DINNER IS OVER, SIR. I HAVE WAITED A VERY LONG TIME TO SAY THAT." },
    { 6, "I DUSTED MISS CLARA'S PICTURE. IT'S ON THE WALL AGAIN, SIR. NEXT TO HER SISTER'S." },
    { 7, "THERE'S A RED DOOR AT THE TOP OF THE STAIRS. I NEVER COULD OPEN IT. WOULD YOU?" },
    { 7, "I MISSED SO MANY BIRTHDAYS. WE'RE HAVING ALL OF THEM. TODAY SHE'S TEN." },
    { 7, "ALL TWELVE CAME BACK TO THE TABLE. I LEARNED EVERY ONE OF THEIR NAMES." },
    { 7, "SO I COULD FIND MY WAY HOME. SHE WAS ALWAYS THE CLEVER ONE." },
    { 8, "MOTHER SAID GOOD NIGHT. I SAID IT BACK. THEN SHE SAID IT AGAIN!" },
    { 8, "SOMEBODY'S STILL HIDING. I KNOW WHO! I'M NOT TELLING! ...OKAY. LISTEN TO YOUR POLTERPOOM. THEY WHISPER." },
    { 8, "I KNEW ABOUT THE LANTERN! I WANTED YOU TO FIND IT BY YOURSELF." },
};
static bool news_on(int k) { switch (k) {
    case 0: return gh(G_MAESTRO);
    case 1: return gh(G_CAT);
    case 2: return gh(G_BUTLER);
    case 3: return bits(SV.fed) > 3;
    case 4: return lamp();
    case 5: return ev(E_EASTOPEN) && !ev(E_END);
    case 6: return ev(E_END);
    case 7: return SV.extra & 2;
    case 8: return gh(G_BRIDE);
    case 9: return gh(G_TWINS);
    case 10: return ev(E_BELL);
    case 11: return lamp();
    case 12: return ev(E_EASTOPEN) && !ev(E_END);
    case 13: return ev(E_END);
    case 14: return SV.extra & 2;
    case 15: return gh(G_COLONEL);
    case 16: return gh(G_BUTLER);
    case 17: return has(I_RED_KEY) && !lamp();
    case 18: return lamp();
    case 19: return ev(E_EASTOPEN) && !ev(E_END);
    case 20: return ev(E_END);
    case 21: return SV.extra & 2;
    case 22: return gh(G_CAT);
    case 23: return ev(E_LADDER);
    case 24: return bits(SV.spirits) > 5;
    case 25: return lamp();
    case 26: return ev(E_EASTOPEN) && !ev(E_END);
    case 27: return ev(E_END);
    case 28: return SV.extra & 2;
    case 29: return gh(G_BUTLER);
    case 30: return gh(G_TWINS);
    case 31: return lamp();
    case 32: return ev(E_END);
    case 33: return SV.extra & 2;
    case 34: return gh(G_CAT);
    case 35: return has(I_STAR_SEAL);
    case 36: return bits(SV.fed) > 3;
    case 37: return lamp();
    case 38: return ev(E_END);
    case 39: return SV.extra & 2;
    case 40: return gh(G_CHEF);
    case 41: return has(I_RED_KEY) && !lamp();
    case 42: return SV.notes >> 15 & 1;
    case 43: return lamp();
    case 44: return ev(E_EASTOPEN) && !ev(E_END);
    case 45: return ev(E_END);
    case 46: return SV.extra & 2;
    case 47: return !lamp();
    case 48: return 1;
    case 49: return SV.spirits == 0xFFF;
    case 50: return SV.extra & 2;
    case 51: return 1;
    case 52: return SV.spirits != 0xFFF;
    case 53: return SV.extra & 2;
    } return false; }
static uint64_t s_told_; static int news_(int who) { for (int k = (int)(sizeof HEARD / sizeof *HEARD) - 1; k >= 0; k--) if (HEARD[k].who == who && !(s_told_ >> k & 1) && news_on(k)) return k; return -1; }      // the newest thing they haven't told you yet
static void pal_say(int i)
{
    static uint8_t n[9]; static const char *const P[9][3] = { { "TASTE THIS! IT NEEDS NOTHING! ...IT NEEDS SALT.", "I COOKED FOR THIRTEEN. ONE PLATE ALWAYS COMES BACK FULL.", "SOUP IS READY! SOUP IS ALWAYS READY!" }, { "SIT, SIT! NOT THERE. THAT IS THE PIANO.", "MISS CLARA SANG THE HIGH NOTES. NOBODY HAS HIT THEM SINCE.", "AGAIN! FROM THE TOP! WITH FEELING!" }, { "WILLIAM IS BRINGING CAKE. HE SAID SO IN 1892.", "YOU HAVE KIND EYES. I KNOW I'VE SEEN THEM BEFORE.", "I LIKE IT HERE. THE MIRRORS ARE EXCELLENT." }, { "THE MOOSE AND I HAVE TALKED. WE'RE FRIENDS NOW.", "GOOD AIM, SIR! YOU SHOOT LIKE A MORTIMER!", "I NEVER HIT ANYTHING, YOU KNOW. DON'T TELL THE BEAR." }, { "PRRRRRR. (SHE'S SITTING ON YOUR FOOT.)", "MRRP. (SHE LOOKS AT THE EMPTY AIR BESIDE YOU, AND PURRS.)", "MROW. (THAT MEANS FISH. IT ALWAYS MEANS FISH.)" }, { "WE'RE HIDING! DON'T TELL ANYBODY!", "WE DIDN'T TAKE YOUR POLTERPOOM. WE KNOW WHO DID!", "SHE'S BETTER AT HIDE AND SEEK THAN US. SHE'S THE BEST ONE." }, { "ANYTHING YOU NEED, YOUNG MASTER.", "MADAM HAD A SISTER, SIR. WE DON'T SAY HER NAME AT DINNER.", "I HAVE KEPT A ROOM FOR YOU, SIR. SINCE BEFORE YOU WERE BORN." }, { "SEVENTY THREE, SEVENTY FOUR... NOW I'VE LOST COUNT AGAIN. GOOD.", "CLARA WOULD HAVE LIKED YOU, JAY.", "TEN PAST MIDNIGHT. ISN'T THAT WONDERFUL?" }, { "TAG. YOU'RE IT.", "THE HOUSE ONLY LISTENS TO FAMILY. THAT'S YOU!", "YOU CAN HAVE MY CHAIR SOMETIMES. NOT ALL THE TIMES." } }; const int g = HOME[i].g, k = news_(i); if (g == G_LADY && lamp() && !(SV.extra & 2)) { s_inend = false; q_scene(SC_CLARA); SV.extra |= 2; return; } if (g == 20) a_giggle(); else a_wail(g); if (k >= 0) s_told_ |= 1ull << k; q_say(g == 20 ? W_EDIE : g == G_LADY ? W_LADY : W_GHOST + g, k >= 0 ? HEARD[k].say : P[i][n[i]++ % 3]);
}
static uint32_t s_arts; static int facing_(void) { static const int8_t DX[4] = { 0, 0, -1, 1 }, DY[4] = { -1, 1, 0, 0 }; const int x = s_kx + DX[SV.f], y = s_ky + DY[SV.f]; int i = thing_at(SV.room, x, y, false); if (i >= 0 && SV.f == S_D) return -1; if (i < 0) i = thing_at(SV.room, x, y, true); if (i < 0) i = thing_at(SV.room, s_kx, s_ky, true); if (i >= 0 && !*THING[i].say && !THING[i].act && THING[i].has != H_PORTRAIT && !THING[i].s && THING[i].y) return -1; return i; }
// ---------------------------------------------------------------- the gear comes out
typedef struct { uint8_t room; const char *s, *say; } sig_t; static const sig_t SIG[8] = { { R_STUDY, "MOTHER . . . STOPPED . . . ALL . . . THE . . . CLOCKS", "Your mother lived here too, Miss Mortimer?" }, { R_CRYPT, "CLARA . . . NEVER . . . CAME . . . BACK", "Clara? Who's Clara? ...Why do I know that name?" }, { R_GRAVE, "SHE . . . NEVER . . . VISITS", "Who never visits who? Miss Mortimer, are you out here?" }, { R_OBSERV, "WE . . . COUNTED . . . STARS . . . HERE", "One big stool, and one very small one. Huh." }, { R_EAST, "DO . . . NOT . . . SIT . . . DOWN", "Do not sit down. Got it. Easy." }, { R_MHALL, "YOU . . . FOUND . . . MY . . . FLOOR", "It's a nice floor, Miss Mortimer. Lots of toys." }, { R_LADYBED, "SHE . . . CRIES . . . AT . . . MIDNIGHT", "Who does? Every clock stopped at midnight... oh." }, { R_CONSERV, "THE . . . GARDEN . . . MISSED . . . ME", "It got a bit carried away. When were you last in here?" } };
static int sig_here(void) { if (!ev(E_GEAR)) return -1; for (int i = 0; i < 8; i++) if (SIG[i].room == SV.room && !(SV.sig >> i & 1)) return i; return -1; }
static int secret_(void) { if (!(SV.spirits & 1) && SV.room == R_FOYER) return -1; for (int i = 0; i < SECRETS_N; i++) if (SECRET[i].room == SV.room && !(SV.secrets >> i & 1) && !(SECRET[i].jewel >= 0 && SV.jewels >> SECRET[i].jewel & 1) && !(SV.room == R_LIBRARY && ev(E_STUDY)) && !(SV.room == R_STUDY && ev(E_SAFE))) return i; return -1; }
// things that matter are easy to reach: next to one, or on its corner, is close enough. he doesn't have to face it.
// anything big still has a back, and nobody looks at a wardrobe from behind. a small thing (a stool) works from every side
static int near_(void)
{
    int best = -1, bd = 99; for (int i = ROOM[SV.room].t0; i < ROOM[SV.room].t0 + ROOM[SV.room].tn; i++) {
        const thing_t *t = &THING[i]; if (!t->act && (!t->has || t->has == H_PORTRAIT || got_(t))) continue; const int dep = t->s ? t->s : 1, x1 = t->x + t->w - 1, y0 = t->y - dep + 1;
        const int dx = s_kx < t->x ? t->x - s_kx : s_kx > x1 ? s_kx - x1 : 0, dy = s_ky < y0 ? y0 - s_ky : s_ky > t->y ? s_ky - t->y : 0; if (dx > 1 || dy > 1) continue; if (s_ky < y0 && (t->w > 1 || dep > 1)) continue;
        const int c = (dx + dy) * 2 + looked(i); if (c < bd) { bd = c; best = i; }
    }
    return best;
}
static int aim_(void) { const int i = facing_(); if (i >= 0 && !mute_(i)) return i; if (s_live >= 3 || art_here() >= 0 || pal_near() >= 0) return -1; const int n = near_(); return n >= 0 ? n : i; }
static int live_(void) { if (!ev(E_GEAR)) return 0; const bool roam = roamer() != 0; if ((s_sp >= 0 || roam) && close_()) return 1; const int i = facing_(); if (!s_mv && i >= 0 && THING[i].has == H_PORTRAIT && !got_(&THING[i])) return 2; if (roam) return 0; return sig_here() >= 0 ? 3 : secret_() >= 0 ? 4 : 0; }
static void raise_(void) { const int l = live_(), g = ghost_in(SV.room); if (l == 1) { if (g) hunt_begin(g, 0, ROOM[SV.room].theme); else { s_calm = s_sp >= 20 ? s_sp - 18 : SV.spirits ? 1 : 0; hunt_begin(G_SPIRIT, s_sp, ROOM[SV.room].theme); } } else if (l == 2) hunt_begin(K_SCAN, THING[facing_()].id, 0); else if (l == 4) hunt_begin(K_EYE, secret_(), ROOM[SV.room].theme); else if (l == 3) { const int i = sig_here(); SV.sig |= 1 << i; q_box(SIG[i].s, NULL); q_say(W_JAY, SIG[i].say); } }
static void ended_(void) { set_ev(E_END); TUNE(TU_EDIE, 200, false, 30); if (SV.notes == 0xFFFF) q_scene(SC_EDIE); q_say(W_NONE, "There's one more letter on the foyer table, in purple crayon: ONE HOUSE. PAID IN FULL. IT'S YOURS, JAY. LOVE, EDIE. P.S. I WON HIDE AND SEEK."); q_say(W_JAY, "I own a manor. With roommates.|I'm going to need more cereal."); if (SV.notes != 0xFFFF || SV.jewels != 0xFFFFFF || SV.spirits != 0xFFF || SV.ports != 0xFFF) { static char e[150]; const int n = 12 - bits(SV.spirits); if (n) { snprintf(e, sizeof e, "YOU CAUGHT ALL THE BIG ONES. THAT COUNTS!|%d OF MY FRIENDS %s STILL HIDING, THOUGH. CAN YOU FIND %s?", n, n == 1 ? "IS" : "ARE", n == 1 ? "HIM" : "THEM"); q_say(W_EDIE, e); } else q_say(W_EDIE, "THERE ARE STILL THINGS HIDDEN IN YOUR HOUSE, JAY! WANT TO PLAY?"); } if (!lamp()) q_say(W_EDIE, "AUNT CLARA LEFT SOMETHING BEHIND THE RED DOOR. FIND IT, AND SHOW MOTHER!|WE'LL BE UP IN THE STAR ROOM."); wake_(); }
static void ante_ok(void) { set_ev(E_ANTE); a_unlock(); }
static void caught_(void)
{
    const int k = s_kind, v = s_var; { const int e = k == G_SPIRIT ? v == 30 ? 8 : v < 12 ? 9 + v : -1 : k < G_N ? k - 1 : -1; if (e >= 0) { const uint32_t q = (s_ms - s_ont) / 200; SV.tm[e] = q > 255 ? 255 : q < 1 ? 1 : q; } } if (k == K_SCAN) { q_found(F_PORT, v); return; } if (k == K_EYE) { SV.secrets |= 1 << v; g_save = true; q_say(W_NONE, SECRET[v].say); if (SECRET[v].jewel >= 0) q_found(F_JEWEL, SECRET[v].jewel); return; } if (k == G_SPIRIT) { s_sp = -1; if (v == 30) { q_say(W_NONE, "Old Nibbles goes in with a very long BLOOP. Two gold coins float up: the twins', and one of his own."); coin_got(5); coin_got(6); return; } if (v >= 20) { if (++SV.ante < 3) { q_wait(400); q_call(ante_next); } else { q_say(W_NONE, "The candles come back. The big door lets go."); q_call(ante_ok); } } else { q_found(F_SPIRIT, v); } return; }
    hush_(); q_found(F_BOSS, k); static const char *const L[G_N] = { "", "GASTON! I'M GASTON! I MAKE THE SOUP! OH, THANK YOU. TAKE THE CELLAR KEY.", "BRANDT! MAESTRO BRANDT! I REMEMBER EVERY NOTE! OH, AND I STOLE THIS FROM THE ELEVATOR.", "VIOLET. I'M VIOLET, AND I SAID YES. MY COIN IS BURIED WITH ME. LOOK FOR MY NAME, OUT BACK.", "PIKE! COLONEL PIKE! AND THE MOOSE STARTED IT! THIS OPENS THE CRYPT, AND THE GARDEN GATE.", "PRRRRRR. (SOMETHING JINGLES ON HER COLLAR.)", "I'M IDA! HE'S OTTO! YOU WIN! OUR COIN IS IN THE POOL. IT WENT SPLASH!", "FINCH, SIR. AT YOUR SERVICE. YOU HAVE MISS CLARA'S CHIN. ...MY COIN, SIR.", "" }; static const uint8_t I[G_N] = { 0, I_CELLAR_KEY, I_BUTTON_3, I_MOON_SEAL, I_IRON_KEY, I_ATTIC_KEY, I_STAR_SEAL, I_SUN_SEAL, 0 }; if (k == G_LADY) { q_scene(SC_END); q_call(ended_); return; } q_say(W_GHOST + k, L[k]); { static const char *const O[G_N] = { "", "", "He bows to the piano. It forgives him.", "She puts the ring on, and holds it up to the light. She isn't leaving. She likes it here.", "He shakes the moose by the hoof.", "You let her out. She goes back to her bowl like nothing happened.", "You let them out. They run in a circle, and then they run in the other circle.", "He finds a very small smudge on the table, and begins." }; if (O[k]) if (*O[k]) q_say(W_NONE, O[k]); } if (k != G_BRIDE && k != G_TWINS && k != G_BUTLER) q_found(F_ITEM, I[k]); { const int c = k == G_CHEF ? 0 : k == G_MAESTRO ? 1 : k == G_COLONEL ? 3 : k == G_CAT ? 4 : k == G_BUTLER ? 7 : -1; if (c >= 0) coin_got(c); } if (k == G_CHEF) { q_say(W_JAY, "I did it! I caught a ghost! With a vacuum! ...Who do I even tell?"); q_say(W_NONE, "You let him out again. It seems polite. He straightens his hat, and goes straight back to his soup."); q_say(W_JAY, "He wasn't scary. He just forgot who he was.|And he gave me a coin, with his own face on it. What's THAT for?"); q_say(W_NONE, "Out in the foyer, a very big door licks its lips."); q_say(W_NONE, "The PolterPoom crackles."); q_box("LOST . . . IN . . . MY . . . HOUSE", NULL); q_say(W_JAY, "Okay. Don't panic, ma'am. I'll catch the ghosts, and I'll find you.|I only came here about a house. I don't know how this happened."); q_say(W_NONE, "It crackles once more, all by itself: EVERY GHOST LOVED SOMETHING."); q_say(W_JAY, "So they've all forgotten who they are, and they all lost something. Bring it back, and out comes the ghost."); q_say(W_NONE, "When you see a little radio, a ghost wants to talk. Press B to listen.|When you see a little POOM, there's a ghost right here. Raise yours up!"); q_say(W_NONE, "Not sure where to go? Press B for the map.|On the map, press A for your bag, the spirit box and everything else."); q_call(breathe_); } if (k == G_BUTLER) { q_wait(500); q_call(black_); q_wait(900); q_say(W_JAY, "The lights! All of them! Oh no. That means the fuse box. That means the CELLAR."); } if (k == G_MAESTRO) q_say(W_JAY, "The third floor. Great. Higher AND darker.");
}
static bool s_film; static uint32_t s_tin0, s_tidle; static void scene_end(int sc) { if (sc == SC_INTRO && s_film) { s_film = false; s_mode = M_TITLE; s_tin0 = s_ms - 2700; s_tidle = s_ms; TUNE(TU_MANOR, 230, true, 30); return; } s_mode = M_WALK; if (sc == SC_SHELF) { arrive_now(); } if (sc == SC_INTRO) { set_ev(E_INTRO); hush_(); SV.room = R_FOYER; put_at(PX_FOYER_IN, PY_FOYER_IN, S_U); s_din = s_ms; arrive_(); q_wait(500); q_say(W_JAY, "Hello? It's Jay! I got your letter! ...Nobody. And the door just locked itself. Great."); q_scene(SC_GONE); q_say(W_JAY, "Hey! Who took my device?|...And who ELSE is in here?"); q_say(W_NONE, "Walk with the arrows. A looks at whatever is in front of you."); } if (sc == SC_BALL || sc == SC_EDIE) hush_(); }
// ---------------------------------------------------------------- the title
static bool s_film; static uint32_t s_tidle; static int s_trow, s_tsub; static uint32_t s_tin0; static void new_(void) { const uint8_t o = SV.opt, a = SV.aim; memset(&SV, 0, sizeof SV); SV.ver = VER; SV.opt = o; SV.aim = a; SV.room = R_FOYER; SV.x = PX_FOYER_IN; SV.y = PY_FOYER_IN; SV.lift = 1; s_hr = 4; memset(s_dg, 0, sizeof s_dg); s_qa = s_qb = 0; put_at(PX_FOYER_IN, PY_FOYER_IN, S_U); }
static bool saved_(void) { return ev(E_INTRO); }
static int s_fork; static void fork_(int n) { int x = n % 2 ? 10 + n % 22 : 82 + n % 14, y = 0; for (int k = 0; k < 6; k++) { const int a = x + (n * (k + 3) * 7 >> 2) % 13 - 6, b = y + 4; for (int e = -1; e < 2; e++) line(x + e, y, a + e, b, e ? 0 : 1); line(x + 1, y, a + 1, b, 1); if (k == 2) line(a, b, a + (n & 4 ? 9 : -9), b + 7, 1); x = a; y = b; } }      // the bolt itself, somewhere new each time
static void title_draw(void)
{
    const uint32_t in = s_ms - s_tin0; const float t = in / 1000.f; if (s_tsub == 2) { opt_draw(s_row, false); return; } box(0, 0, 128, 64, 0); const int dy = ir((1 - ease(t / 1.8f)) * 34); house_(dy, ev(E_END) ? 26 : 0); if (!ev(E_END)) { static const uint8_t W[4][2] = { {48, 28}, {75, 36}, {29, 43}, {94, 36} }; const int k = (int)(s_ms / 2300 % 4); if (s_ms % 2300 > 400 && s_ms % 2300 < 1500 && s_ms / 70 % 7) box(W[k][0], W[k][1] + dy, 3, 5, 1); if (s_ms % 9000 < 700) { box(61, 28 + dy, 5, 5, 0); dot(62, 30 + dy, 1); dot(64, 30 + dy, 1); } if (s_fork && s_ms - s_bolt < 520) { fork_(s_fork); fork_(s_fork + 377); } if (bolt_()) for (int i = 0; i < 1024; i++) fb[i] = ~fb[i]; rain_(9); }
    for (int i = 0; i < 3; i++) { const float a = t * (.5f + i * .13f) + i * 2; const int x = 100 + ir(sinf(a) * 24), y = 14 + i * 5 + ir(cosf(a * 1.7f) * 6), f = s_ms / 90 + i & 1; box(x - 3, y - 1, 7, 3, 0); dot(x, y, 1); dot(x - 1, y - f, 1); dot(x + 1, y - f, 1); dot(x - 2, y - f + (f ? 0 : 1), 1); dot(x + 2, y - f + (f ? 0 : 1), 1); }
    if (t < 1.4f) return; if (!s_tsub) { const float u = drop_((t - 1.4f) / .7f); const int w = Jw("MORTIMER MANOR", 1), y = ir(-20 + u * 55); box(60 - w / 2 - 3, y - 1, w + 11, 19, 0); rim_(60 - w / 2 - 2, y, w + 9, 17, 0); Jm("MORTIMER MANOR", y + 3, 1, 1); if (t > 2.6f && s_ms / 600 & 1) { box(39, 53, 50, 11, 0); Tm("PRESS A", 64, 55, 1); } return; }
    static const char *const N[5] = { "CONTINUE", "NEW GAME", "STORY FILM", "OPTIONS", "LEAVE" }; box(28, 5, 72, 55, 0); rim_(29, 6, 70, 53, 0); int j = 0; for (int i = 0; i < 5; i++) { if (!i && !saved_()) continue; const int y = 9 + (j++) * 10 + (saved_() ? 0 : 5); if (i == s_trow) box(32, y - 1, 64, 9, 1); Tm(s_tsub == 3 && i == 1 ? "START OVER?" : N[i], 64, y, i != s_trow); }
}
static void title_step(uint8_t hit)
{
    if (hit || s_ms - s_tidle > 60000) s_tidle = s_ms; if (!s_tsub && s_ms - s_tidle > 45000) { s_tidle = s_ms; hush_(); s_film = true; scene_begin(SC_INTRO); return; }      // leave it alone and it tells you the story
    static uint32_t struck; if (struck && s_ms - struck > 620) { struck = 0; s_tsub = 1; s_trow = saved_() ? 0 : 1; s_tidle = s_ms; return; } if (struck) return;      // A brings the lightning down. then the menu
     if (s_tsub == 2) { if (hit & K_B) { s_tsub = 1; a_no(); } if (hit & (K_U | K_D)) { s_row = (s_row + (hit & K_D ? 1 : 2)) % 3; a_tick(); } else opt_key(hit, s_row); return; } if (!s_tsub) { if (hit & K_A) { if (s_ms - s_tin0 < 2200) { s_tin0 = s_ms - 2700; return; } struck = s_bolt = s_ms; s_fork = 1 + rnd() * 1000; a_thunder(); } return; }
    if (hit & (K_U | K_D)) { do s_trow = (s_trow + (hit & K_D ? 1 : 4)) % 5; while (!s_trow && !saved_()); s_tsub = 1; a_tick(); } if (hit & K_B) { s_tsub = 0; a_no(); } if (hit & K_A) { if (s_trow == 0) { a_yes(); hush_(); s_mode = M_WALK; s_din = s_ms; put_at(SV.x, SV.y, SV.f); arrive_(); } else if (s_trow == 1) { if (saved_() && s_tsub != 3) { s_tsub = 3; a_tick(); return; } a_yes(); hush_(); new_(); s_film = false; scene_begin(SC_INTRO); } else if (s_trow == 2) { a_yes(); hush_(); s_film = true; scene_begin(SC_INTRO); } else if (s_trow == 3) { s_tsub = 2; s_row = 0; a_yes(); } else g_leave = true; }
}
// ---------------------------------------------------------------- walking
static void run_queue(void)
{
    while (s_mode == M_WALK && s_qa < s_qb) { if (s_mv) return; if (s_qw) { if ((int32_t)(s_ms - s_qw) < 0) return; s_qw = 0; s_qa++; continue; } const step_t s = s_q[s_qa]; if (s.op == Q_WAIT) { s_qw = s_ms + s.ms; if (!s_qw) s_qw = 1; return; } s_qa++; switch (s.op) {
        case Q_SAY: talk_(s.a, s.s, 0); break; case Q_ASK: talk_(s.a, s.s, 1); break; case Q_FOUND: found_(s.a, s.b); break; case Q_SCENE: scene_begin(s.a); break; case Q_BOXQ: s_hard = 0; s_bwho = "E. MORTIMER"; s_box0 = !ev(E_BOXSEEN); set_ev(E_BOXSEEN); s_after = -1; box_begin(s.s, s.t); break; case Q_CALL: if (s.f) s.f(); else if (s.a == 99) { const thing_t *t = &THING[s.ms]; static const int8_t DX[5] = { 0, 1, -1, 0, 0 }, DY[5] = { 1, 0, 0, -1, 0 }; int x = t->x, y = t->y; for (int k = 0; k < 4; k++) { const int a = t->x + (DX[k] > 0 ? t->w : DX[k]), b = t->y + DY[k]; if (walk_ok(SV.room, a, b) && !(a == s_kx && b == s_ky)) { x = a; y = b; break; } } spirit_out(t->id, x, y); } else { s_mode = s.a; s_pi = 0; } break; } }
}
static void walk_step(uint8_t hit, uint8_t held)
{
    if (!s_calmroom && s_qa >= s_qb && calm_(SV.room) && secret_() < 0 && s_ms - s_din > 600) { s_calmroom = true; if (!ghost_in(SV.room) && !blackout()) { a_calm(); popup_(s_px + 8, s_py - 6, "ALL FOUND!"); } } alive_step(big_(SV.room) || s_qa < s_qb || roamer() || (s_live && s_live < 4) || SV.room == R_BALLROOM);
    window_step(); call_step(); haunt_step(s_qa < s_qb); const int g = ghost_in(SV.room); s_live = s_qa < s_qb ? 0 : live_(); if (s_ms - s_din < 260) return; if (!g_nochip && lift_feed(&s_lift, s_pitch, s_pull, s_live && s_qa >= s_qb, s_ms)) { raise_(); if (s_mode == M_WALK) { if (s_live != 3) lift_button(&s_lift, false); } if (s_live == 3) lift_button(&s_lift, false); return; } if (!s_mv) { run_queue(); if (s_mode != M_WALK || s_qa < s_qb) return; }      // a step is always finished first
    static uint32_t early; if (hit & K_A && s_mv) early = s_ms;      // A in the middle of a step counts the moment the step ends
    static const int8_t DX[4] = { 0, 0, -1, 1 }, DY[4] = { -1, 1, 0, 0 }; if (s_mv) { const float v = s_dt / (set_done(2) ? .125f : .185f) * 16; const float tx = s_kx * 16, ty = s_ky * 16; s_walk += v / 32; if (fabsf(tx - s_px) + fabsf(ty - s_py) <= v) { const float o = v - fabsf(tx - s_px) - fabsf(ty - s_py); s_px = tx; s_py = ty; s_mv = false; SV.x = s_kx; SV.y = s_ky; a_step(s_steps++); (void)o; } else { s_px += cl(tx - s_px, -v, v); s_py += cl(ty - s_py, -v, v); } if (s_mv) return; }
    if (early) { if (s_ms - early < 300) hit |= K_A; early = 0; }
    if (hit & K_B) { if (ringing()) answer_(); else if (ev(E_GEAR)) map_open(); else { a_no(); q_say(W_JAY, !ev(E_CASE) ? "I put it on the little stool, by the front door. I should look there." : !ev(E_COATS) ? "IT IS ASLEEP WITH THE COATS, the note says." : "IT WENT TO DINNER, the note says."); } return; } if (hit & K_A) { s_idle = s_ms; if (s_live == 1) { askup_(); return; } const int i = aim_(); if (i >= 0) { const thing_t *t = &THING[i]; if (i != facing_() && !mute_(i)) SV.f = s_kx < t->x ? S_R : s_kx >= t->x + t->w ? S_L : s_ky < t->y ? S_D : S_U; touch_(i); if (s_mode == M_HUNT) lift_button(&s_lift, true); return; } if (s_live >= 3) { askup_(); return; } { const int a = art_here(); if (a >= 0) { s_arts |= 1 << a; q_say(W_NONE, ART_SAY[a]); return; } } { const int p = pal_near(); if (p >= 0) { pal_say(p); return; } } static uint32_t no; if (s_ms - no > 300) { no = s_ms; a_tick(); } return; }
    static uint32_t turned; static int want = -1; int d = -1; const uint8_t K[4] = { K_U, K_D, K_L, K_R }; for (int i = 0; i < 4; i++) if (hit & K[i]) d = want = i; if (d < 0) { if (want >= 0 && held & K[want]) d = want; else for (int i = 0; i < 4; i++) if (held & K[i]) d = want = i; } if (d < 0) { want = -1; return; } s_idle = s_ms;
    if (SV.f != d) { SV.f = d; turned = s_ms; const int nx = s_kx + DX[d], ny = s_ky + DY[d]; int sd; if (walk_ok(SV.room, nx, ny) || way_(SV.room, s_kx, s_ky, d, &sd) >= 0) {} return; } if (s_ms - turned < 75) return;
    int side = 0; const int w = way_(SV.room, s_kx, s_ky, d, &side); static uint32_t bump; if (w == 200) { if (s_ms - bump < 500) return; bump = s_ms; if (blackout()) { a_locked(); q_say(W_NONE, "Dead. The whole house is dark. The fuse box must have tripped."); } else if (!ev(E_POWER)) { a_locked(); q_say(W_NONE, "An old elevator. You push the button. Nothing. No power."); } else lift_open(); return; } if (w < 0 && SV.room == R_FOYER && d == S_D && s_kx == PX_FOYER_IN && s_ky == PY_FOYER_IN && s_ms - bump > 500) { bump = s_ms; a_locked(); q_say(W_NONE, ev(E_END) ? "Your own front door. You could leave any time you like. You don't want to." : "The front door. It locked itself behind you, and the handle's gone cold. The only way is in."); return; } if (w >= 0) { if (door_open(w) || s_ms - bump > 500) { bump = s_ms; through_(w, side); } return; }
    if (step_ok(SV.room, s_kx, s_ky, s_kx + DX[d], s_ky + DY[d])) { s_kx += DX[d]; s_ky += DY[d]; s_mv = true; } else if (s_ms - bump > 420) { bump = s_bumpt = s_ms; s_bumpd = d; a_bump(); } (void)g;
}
static void arrow_(void)
{
    float x, y; if (ev(E_GEAR) || s_mode != M_WALK || s_qa < s_qb || haunted(&x, &y) != 3) return; const int i = aim_(), a = !ev(E_CASE) ? A_CASE : !ev(E_COATS) && SV.room != R_DINING ? A_COATS : A_DBELL; if (i >= 0 && THING[i].act == a) return;
    int X, Y; at3_(x, y, &X, &Y); if (big_(SV.room)) Y += 8; Y += (a == A_CASE ? -10 : a == A_COATS ? -34 : -24) - (int)(fabsf(sinf(s_ms / 210.f)) * 4); for (int k = 0; k < 2; k++) { const int c = k, g = 1 - k; box(X - 1 - g, Y - 8 - g, 3 + g * 2, 6 + g, c); for (int j = 0; j < 5 + g; j++) box(X - 4 - g + j, Y - 3 + j, 9 + g * 2 - j * 2, 1 + g, c); }
}
static void job_strip(void); static void door_sign(void);
static void walk_draw(void)
{
    room_view(); if (s_digt > s_ms) for (int i = 0; i < 12; i++) { const int u = (int)((s_ms / 14 + i * 13) % 40); box(s_ox + PX_DIG * 16 + 8 + (i - 6) * u / 9, s_oy + PY_DIG * 16 + 4 - u + u * u / 26, 2, 2, 1); } const int hx = s_ox + ir(s_px) + 8, hy = s_oy + ir(s_py) + 1; if (s_mode != M_WALK) { if (s_mode == M_TALK && s_ms < s_shock + 900 && s_shock) {} return; } arrow_(); if (s_ms < s_shock) bubble_(hx, hy, 3); else if (ringing()) ring_icon(hx, hy); else if (s_live && s_qa >= s_qb) { if (s_asked && s_ms - s_asked < 2800) liftart_(hx, hy, s_ms - s_asked); else bubble_(hx, hy, 2); } else if (!s_mv) { const int i = aim_(); if (i >= 0 ? !looked(i) && !mute_(i) : art_here() >= 0 && !(s_arts >> art_here() & 1)) bubble_(hx, hy, 1); else { const int p = i < 0 ? pal_near() : -1; if (p >= 0 && (news_(p) >= 0 || (HOME[p].g == G_LADY && lamp() && !(SV.extra & 2)))) bubble_(hx, hy, 1); } }
    { float hx_, hy_; if (s_qa >= s_qb && s_live != 1 && haunted(&hx_, &hy_) == 1) { const float dx = hx_ - s_px - 8, dy = hy_ - s_py - 8, D = hypotf(dx, dy) + .1f; for (int i = 0; i < 3; i++) { const int u = (int)((s_ms / 55 + i * 9) % 27); if (u < 20) { const int x = hx + ir(dx / D * (9 + u * .7f)), y = hy + 8 + ir(dy / D * (9 + u * .7f) + qs_(u * 20 + i * 80) * 1.3f); box(x - 1, y - 1, 3, 3, s_bright); dot(x, y, !s_bright); if (u < 14) { dot(x + 1, y, !s_bright); dot(x, y - 1, !s_bright); dot(x + 1, y - 1, !s_bright); } } } if (SV.opt & O_DARK && fabsf(dx) > 13) { const int d = dx > 0 ? 1 : -1, k = (int)(s_ms / 140 % 3), x = d > 0 ? 121 : 6; box(x - 5, 26, 11, 13, 0); for (int j = 0; j < 5; j++) box(x + d * (j + k - 3), 28 + j, 1, 9 - j * 2, 1); } } }      // his breath goes cold, and drifts the right way
    bumped_(hx, hy); door_sign(); job_strip(); if (s_tune.n && s_hum && s_ms - s_hum < 4000 && !ev(E_END)) { const int u = (int)((s_ms - s_hum) / 40 % 30); T_note(hx + 8 + ir(qs_(u * 14) * 2), hy + 4 - u / 2, 1); } const uint32_t b = s_ms - s_banner; if (b < 1900 && !(s_live && s_ms - s_idle > 500)) { const char *n = ROOM[SV.room].name; const int w = Tw(n), y = b < 200 ? -12 + (int)b * 13 / 200 : b > 1700 ? 1 - (int)(b - 1700) * 13 / 200 : 1; box(61 - w / 2, y - 1, w + 7, 13, 0); rim_(62 - w / 2, y, w + 5, 11, 0); T(n, 65 - w / 2, y + 2, 1); }
}
static uint32_t s_still; static int s_mapu;
static void door_sign(void)      // standing at a door, he can read where it goes
{
    if (s_mv || s_ms - s_banner < 1900 || s_qa < s_qb || s_live == 1 || ringing()) return; int side = 0, w = way_(SV.room, s_kx, s_ky, SV.f, &side), dir = SV.f; for (int k = 0; k < 4 && w < 0; k++) { w = way_(SV.room, s_kx, s_ky, k, &side); dir = k; } if (w < 0) return; const int to = w == 200 ? -1 : side ? DOOR[w].a : DOOR[w].b; if (w != 200 && DOOR[w].look == 1 && !door_open(w)) return; const char *n = w == 200 ? "ELEVATOR" : SV.seen >> to & 1 ? ROOM[to].name : "SOMEWHERE NEW";
    const bool shut = w == 200 ? !ev(E_POWER) || blackout() : !door_open(w); const int W_ = Tw(n) + 13, X = 64 - W_ / 2; box(X - 3, 0, W_ + 6, 13, 0); rim_(X - 2, 1, W_ + 4, 11, 0); const int c = X + 4, y = 6; if (shut) { box(c - 3, y - 1, 7, 5, 1); rim_(c - 2, y - 4, 5, 5, 0); dot(c, y + 1, 0); } else for (int i = 0; i < 4; i++) { if (dir == S_U) box(c - i, y - 3 + i, i * 2 + 1, 1, 1); else if (dir == S_D) box(c - i, y + 3 - i, i * 2 + 1, 1, 1); else if (dir == S_L) box(c - 3 + i, y - i, 1, i * 2 + 1, 1); else box(c + 3 - i, y - i, 1, i * 2 + 1, 1); } T(n, X + 11, 3, 1);
}
static void job_strip(void)      // his job, along the bottom. it turns up when it changes, and again if he's been wandering
{
    if (ev(E_END) || !ev(E_INTRO)) return; const int h = hint_now(); if (s_qa < s_qb || s_ms - s_banner < 1900) return; if (h != s_jobn) { s_jobd = s_jobn >= 0 && hint_done(s_jobn); s_jobn = h; s_jobt = s_ms; if (s_jobd) a_yes(); } uint32_t in = s_ms - s_jobt; if (in > 75000) { s_jobt = s_ms; s_jobd = false; in = 0; } if (in > 5600 || s_live == 1 || ghost_in(SV.room) == G_LADY) return;
    const int y = in < 180 ? 64 - (int)in * 11 / 180 : in > 5400 ? 53 + (int)(in - 5400) * 11 / 200 : 53; const bool tick = s_jobd && in < 1500; char b[40]; if (tick) snprintf(b, sizeof b, "DONE!"); else if (HINT[h].k == 4) snprintf(b, sizeof b, "LITTLE GHOSTS: %d LEFT", 12 - bits(SV.spirits)); else snprintf(b, sizeof b, "%s", JOB[h]); const int w = Tw(b) + 12, x = 64 - w / 2; box(x - 4, y - 1, w + 8, 13, 0); box(x - 3, y, w + 6, 11, 1); rim_(x, y + 2, 7, 7, -1); if (tick) { box(x + 1, y + 3, 5, 5, 1); line(x + 1, y + 5, x + 3, y + 7, 0); line(x + 3, y + 7, x + 8, y + 1, 0); } else if (s_ms / 300 & 1) box(x + 2, y + 4, 3, 3, 0); T(b, x + 11, y + 2, 0);
}
static void iris_(float u) { cm_clear(); cm_disc(s_ox + ir(s_px) + 8, s_oy + ir(s_py) + 12, u * 118); cm_apply(); }
// ---------------------------------------------------------------- the outside of it all
void g_aim(float turn, float pitch, float pull) { s_turn = turn; s_pitch = pitch; s_pull = pull; }
void *g_keep(int *n) { *n = sizeof SV; return &SV; }
void g_begin(uint32_t ms)
{
    for (int i = 0; i < 256; i++) s_sin[i] = sinf(i * PI / 128); for (int i = 0; i < 128; i++) s_far[i] = expf(-i / 26.f); s_ms = s_tin0 = s_tidle = ms; s_film = false; s_bolt = ms - 5000; s_shock = s_quake = s_honk = s_ring = ms; s_rnd = ms * 7919 + 1; s_din = ms; s_idle = ms; s_call = s_told = s_pref = s_hwas = s_hfull = s_jobn = -1; s_toldt = s_breath = ms; SV.more |= SV.spirits & 0xFFF; s_callend = ms;
    if (sizeof SV != 0 && SV.ver != VER || SV.room >= ROOMS_N || SV.f > 3 || SV.lift > 5 || SV.ante > 3 || SV.aim > 4) { memset(&SV, 0, sizeof SV); SV.aim = 2; new_(); } if (!walk_ok(SV.room, SV.x, SV.y)) { const room_t *R = &ROOM[SV.room]; int bx = 0, by = 0, bd = 999; for (int d = 0; d < DOORS_N; d++) for (int q = 0; q < 2; q++) if ((q ? DOOR[d].b : DOOR[d].a) == SV.room) { int x, y, f; inn_(SV.room, q ? DOOR[d].sb : DOOR[d].sa, q ? DOOR[d].pb : DOOR[d].pa, &x, &y, &f); const int e = abs(x - SV.x) + abs(y - SV.y); if (e < bd) { bd = e; bx = x; by = y; } } (void)R; SV.x = bx; SV.y = by; }      // somebody moved the furniture since last time
    if (ev(E_GEAR)) SV.ev |= 1u << E_CASE | 1u << E_COATS;      // an older save already has it
    if (ev(E_EASTOPEN)) SV.fed = 0xFF;      // or already got through the big door
    put_at(SV.x, SV.y, SV.f); s_mode = M_TITLE; s_tsub = 0; TUNE(TU_MANOR, 230, true, 30);
}
void g_frame(uint32_t ms, uint8_t hit, uint8_t held)
{
    { static uint32_t all3; const uint8_t K3 = K_L | K_A | K_B; if ((held & K3) != K3) all3 = 0; else if (!all3) all3 = ms | 1; else if (ms - all3 > 2000) { g_leave = true; all3 = 0; return; } }      // Left + A + B for two seconds, from anywhere: save and go back to the POOM's menu
    s_dt = cl((ms - s_ms) / 1000.f, 0, .1f); s_ms = ms; static uint32_t stepped, sec; if (ms - stepped > 200) stepped = ms - 33; if (s_mode != M_TITLE && ms - sec >= 1000) { sec = ms; SV.secs++; } int steps = 0; while (ms - stepped >= 33) { stepped += 33; steps++; }
    switch (s_mode) {
    case M_TITLE: title_step(hit); break; case M_WALK: walk_step(hit, held); break; case M_TALK: if (talk_step(hit)) s_mode = M_WALK; break; case M_FOUND: if (hit & (K_A | K_B) && ms - s_fin > 450) { if (++s_fp < s_fpn && !(hit & K_B)) a_paper(); else { s_mode = s_back; s_pin = ms; a_tick(); } } break;
    case M_DOOR: { const uint32_t in = ms - s_din; if (in > 270 && !s_dhalf) { s_dhalf = true; arrive_now(); s_din = ms; s_mode = M_WALK; } break; }
    case M_HUNT: { for (int i = 0; i < steps; i++) hunt_step(held); const bool up = g_nochip || lift_feed(&s_lift, s_pitch, s_pull, true, ms); if (s_h <= H_ON && (hit & K_B || (!up && s_h == H_ON))) { s_h = H_AWAY; s_hin = ms; a_away(); } if (s_h == H_AWAY && ms - s_hin > 270) { s_mode = M_WALK; if (!LOOKING && roamer() && s_kind != G_LADY) { show_(560); s_dash = ms + 1200; run_off(); s_rnext = ms + 9000; a_giggle(); } lift_button(&s_lift, false); s_idle = ms; } if (s_h == H_GOT && s_got > (LOOKING ? 12 : GOT_END)) { s_mode = M_WALK; lift_button(&s_lift, false); caught_(); } break; }
    case M_BOX: { for (int i = 0; i < steps; i++) box_step(held); const bool done = s_locked && s_boxw >= (int)strlen(s_boxs); if ((hit & (K_A | K_B) && done) || (hit & K_B && !s_box0)) { a_away(); if (s_after >= 0) { s_mode = M_WALK; if (done && s_boxt) { q_say(W_NONE, s_boxt); heard_out(); } } else s_mode = M_WALK; s_after = -1; lift_button(&s_lift, false); } break; }
    case M_MENU: menu_step(hit); break; case M_SCENE: scene_step(hit); break; case M_LIFT: lift_step(hit); break; case M_CLOCK: clock_step(hit); break; case M_SAFE: safe_step(hit); break; case M_PIANO: piano_step(hit); break; case M_HATS: case M_KNOCK: case M_JOKE: case M_STILL: tw_step(hit, steps); break; }
    if (s_mode != M_WALK && s_mode != M_HUNT) lift_feed(&s_lift, s_pitch, s_pull, false, ms); g_busy = s_mode == M_HUNT || s_mode == M_BOX; g_mute = SV.opt & O_MUTE; tunes_();
    if (s_mode == M_WALK && !s_tune.n) { static uint32_t next; if (!next || ms - next > 60000) next = ms + 5000; if ((int32_t)(ms - next) > 0) { next = ms + 6000 + (s_rnd >> 8) % 9000; rnd(); if (!ev(E_END)) { const room_t *R = &ROOM[SV.room]; if (R->fl == 0 || R->theme == TH_BATH) a_drip(); else if (s_rnd >> 9 & 1 && !s_live) { if (s_calmroom) TUNE(TU_WHISTLE, 150, false, 22); else tune_(TU_MANOR, 13, 250, false, 13); s_hum = s_ms; } else a_far(s_rnd >> 12); if (R->wall == WL_SKY || (R->wall == WL_GLASS && s_rnd & 1024)) { s_bolt = ms; a_thunder(); } } } }
    if (s_mode != M_WALK && s_mode != M_HUNT && s_mode != M_DOOR && (int32_t)(s_showt - ms) > 0) show_(700); cls(); switch (s_mode) { case M_TITLE: title_draw(); break; case M_WALK: walk_draw(); if (ms - s_din < 260) iris_((ms - s_din) / 260.f); break; case M_DOOR: walk_draw(); iris_(1 - (ms - s_din) / 260.f); break; case M_TALK: room_view(); if (ms < s_shock) bubble_(s_ox + ir(s_px) + 8, s_oy + ir(s_py) + 1, 3); talk_draw(); break; case M_FOUND: found_draw(); break; case M_HUNT: hunt_draw(); break; case M_BOX: box_draw(); break; case M_MENU: menu_draw(); break; case M_SCENE: scene_draw(); break; case M_LIFT: lift_draw(); break; case M_CLOCK: clock_draw(); break; case M_SAFE: safe_draw(); break; case M_PIANO: piano_draw(); break; case M_HATS: case M_KNOCK: case M_JOKE: case M_STILL: tw_draw(); break; }
    lights_();
}
#undef snd
