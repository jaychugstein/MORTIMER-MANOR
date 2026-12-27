// The spirit box rings. Somebody dead would like a word. By Jay Chugstein. MIT License.
static bool way_open(int d) { if (door_open(d)) return true; const int l = DOOR[d].lock; return l < 32 && has(l); }
static int s_pref = -1; static int spirit_next(void)      // who asks next: somebody close by, whose thing he could actually get to
{
    uint8_t q[ROOMS_N]; uint64_t was = 1ull << SV.room; int a = 0, b = 0; q[b++] = SV.room; while (a < b) { const int r = q[a++]; for (int d = 0; d < DOORS_N; d++) { const int o = DOOR[d].a == r ? DOOR[d].b : DOOR[d].b == r ? DOOR[d].a : -1; if (o < 0 || was >> o & 1 || !way_open(d)) continue; was |= 1ull << o; q[b++] = o; } if (ROOM[r].lift >= 0 && ev(E_POWER) && !blackout()) for (int i = 0; i < 6; i++) if (lift_has(i) && !(was >> LROOM[i] & 1)) { was |= 1ull << LROOM[i]; q[b++] = LROOM[i]; } }
    if (s_pref >= 0 && !heard_(s_pref) && !home_(s_pref) && was >> where_(H_SPIRIT, s_pref) & 1) return s_pref; for (int e = 0; e < 2; e++) for (int n = 0; n < b; n++) { const room_t *R = &ROOM[q[n]]; for (int i = R->t0; i < R->t0 + R->tn; i++) if (THING[i].has == H_SPIRIT) { const int k = THING[i].id; if (!heard_(k) && !home_(k) && (e || got_keep(k) || was >> where_(H_KEEP, k) & 1)) return k; } } return -1;
}
static bool ringing(void) { return s_call >= 0 && !ghost_in(SV.room) && s_sp < 0 && (!s_live || s_live > 2) && s_qa >= s_qb; }
static void call_step(void)
{
    if (!ev(E_GEAR)) return; if (s_call < 0 && (int32_t)(s_breath - s_ms) > 0) return; const int h = hint_now();      // let him look around between calls
    if (s_hwas < 0) s_told = s_hfull = h;      // he's just come back to a saved game. he knows what he was doing
    if (h != s_hwas) { s_hwas = h; s_hat = s_ms; if (s_call >= 0 && s_call < 100) s_call = -1; } if (s_call >= 100 && SV.spirits >> (s_call - 100) & 1) s_call = -1;
    if (ghost_in(SV.room) || s_sp >= 0 || (s_live && s_live < 3) || s_qa < s_qb || s_ms - s_din < 1500) return; const bool last = HINT[h].k == 4; if (s_call < 0) {
        if (!last && !ev(E_END) && h != s_told && s_ms - s_hat > (HINT[h].clue ? 6000u : 45000u)) { s_call = h; s_rings = 0; s_ringt = 0; }
        else if (SV.ghosts >> G_CHEF & 1 && opens_() < 2 && s_ms - s_callend > (last && !opens_() ? 5000u : s_pref >= 0 ? 20000u : 120000u)) { const int k = spirit_next(); s_callend = s_ms; if (k >= 0) { s_call = 100 + k; s_rings = 0; s_ringt = 0; } } }
    if (s_call >= 0 && (!s_ringt || s_ms - s_ringt > (s_rings < 5 ? 2400u : 9000u))) { s_ringt = s_ms; s_rings++; a_ring(); }
}
static const char *caller_(int c)      // who's on the other end
{
    if (c >= 100) return SPIRIT_N[c - 100]; const hint_t *h = &HINT[c]; if (h->k == 3) return GNAME[h->id]; if (h->k == 2) return h->id == I_SHEET_MUSIC ? GNAME[G_MAESTRO] : h->id == I_WINDING_KEY ? GNAME[G_TWINS] : h->id == I_FISH ? GNAME[G_CAT] : h->id == I_BELL_CLAPPER ? GNAME[G_BUTLER] : h->id == I_MOON_SEAL ? GNAME[G_BRIDE] : "E. MORTIMER"; return h->k == 1 && h->id == E_DBELL ? GNAME[G_CHEF] : h->k == 1 && h->id == E_RING ? GNAME[G_BRIDE] : ev(E_END) ? "EDIE" : "E. MORTIMER";
}
static int s_tellc; static void tell_(int c)      // two words to tune, once. then he knows it for good: it's on the map, and it's never asked again
{
    s_tellc = c; s_bkeys = 2; s_toldt = s_ms; s_breath = s_ms + 30000; s_bwho = caller_(c); s_hard = cl(pairs_() / 12.f, 0, 1);
    if (c >= 100) { const int k = c - 100; const char *t = job_(k); SV.more |= 1u << (12 + k); SV.known |= 1u << k; g_save = true; if (s_pref == k) s_pref = -1; box_begin(CALL[k][0], t); } else { const char *t = todo_(c); s_told = s_hfull = c; box_begin(HINT[c].box, t); }
    s_after = 0; s_box0 = false; s_callend = s_ms;
}
static void answer_(void) { const int c = s_call; s_call = -1; tell_(c); }
static void heard_out(void)      // the first time, he finds out where to look it up
{
    if (!(SV.known >> 15)) { SV.known |= 1u << 15; q_say(W_NONE, "Forget what they said? It's marked on the map. Press B."); }
}
static void box_menu(void)      // what did they say, again? straight out, no tuning. one after another, and then the story again
{
    static int turn; const int h = hint_now(); const bool story = HINT[h].k != 4 && !ev(E_END); int L[13], n = 0; if (story && h != s_told) { if (s_call == h) s_call = -1; tell_(h); return; } if (story) L[n++] = h; for (int k = 0; k < 12; k++) if (open_(k)) L[n++] = 100 + k; if (!n) { const int k = spirit_next(); if (k >= 0) { tell_(100 + k); return; } L[n++] = h; }
    const int c = L[turn++ % n]; s_mode = M_WALK; q_say(W_NONE, c >= 100 ? job_(c - 100) : HINT[c].todo);
}
static void ring_icon(int x, int y)      // a little radio. the POOM picture means raise it, and this one means listen
{
    static const char *const RADIO[12] = { "...........##.", "..........##..", ".........##...", "##############", "#............#", "#.##########.#", "#............#", "#..##....#.#.#", "#.####..#.#..#", "#..##....#.#.#", "#............#", "##############" };
    const uint32_t q = s_ms - s_ringt; int Y = y - 16 - (q < 700 ? (int)(s_ms / 60 & 1) : (int)(s_ms / 400 & 1)); if (Y < 1) Y = 1; const bool new_ = __builtin_popcount(SV.more >> 12 & 0xFFF) < 3 || s_rings > 9;      // the B is only there until he knows, or if he's been ignoring it
    if (new_ && s_ms / 900 & 1) { box(x - 6, Y, 13, 13, 0); rim_(x - 5, Y + 1, 11, 11, 1); T("B", x - 2, Y + 3, 0); } else { box(x - 8, Y + 2, 16, 11, 0); box(x + 1, Y - 1, 7, 5, 0); for (int j = 0; j < 12; j++) for (int i = 0; i < 14; i++) if (RADIO[j][i] == '#') dot(x - 7 + i, Y + j, 1); box(x - 4 + (int)(s_ms / 130 % 8), Y + 5, 1, 1, 0); }
    const int k = (int)(s_ms / 170 % 4), cy = Y + 7; for (int s = -1; s < 2; s += 2) for (int i = 0; i < k; i++) { const int X = x + s * (11 + i * 3); box(X - 1, cy - 2 - i, 3, 5 + i * 2, 0); box(X, cy - 1 - i, 1, 3 + i * 2, 1); dot(X - s, cy - 2 - i, 1); dot(X - s, cy + 2 + i, 1); }
}
