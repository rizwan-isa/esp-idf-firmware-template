#include "ota.h"

#include "esp_crt_bundle.h"
#include "esp_https_ota.h"
#include "esp_log.h"
#include "esp_ota_ops.h"
#include "esp_system.h"

static const char *TAG = "ota";

bool ota_is_pending_verify(void)
{
    const esp_partition_t *running = esp_ota_get_running_partition();
    esp_ota_img_states_t state;
    if (esp_ota_get_state_partition(running, &state) != ESP_OK) {
        return false;
    }
    return state == ESP_OTA_IMG_PENDING_VERIFY;
}

esp_err_t ota_confirm_running_image(void)
{
    if (!ota_is_pending_verify()) {
        return ESP_OK;
    }
    esp_err_t err = esp_ota_mark_app_valid_cancel_rollback();
    ESP_LOGI(TAG, "new image confirmed: %s", esp_err_to_name(err));
    return err;
}

void ota_rollback_and_reboot(void)
{
    ESP_LOGE(TAG, "self-test failed, rolling back");
    esp_ota_mark_app_invalid_rollback_and_reboot();
}

esp_err_t ota_update_from_url(const char *url)
{
    if (!url || url[0] == '\0') {
        return ESP_ERR_INVALID_ARG;
    }
    esp_http_client_config_t http = {
        .url = url,
        .crt_bundle_attach = esp_crt_bundle_attach,
        .timeout_ms = 15000,
        .keep_alive_enable = true,
    };
    esp_https_ota_config_t cfg = {
        .http_config = &http,
    };

    ESP_LOGI(TAG, "checking %s", url);
    esp_err_t err = esp_https_ota(&cfg);
    if (err == ESP_OK) {
        ESP_LOGI(TAG, "update written, restarting");
        esp_restart();
    }
    ESP_LOGW(TAG, "update failed: %s", esp_err_to_name(err));
    return err;
}
