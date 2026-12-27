// Raising the POOM like a camera, and lowering it again. It never cares how you sit: only what changed since a moment ago.
// Two ways to notice a raise: the screen tips up, or the whole POOM is swept upward (for people who already hold it upright). By Jay Chugstein. MIT License.
#pragma once
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
typedef struct { float rest, peak, vel, jig, hold, span; uint32_t was, want, hup, off, live, sett, low, push, first, done; float dir; bool on, up, armed, asked, byhand, byhand2; } lift_t;
#define LIFT_BY 17.f      /* degrees */
static void lift_reset(lift_t *L) { L->on = false; L->up = false; }
/* pitch: degrees. pull: how hard it's being pulled, 1 is standing still. live: there's something here to raise it for */
static bool lift_feed(lift_t *L, float pitch, float pull, bool live, uint32_t ms)
{
    if (!L->on) { const bool up = L->up; *L = (lift_t){ .on = true, .rest = pitch, .was = ms, .armed = true, .sett = ms, .up = up, .peak = pitch }; return L->up; }
    float dt = (ms - L->was) / 16.f; if (dt > 6) dt = 6; L->was = ms; const float d = fabsf(pitch - L->rest); float k;
#define EASE(r) (k = 1 - powf(1 - (r), dt), k)
    const float a = pull - 1; L->jig += (fabsf(a) - L->jig) * (fabsf(a) > L->jig ? .02f : .002f) * dt; const float quiet = L->jig * 3.5f;
    if (L->up) {
        L->push = 0; if (!L->byhand) { L->low = 0; L->hup = 0; if (d > fabsf(L->peak - L->rest)) L->peak = pitch; return true; }      /* a button brought it out, so a button puts it away */
        /* he sat up, or leaned back, and it never went home: a big move away from how he was holding it is putting it down too */
        if (!L->hup) L->hup = ms; if (ms - L->hup < 650) { L->hold = pitch; L->span = pitch - L->rest; L->off = 0; } else { const float o = pitch - L->hold; if (fabsf(o) > 27 && (fabsf(L->span) < 9 || o * L->span < 0)) { if (!L->off) L->off = ms; else if (ms - L->off > 550) { L->up = false; L->dir = -o; L->done = ms; L->armed = false; L->sett = ms; L->live = 0; L->rest = pitch; L->hup = 0; return false; } } else L->off = 0; }
        if (d > fabsf(L->peak - L->rest)) L->peak = pitch; const float span = L->peak - L->rest, p = fabsf(span) < 9 ? 1 : (pitch - L->rest) / span; if (p < .32f) { if (!L->low) L->low = ms; else if (ms - L->low > 650) { L->up = false; L->dir = span; L->done = ms; L->armed = false; L->sett = ms; L->live = 0; L->rest = pitch; } } else L->low = 0; return L->up;
    }
    L->hup = 0; if (!live) { L->rest += (pitch - L->rest) * EASE(.05f); L->want = 0; L->live = 0; L->armed = true; L->push = 0; return false; }
    if (!L->armed) { L->rest += (pitch - L->rest) * EASE(.08f); L->live = 0; if (d > 7) L->sett = ms; else if (ms - L->sett > 300) L->armed = true; return false; }
    if (!L->live) { L->live = ms; L->first = ms; }
    /* swept upward: a push, then a moment of lightness as it stops */
    if (ms - L->first > 350) { if (a > .17f && a > quiet) { if (!L->push) L->push = ms; } else if (a < -.13f && -a > quiet * .8f && L->push && ms - L->push > 70 && ms - L->push < 700) { L->up = true; L->byhand = true; L->peak = pitch; L->push = 0; L->low = 0; return true; } if (L->push && ms - L->push > 700) L->push = 0; }
    float need = LIFT_BY - (ms - L->live > 2500 ? (ms - L->live - 2500) / 600.f : 0); if (need < 10) need = 10;      /* the longer you're waiting, the less it takes */
    if (d > 7 && L->done && ms - L->done < 180000 && (pitch - L->rest) * L->dir < 0) { L->rest += (pitch - L->rest) * EASE(.2f); L->want = 0; return false; }      /* that's just him putting it down again */
    if (d > need) { if (!L->want) L->want = ms; else if (ms - L->want > 150) { L->up = true; L->byhand = true; L->peak = pitch; L->want = 0; L->low = 0; return true; } } else { L->want = 0; if (d < 7) L->rest += (pitch - L->rest) * EASE(.01f); else if (ms - L->live > 9000) L->rest += (pitch - L->rest) * EASE(.004f); } return false;
}
static void lift_button(lift_t *L, bool up) { if (up) L->peak = L->rest; else L->byhand2 = L->up && fabsf(L->peak - L->rest) > 9; L->up = up; L->byhand = false; L->low = 0; if (!up) { if (L->byhand2) { L->dir = L->peak - L->rest; L->done = L->was; } L->byhand2 = false; L->armed = false; L->live = 0; } }
