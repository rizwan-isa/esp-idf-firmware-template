#include "app_log.h"

#include "esp_app_desc.h"
#include "esp_chip_info.h"
#include "esp_flash.h"
#include "esp_ota_ops.h"
#include "esp_system.h"

static const char *TAG = "boot";

static const char *reset_reason_str(esp_reset_reason_t r)
{
    switch (r) {
    case ESP_RST_POWERON:  return "power-on";
    case ESP_RST_SW:       return "software";
    case ESP_RST_PANIC:    return "panic";
    case ESP_RST_INT_WDT:  return "interrupt watchdog";
    case ESP_RST_TASK_WDT: return "task watchdog";
    case ESP_RST_WDT:      return "other watchdog";
    case ESP_RST_BROWNOUT: return "brownout";
    case ESP_RST_DEEPSLEEP:return "deep sleep wake";
    default:               return "other";
    }
}

void app_log_boot_banner(void)
{
    const esp_app_desc_t *app = esp_app_get_description();
    const esp_partition_t *running = esp_ota_get_running_partition();
    esp_chip_info_t chip;
    uint32_t flash_size = 0;

    esp_chip_info(&chip);
    esp_flash_get_size(NULL, &flash_size);

    ESP_LOGI(TAG, "%s %s (%s %s)", app->project_name, app->version, app->date, app->time);
    ESP_LOGI(TAG, "IDF %s, %d core(s), flash %lu MB", app->idf_ver, chip.cores,
             (unsigned long)(flash_size / (1024 * 1024)));
    ESP_LOGI(TAG, "reset reason: %s", reset_reason_str(esp_reset_reason()));
    if (running) {
        ESP_LOGI(TAG, "running from %s at 0x%lx", running->label, (unsigned long)running->address);
    }
}
