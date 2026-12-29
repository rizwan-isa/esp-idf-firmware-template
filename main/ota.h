/* HTTPS over-the-air updates with rollback protection. */
#pragma once

#include <stdbool.h>
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/* True if this boot runs a newly updated image that has not been confirmed yet. */
bool ota_is_pending_verify(void);

/* Confirms the running image so the bootloader keeps it. Call after the self-test passes. */
esp_err_t ota_confirm_running_image(void);

/* Rejects the running image and reboots into the previous one. Does not return on success. */
void ota_rollback_and_reboot(void);

/* Downloads the image at url over HTTPS. Reboots into it on success. */
esp_err_t ota_update_from_url(const char *url);

#ifdef __cplusplus
}
#endif
