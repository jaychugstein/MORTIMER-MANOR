// MORTIMER MANOR, for the POOM. By Jay Chugstein. MIT License.
#include "esp_ota_ops.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "game.h"
#include "gfx.h"
#include "hw.h"
#include "nvs.h"
#include "nvs_flash.h"
#include <string.h>
static bool s_nvs;
static void load_(void) { s_nvs = nvs_flash_init() == ESP_OK; nvs_handle_t h; if (!s_nvs || nvs_open("manor", NVS_READONLY, &h) != ESP_OK) return; int n; void *k = g_keep(&n); size_t got = n; if (nvs_get_blob(h, "keep", k, &got) != ESP_OK || got < 98 || got > (size_t)n) memset(k, 0, n); nvs_close(h); }
static void save_(void) { nvs_handle_t h; if (!s_nvs || nvs_open("manor", NVS_READWRITE, &h) != ESP_OK) return; int n; const void *k = g_keep(&n); if (nvs_set_blob(h, "keep", k, n) == ESP_OK) nvs_commit(h); nvs_close(h); }
void app_main(void)
{
    const esp_partition_t *p = esp_partition_find_first(ESP_PARTITION_TYPE_APP, ESP_PARTITION_SUBTYPE_APP_OTA_0, NULL), *b = esp_ota_get_boot_partition(); if (p && (!b || b->address != p->address)) esp_ota_set_boot_partition(p);      // whatever happens, a restart goes back to the POOM's menu
    load_(); hw_init(); g_begin((uint32_t)(esp_timer_get_time() / 1000)); uint32_t saved = 0;
    for (;;) {
        const uint32_t t = (uint32_t)(esp_timer_get_time() / 1000); float turn, pitch, pull; g_nochip = !hw_aim(&turn, &pitch, &pull, g_busy); g_aim(turn, pitch, pull); hw_volume(g_mute ? 0 : 256); uint8_t held; const uint8_t hit = hw_hits(&held); g_frame(t, hit, held);
        static uint32_t hush, want; if (!hw_silent()) hush = t; if (!g_save) want = t;      // writing it down stops the chip for a moment, and you'd hear it. so it waits for a gap
        if (g_save && t - saved > 4000 && !g_busy && (t - hush > 90 || t - want > 30000)) { g_save = false; saved = t; save_(); }      // not too often, and never while you're aiming
        if (g_leave) { hw_quiet(); save_(); cls(); Jm("SLEEP WELL.", 26, 1, 1); hw_show(fb); hw_wait(); static const uint8_t off[27]; hw_leds(off); vTaskDelay(pdMS_TO_TICKS(400)); hw_menu(); }
        hw_show(fb); hw_leds((const uint8_t *)LED); const uint32_t used = (uint32_t)(esp_timer_get_time() / 1000) - t; vTaskDelay(pdMS_TO_TICKS(used < 20 ? 21 - used : 1));
    }
}
