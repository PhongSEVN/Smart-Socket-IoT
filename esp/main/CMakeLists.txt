idf_component_register(
    SRCS "main.c"
    INCLUDE_DIRS "."
    REQUIRES bt nvs_flash mqtt driver esp_adc esp_http_client esp_websocket_client wifi_provisioning qrcode
)
