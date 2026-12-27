/* How the POOM is held. Works the same sitting up, leaning back or lying on your side, because everything is measured against the POOM itself, not against flat.
   pitch: tipping the top edge towards you or away. it only ever means something compared with a moment ago. turn: pointing it left and right.
   x is right, y is the top edge, z is out of the screen. Nothing here knows about the chip, so test/hold_test.c runs this exact file on a computer. */
#pragma once
#include <math.h>
#include <stdbool.h>
#include <string.h>
typedef struct { float g[3], bias[3], lo[3], hi[3], sum[3], g0[3], pitch, turn, right, lean, pull, vote, top, t; int n, learned; bool on, flip, over, table, was_busy; } hold_t;
static float hd_wrap(float v) { while (v > 180) v -= 360; while (v < -180) v += 360; return v; }
static bool hold_step(hold_t *h, const float *acc, const float *gyr, float dt, bool busy)
{
    if (dt > .2f) dt = .2f; if (dt < 0) dt = 0;
    const float m = sqrtf(acc[0] * acc[0] + acc[1] * acc[1] + acc[2] * acc[2]); if (m < .1f || m != m) return false; h->pull = m;
    /* nobody plays with the screen facing the floor. if it reads that way for 30 seconds more than not, the chip is on the other side of the board */
    const float vz = h->flip ? -acc[2] : acc[2]; h->vote += (vz < -.5f * m ? -dt : vz > .5f * m ? dt : 0); if (h->vote > 40) h->vote = 40; if (h->vote < -30) { h->vote = 0; h->flip = !h->flip; h->on = false; h->bias[0] = -h->bias[0]; h->bias[2] = -h->bias[2]; }
    /* and nobody holds it upside down */
    const float ty = h->over ? -acc[1] : acc[1]; h->top += (ty < -.5f * m ? -dt : ty > .5f * m ? dt : 0); if (h->top > 40) h->top = 40; if (h->top < -30) { h->top = 0; h->over = !h->over; h->on = false; h->bias[0] = -h->bias[0]; h->bias[1] = -h->bias[1]; }
    const float sz = h->flip ? -1 : 1, sy = h->over ? -1 : 1, sx = sz * sy, a[3] = {acc[0] * sx, acc[1] * sy, acc[2] * sz}, w0[3] = {gyr[0] * sx, gyr[1] * sy, gyr[2] * sz};
    if (!h->on) { h->on = true; for (int i = 0; i < 3; i++) h->g[i] = a[i]; h->pitch = atan2f(a[1], a[2]) * 57.2958f; h->n = 0; h->t = 0; h->lean = 999; }
    const float k = dt * 9 > 1 ? 1 : dt * 9; for (int i = 0; i < 3; i++) h->g[i] += (a[i] - h->g[i]) * k; const float gm = sqrtf(h->g[0] * h->g[0] + h->g[1] * h->g[1] + h->g[2] * h->g[2]) + 1e-6f, g[3] = {h->g[0] / gm, h->g[1] / gm, h->g[2] / gm};
    /* a turning sensor never reads quite nothing when it's still, and this one can be off by several degrees a second: enough to slide the camera's picture sideways by itself.
       every second of just being held, going nowhere, the average is what "still" reads. hands shake, but they shake both ways. never while the camera is up (busy), because then turning slowly is on purpose */
    if (!h->n) { for (int i = 0; i < 3; i++) { h->lo[i] = h->hi[i] = w0[i]; h->sum[i] = 0; h->g0[i] = g[i]; } h->t = 0; h->was_busy = false; } for (int i = 0; i < 3; i++) { if (w0[i] < h->lo[i]) h->lo[i] = w0[i]; if (w0[i] > h->hi[i]) h->hi[i] = w0[i]; h->sum[i] += w0[i]; } h->n++; h->t += dt; if (busy) h->was_busy = true;
    if (h->t > 1.f) {
        bool held = h->n > 9, tb = fabsf(g[2]) > .97f; float most = 0; for (int i = 0; i < 3; i++) { const float r = h->hi[i] - h->lo[i]; if (r > most) most = r; if (fabsf(h->sum[i] / h->n) > 14 || fabsf(g[i] - h->g0[i]) > .035f) held = false; }
        h->table = held && tb && most < 1.1f; if (most > 26) held = false;
        if (held && (!h->was_busy || h->table)) { float k = 1.f / (h->learned + 1); const float least = most < 2.5f ? .4f : .1f; if (k < least) k = least; if (h->learned < 60) h->learned++; for (int i = 0; i < 3; i++) h->bias[i] += (h->sum[i] / h->n - h->bias[i]) * k; }
        h->n = 0;
    }
    if (h->table && fabsf(g[2] - h->g0[2]) + fabsf(g[1] - h->g0[1]) > .04f) h->table = false;      /* picked up */
    const float w[3] = {w0[0] - h->bias[0], w0[1] - h->bias[1], w0[2] - h->bias[2]};
    /* tipping: the turning sensor does the quick part and gravity keeps it honest. on your side gravity can't see it, so there it's the turning sensor alone */
    const float yz = sqrtf(g[1] * g[1] + g[2] * g[2]); float c = (yz - .25f) * 1.6f; if (c < 0) c = 0; if (c > 1) c = 1; const float jolt = fabsf(m - 1); if (jolt > .15f) c *= .15f / jolt; h->pitch += w[0] * dt; h->pitch += hd_wrap(atan2f(g[1], g[2]) * 57.2958f - h->pitch) * (dt * 2.5f > 1 ? 1 : dt * 2.5f) * c;
    if (h->pitch > 100000 || h->pitch < -100000) h->pitch = hd_wrap(h->pitch);
    /* pointing: around the line that runs up through your body. on your side that line lies along the POOM's long edge, so it uses the POOM's own upright instead */
    const float e = yz < .5f ? (.5f - yz) * 2 : 0, ny = g[1] + (g[1] < -.1f ? -e : e), nz = g[2], nl = sqrtf(ny * ny + nz * nz) + 1e-6f; h->turn += (w[1] * ny + w[2] * nz) / nl * dt; if (h->turn > 100000 || h->turn < -100000) h->turn = hd_wrap(h->turn);
    /* tipping it to the right. on your side gravity can't tell, so the turning sensor does that too */
    const float l = atan2f(-g[0], yz) * 57.2958f; if (h->lean > 900) h->right = h->lean = l; h->right += yz > .5f ? l - h->lean : w[1] * dt; h->lean = l; return true;
}
