/*
 * Engineering Services ESP-IDF firmware template.
 *
 * Boot flow:
 *   1. Log a boot banner (version, reset reason, running partition).
 *   2. If this is a newly updated image, run the self-test and confirm it,
 *      or roll back to the previous image.
 *   3. Connect to Wi-Fi if an SSID is configured.
 *   4. Check for firmware updates periodically if an update URL is configured.
 *
 * Replace the self-test and the main loop with your product logic.
 */
#include <string.h>

#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "nvs_flash.h"
#include "sdkconfig.h"

#include "app_log.h"
#include "ota.h"
#include "wifi.h"

static const char *TAG = "app";

/* Return true if the board is healthy enough to keep this firmware. */
static bool self_test(void)
{
    ESP_LOGI(TAG, "self-test: placeholder, always passes");
    return true;
}

void app_main(void)
{
    app_log_boot_banner();

    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }
    ESP_ERROR_CHECK(err);

    bool pending = ota_is_pending_verify();
    if (pending) {
        ESP_LOGW(TAG, "running an unconfirmed update");
    }

    bool wifi_ok = false;
    if (strlen(CONFIG_ES_WIFI_SSID) > 0) {
        wifi_ok = wifi_sta_connect(CONFIG_ES_WIFI_SSID, CONFIG_ES_WIFI_PASSWORD, 20000) == ESP_OK;
        if (!wifi_ok) {
            ESP_LOGW(TAG, "Wi-Fi not connected");
        }
    } else {
        ESP_LOGI(TAG, "no Wi-Fi SSID configured, staying offline");
    }

    if (pending) {
        if (self_test()) {
            ota_confirm_running_image();
        } else {
            ota_rollback_and_reboot();
        }
    }

    TickType_t last_check = xTaskGetTickCount();
    while (true) {
        /* Your application code goes here. */
        if (wifi_ok && strlen(CONFIG_ES_OTA_URL) > 0 && !ota_is_pending_verify()) {
            TickType_t elapsed = xTaskGetTickCount() - last_check;
            if (elapsed >= pdMS_TO_TICKS(CONFIG_ES_OTA_CHECK_PERIOD_S * 1000)) {
                last_check = xTaskGetTickCount();
                ota_update_from_url(CONFIG_ES_OTA_URL);
            }
        }
        ESP_LOGI(TAG, "alive");
        vTaskDelay(pdMS_TO_TICKS(10000));
    }
}
