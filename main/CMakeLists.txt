idf_component_register(
    SRCS "app_main.c" "app_log.c" "wifi.c" "ota.c"
    INCLUDE_DIRS "."
    PRIV_REQUIRES nvs_flash esp_wifi esp_event esp_netif esp_https_ota esp_http_client app_update esp_app_format spi_flash mbedtls
)
