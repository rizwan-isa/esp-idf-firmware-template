/* Logging helpers: one tag per module, plus a boot banner with version and reset reason. */
#pragma once

#include "esp_log.h"

#ifdef __cplusplus
extern "C" {
#endif

void app_log_boot_banner(void);

#ifdef __cplusplus
}
#endif
