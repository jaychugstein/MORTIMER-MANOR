// Mortimer Manor: everything but the hardware. By Jay Chugstein. MIT License.
#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "ui.h"
extern uint8_t LED[9][3]; extern bool g_leave, g_nochip, g_busy, g_mute, g_save;
void *g_keep(int *size);                  // what gets saved
void g_begin(uint32_t ms);                // after the save has been put back
void g_aim(float turn, float pitch, float pull);      // which way the POOM points, in degrees, and how hard it's being pulled
void g_frame(uint32_t ms, uint8_t hits, uint8_t held);
void snd(int in, int ms, int f0, int f1, int vol, int kind);
