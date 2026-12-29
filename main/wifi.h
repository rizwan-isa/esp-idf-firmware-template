/* Minimal Wi-Fi station helper. */
#pragma once

#include <stdbool.h>
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Starts the station and waits up to timeout_ms for an IP address. */
esp_err_t wifi_sta_connect(const char *ssid, const char *password, unsigned timeout_ms);
bool wifi_sta_is_connected(void);

#ifdef __cplusplus
}
#endif
