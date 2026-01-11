
// // #include <stdio.h>
// // #include <string.h>
// // #include <stdlib.h>
// // #include <math.h>

// // #include "freertos/FreeRTOS.h"
// // #include "freertos/task.h"
// // #include "freertos/event_groups.h"

// // #include "esp_log.h"
// // #include "esp_wifi.h"
// // #include "esp_event.h"
// // #include "nvs_flash.h"
// // #include "esp_system.h"
// // #include "esp_timer.h"
// // #include "esp_task_wdt.h"

// // #include "mqtt_client.h"
// // #include "driver/gpio.h"
// // #include "esp_adc/adc_oneshot.h"

// // /* Wi-Fi Provisioning */
// // #include <wifi_provisioning/manager.h>
// // #include <wifi_provisioning/scheme_ble.h>

// // #include "qrcodegen.h"

// // static const char *TAG = "MAIN";
// // static const char *TAG_ACS = "ACS712";

// // /* ================= CONFIG ================= */
// // #define RELAY_GPIO GPIO_NUM_8

// // #define MQTT_TOPIC_RELAY "home/relay"
// // #define MQTT_TOPIC_POWER "home/power"
// // // #define MQTT_BROKER_URI "mqtt://192.168.100.159:1883"
// // #define MQTT_BROKER_URI "mqtt://14.225.210.233:1883"

// // #define ADC_UNIT ADC_UNIT_1
// // #define ADC_CHANNEL ADC_CHANNEL_2
// // #define ADC_ATTEN ADC_ATTEN_DB_12
// // #define SENSITIVITY 66.0
// // #define CALIB_FACTOR 0.95

// // /* ================= GLOBAL ================= */
// // static esp_mqtt_client_handle_t global_client = NULL;
// // static adc_oneshot_unit_handle_t adc_handle = NULL;
// // static int adc_zero_point = 0; // Giá trị Raw khi dòng 0A (Sẽ tự động Calib)
// // static bool relay_state = false; // Trạng thái Relay hiện tại

// // /* Signal Wi-Fi Connected */
// // static EventGroupHandle_t wifi_event_group;
// // #define WIFI_CONNECTED_BIT BIT0

// // /* Provisioning POP (Proof of Possession) */
// // const char *pop = "123456";

// // /* ================= GLOBAL CONFIG ================= */
// // static char service_name[12];
// // static wifi_prov_security_t security = WIFI_PROV_SECURITY_0;

// // /* ================= PROTOTYPES ================= */
// // void mqtt_init(void);
// // void calibrate_voltage_offset();

// // /* ================= QR CODE HELPER ================= */
// // void print_qr(const char *text)
// // {
// //     // Allocate memory for QR code on HEAP to avoid Stack Overflow
// //     uint8_t *qrcode = malloc(qrcodegen_BUFFER_LEN_MAX);
// //     uint8_t *tempBuffer = malloc(qrcodegen_BUFFER_LEN_MAX);
    
// //     if (!qrcode || !tempBuffer) {
// //         ESP_LOGE(TAG, "Failed to allocate memory for QR Code");
// //         if (qrcode) free(qrcode);
// //         if (tempBuffer) free(tempBuffer);
// //         return;
// //     }

// //     // Generate QR Code
// //     bool ok = qrcodegen_encodeText(text, tempBuffer, qrcode, qrcodegen_Ecc_LOW,
// //                                    qrcodegen_VERSION_MIN, qrcodegen_VERSION_MAX,
// //                                    qrcodegen_Mask_AUTO, true);
    
// //     if (!ok) {
// //         ESP_LOGE(TAG, "Failed to generate QR Code");
// //         free(qrcode);
// //         free(tempBuffer);
// //         return;
// //     }

// //     int size = qrcodegen_getSize(qrcode);
// //     int border = 2;
    
// //     printf("\n");
// //     for (int y = -border; y < size + border; y++) {
// //         for (int x = -border; x < size + border; x++) {
// //             if (qrcodegen_getModule(qrcode, x, y)) {
// //                 printf("  "); // Black (Inverted for terminal)
// //             } else {
// //                 printf("██"); // White
// //             }
// //         }
// //         printf("\n");
// //     }
// //     printf("\n");
    
// //     free(qrcode);
// //     free(tempBuffer);
// // }

// // /* ================= EVENT HANDLER ================= */
// // static void event_handler(void* arg, esp_event_base_t event_base,
// //                           int32_t event_id, void* event_data)
// // {
// //     if (event_base == WIFI_PROV_EVENT) {
// //         switch (event_id) {
// //             case WIFI_PROV_START:
// //                 ESP_LOGI(TAG, "Provisioning started");
// //                 break;
// //             case WIFI_PROV_CRED_RECV: {
// //                 wifi_sta_config_t *wifi_sta_cfg = (wifi_sta_config_t *)event_data;
// //                 ESP_LOGI(TAG, "Received Wi-Fi credentials"
// //                          "\n\tSSID     : %s"
// //                          "\n\tPassword : %s",
// //                          (const char *) wifi_sta_cfg->ssid,
// //                          (const char *) wifi_sta_cfg->password);
// //                 break;
// //             }
// //             case WIFI_PROV_CRED_FAIL: {
// //                 wifi_prov_sta_fail_reason_t *reason = (wifi_prov_sta_fail_reason_t *)event_data;
// //                 ESP_LOGE(TAG, "Provisioning failed!\n\tReason : %s"
// //                          "\n\tPlease reset to factory and retry",
// //                          (*reason == WIFI_PROV_STA_AUTH_ERROR) ?
// //                          "Wi-Fi Auth Error" : "Wi-Fi AP Not Found");
// //                 break;
// //             }
// //             case WIFI_PROV_CRED_SUCCESS:
// //                 ESP_LOGI(TAG, "Provisioning successful");
// //                 break;
// //             case WIFI_PROV_END:
// //                 // Auto-restart provisioning to keep BLE visible for scanning
// //                 ESP_LOGI(TAG, "Provisioning Ended. Auto-restarting BLE...");
// //                 wifi_prov_mgr_deinit();
// //                 wifi_prov_mgr_start_provisioning(security, NULL, service_name, NULL);
// //                 break;
// //             default:
// //                 break;
// //         }
// //     } else if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START) {
// //         esp_wifi_connect();
// //     } else if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED) {
// //         ESP_LOGI(TAG, "Disconnected. Connecting to the AP again...");
// //         esp_wifi_connect();
// //     } else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP) {
// //         ip_event_got_ip_t* event = (ip_event_got_ip_t*) event_data;
// //         ESP_LOGI(TAG, "Connected with IP Address:" IPSTR, IP2STR(&event->ip_info.ip));
// //         xEventGroupSetBits(wifi_event_group, WIFI_CONNECTED_BIT);
// //     }
// // }

// // /* ================= MQTT EVENT HANDLER (UPDATE) ================= */
// // #define MQTT_TOPIC_TIMER "home/timer"

// // static esp_timer_handle_t shutdown_timer = NULL;

// // static void shutdown_timer_callback(void* arg) {
// //     ESP_LOGI(TAG, "Timer Expired! Turning OFF Relay.");
// //     gpio_set_level(RELAY_GPIO, 0);
// //     relay_state = false;
// //     // Publish new status
// //     if (global_client) {
// //         esp_mqtt_client_publish(global_client, MQTT_TOPIC_RELAY, "0", 0, 1, 0);
// //     }
// // }

// // /* ================= MQTT EVENT HANDLER (UPDATE) ================= */
// // static void mqtt_event_handler(void *handler_args, esp_event_base_t base,
// //                                int32_t event_id, void *event_data)
// // {
// //     esp_mqtt_event_handle_t event = event_data;
// //     esp_mqtt_client_handle_t client = event->client;

// //     switch (event_id)
// //     {
// //         case MQTT_EVENT_CONNECTED:
// //             ESP_LOGI(TAG, "MQTT Connected");
// //             esp_mqtt_client_subscribe(client, MQTT_TOPIC_RELAY, 1);
// //             esp_mqtt_client_subscribe(client, MQTT_TOPIC_TIMER, 1);
// //             break;
// //         case MQTT_EVENT_DATA:
// //             if (event->topic_len == strlen(MQTT_TOPIC_RELAY) && strncmp(event->topic, MQTT_TOPIC_RELAY, event->topic_len) == 0) {
// //                 if (strncmp(event->data, "1", event->data_len) == 0) {
// //                     gpio_set_level(RELAY_GPIO, 1);
// //                     relay_state = true;
// //                     ESP_LOGI(TAG, "Relay ON (MQTT)");
// //                 } else if (strncmp(event->data, "0", event->data_len) == 0) {
// //                     gpio_set_level(RELAY_GPIO, 0);
// //                     relay_state = false;
// //                     ESP_LOGI(TAG, "Relay OFF (MQTT)");
// //                     // If manually turned OFF, cancel timer if running
// //                     if (shutdown_timer) {
// //                         esp_timer_stop(shutdown_timer);
// //                         ESP_LOGI(TAG, "Timer Cancelled due to Manual OFF");
// //                     }
// //                 }
// //             } else if (event->topic_len == strlen(MQTT_TOPIC_TIMER) && strncmp(event->topic, MQTT_TOPIC_TIMER, event->topic_len) == 0) {
// //                 // Parse Timer Duration
// //                 char time_str[16];
// //                 int len = event->data_len < sizeof(time_str) - 1 ? event->data_len : sizeof(time_str) - 1;
// //                 strncpy(time_str, event->data, len);
// //                 time_str[len] = '\0';
                
// //                 int seconds = atoi(time_str);
// //                 ESP_LOGI(TAG, "Received Timer Command: %d seconds", seconds);

// //                 // Stop existing timer if any
// //                 if (shutdown_timer) {
// //                     esp_timer_stop(shutdown_timer);
// //                 }

// //                 if (seconds > 0) {
// //                     // Start new timer
// //                     if (!shutdown_timer) {
// //                         const esp_timer_create_args_t timer_args = {
// //                             .callback = &shutdown_timer_callback,
// //                             .name = "shutdown_timer"
// //                         };
// //                         esp_timer_create(&timer_args, &shutdown_timer);
// //                     }
// //                     // Start oneshot (input is in microseconds)
// //                     esp_timer_start_once(shutdown_timer, (uint64_t)seconds * 1000000);
// //                     ESP_LOGI(TAG, "Timer Started for %d seconds", seconds);
// //                 } else {
// //                     ESP_LOGI(TAG, "Timer Cancelled");
// //                 }
// //             }
// //             break;
// //         default:
// //             break;
// //     }
// // }

// // void mqtt_init(void)
// // {
// //     esp_mqtt_client_config_t mqtt_cfg = {
// //         .broker.address.uri = MQTT_BROKER_URI
// //     };
// //     global_client = esp_mqtt_client_init(&mqtt_cfg);
// //     esp_mqtt_client_register_event(global_client, ESP_EVENT_ANY_ID, mqtt_event_handler, NULL);
// //     esp_mqtt_client_start(global_client);
// // }

// // /* ================= ACS712 Logic (UPDATED) ================= */

// // // Hàm tìm điểm 0 tĩnh (Lúc chưa có tải)
// // void calibrate_voltage_offset()
// // {
// //     long sum = 0;
// //     int sample_count = 1000;
// //     int raw;

// //     ESP_LOGI(TAG_ACS, "Calibrating Zero Point... DO NOT TURN ON LOAD");
    
// //     // Đảm bảo Relay tắt khi Calib để chuẩn nhất
// //     gpio_set_level(RELAY_GPIO, 0);
// //     relay_state = false;
// //     vTaskDelay(pdMS_TO_TICKS(500)); 

// //     for (int i = 0; i < sample_count; i++) {
// //         adc_oneshot_read(adc_handle, ADC_CHANNEL, &raw);
// //         sum += raw;
// //         // Delay siêu nhỏ để tránh đọc trùng
// //         esp_rom_delay_us(100); 
// //     }
    
// //     adc_zero_point = sum / sample_count;
// //     ESP_LOGI(TAG_ACS, "Calibration Done! Zero Point Raw: %d (Expected ~2200-2400 for 3.3V ADC)", adc_zero_point);
// // }

// // /* ================= ACS712 Logix (IMPROVED RMS) ================= */
// // float get_current_rms()
// // {
// //     // Nếu Relay tắt, ép về 0 để đẹp đội hình
// //     if (!relay_state) return 0.0;

// //     int sample_count = 0;
// //     double sum_voltage_sq = 0.0;  // Tổng bình phương điện áp
// //     double sum_voltage = 0.0;     // Tổng điện áp (để tính Mean)
// //     int voltage_raw;
// //     int voltage_mv;
    
// //     uint32_t start_tick = xTaskGetTickCount();

// //     // Sampling trong 100ms (5 chu kỳ 50Hz)
// //     // Thời gian này đủ dài để lấy trung bình chính xác
// //     while ((xTaskGetTickCount() - start_tick) < pdMS_TO_TICKS(100))
// //     {
// //         adc_oneshot_read(adc_handle, ADC_CHANNEL, &voltage_raw);
        
// //         // Chuyển sang mV (0 - 3300mV)
// //         // Lưu ý: ESP32 ADC không tuyến tính hoàn hảo ở 2 đầu, nhưng ở giữa (vùng 1.65V) thì ok.
// //         voltage_mv = voltage_raw * 3300 / 4095;
        
// //         sum_voltage += voltage_mv;
// //         sum_voltage_sq += (voltage_mv * voltage_mv);
// //         sample_count++;
        
// //         // Không delay để lấy mẫu dày đặc nhất có thể
// //     }

// //     if (sample_count == 0) return 0.0;

// //     // 1. Tính Mean (DC Offset thực tế tại thời điểm đo)
// //     double mean_voltage = sum_voltage / sample_count;

// //     // 2. Tính Variance (Phương sai) = E[X^2] - (E[X])^2
// //     //    Variance = (SumSq / N) - (Mean^2)
// //     double mean_sq = sum_voltage_sq / sample_count;
// //     double variance = mean_sq - (mean_voltage * mean_voltage);

// //     // Tránh lỗi căn bậc 2 số âm do sai số double
// //     if (variance < 0) variance = 0;

// //     // 3. Tính Vrms (của thành phần AC) = Căn bậc 2 Variance
// //     double v_rms_mv = sqrt(variance);

// //     // 4. Tính dòng điện
// //     // ACS712-30A: 66mV/A
// //     // CALIB_FACTOR: Tinh chỉnh cuối cùng
// //     float current = (v_rms_mv / SENSITIVITY) * CALIB_FACTOR;

// //     // 5. TRỪ NHIỄU NỀN (Soft Subtraction)
// //     // Hệ thống của anh đang bị nhiễu cố định khoảng 0.16A - 0.17A (35W-37W)
// //     // Thay vì cắt bỏ, ta trừ đi giá trị này để đưa điểm 0 về đúng 0
// //     float noise_floor = 0.16; 
    
// //     current = current - noise_floor;

// //     // Nếu trừ xong mà âm thì về 0
// //     if (current < 0.0) current = 0.0;

// //     // Cắt vụn vặt tí xíu còn sót lại (dưới 4W)
// //     if (current < 0.02) current = 0.0;

// //     return current;
// // }

// // void acs712_task(void *pvParameters)
// // {
// //     // Auto-reset if task hangs due to interference (Watchdog)
// //     esp_task_wdt_add(NULL);

// //     // Calib lần đầu khi khởi động task
// //     calibrate_voltage_offset();

// //     while (1)
// //     {
// //         esp_task_wdt_reset(); // I'm alive!

// //         float I = get_current_rms();
// //         float P = I * 220.0; // Giả định điện lưới 220V
        
// //         // Ngưỡng cắt nhiễu cuối cùng cho công suất
// //         if (P < 5.0) { P = 0.0; I = 0.0; }

// //         ESP_LOGI(TAG_ACS, "Relay:%s | I=%.3fA | P=%.1fW", relay_state ? "ON" : "OFF", I, P);

// //         if (global_client != NULL) {
// //             char payload[16];
// //             snprintf(payload, sizeof(payload), "%.2f", P);
// //             esp_mqtt_client_publish(global_client, MQTT_TOPIC_POWER, payload, 0, 1, 0);
// //         }

// //         vTaskDelay(pdMS_TO_TICKS(2000));
// //     }
// // }

// // /* ================= WI-FI PROVISIONING ================= */
// // static void get_device_service_name(char *service_name, size_t max)
// // {
// //     uint8_t eth_mac[6];
// //     const char *ssid_prefix = "PROV_";
// //     esp_wifi_get_mac(WIFI_IF_STA, eth_mac);
// //     snprintf(service_name, max, "%s%02X%02X%02X",
// //              ssid_prefix, eth_mac[3], eth_mac[4], eth_mac[5]);
// // }

// // /* ================= FACTORY RESET BUTTON ================= */
// // #define BUTTON_GPIO GPIO_NUM_9

// // // Global config moved to top

// // void button_task(void *pvParameters)
// // {
// //     gpio_reset_pin(BUTTON_GPIO);
// //     gpio_set_direction(BUTTON_GPIO, GPIO_MODE_INPUT);
// //     gpio_set_pull_mode(BUTTON_GPIO, GPIO_PULLUP_ONLY);

// //     int hold_cnt = 0;
// //     while (1) {
// //         if (gpio_get_level(BUTTON_GPIO) == 0) { // Active Low (Pressed)
// //             hold_cnt++;
// //             if (hold_cnt >= 2) { // Pressed for > 200ms (Debounce)
// //                 ESP_LOGI(TAG, "Button Pressed: Force-Enabling BLE Provisioning");
                
// //                 // Blink to confirm
// //                 gpio_set_level(RELAY_GPIO, 1);
// //                 vTaskDelay(pdMS_TO_TICKS(200));
// //                 gpio_set_level(RELAY_GPIO, 0);

// //                 // Restart Provisioning to ensure BLE is advertising
// //                 // We don't deinit completely to avoid wifi drop, just start call usually refreshes/checks
// //                  esp_err_t err = wifi_prov_mgr_start_provisioning(security, NULL, service_name, NULL);
// //                  if (err != ESP_OK) {
// //                      ESP_LOGW(TAG, "Prov start returned %s, retrying deinit/init", esp_err_to_name(err));
// //                      // If failed, try hard restart
// //                      wifi_prov_mgr_deinit();
// //                      wifi_prov_mgr_start_provisioning(security, NULL, service_name, NULL);
// //                  }

// //                 // Wait for release
// //                 while(gpio_get_level(BUTTON_GPIO) == 0) vTaskDelay(pdMS_TO_TICKS(100));
// //                 hold_cnt = 0;
// //             }
// //         } else {
// //             hold_cnt = 0;
// //         }
// //         vTaskDelay(pdMS_TO_TICKS(100));
// //     }
// // }

// // /* ================= MAIN ================= */
// // void app_main(void)
// // {
// //     /* Force erase NVS for debugging to ensure Provisioning starts */
// //     // ESP_ERROR_CHECK(nvs_flash_erase());

// //     esp_err_t err = nvs_flash_init();
// //     if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
// //         ESP_ERROR_CHECK(nvs_flash_erase());
// //         err = nvs_flash_init();
// //     }
// //     ESP_ERROR_CHECK(err);

// //     ESP_ERROR_CHECK(esp_netif_init());
// //     ESP_ERROR_CHECK(esp_event_loop_create_default());
// //     wifi_event_group = xEventGroupCreate();

// //     ESP_ERROR_CHECK(esp_event_handler_register(WIFI_PROV_EVENT, ESP_EVENT_ANY_ID, &event_handler, NULL));
// //     ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &event_handler, NULL));
// //     ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, &event_handler, NULL));

// //     esp_netif_create_default_wifi_sta();
// //     wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
// //     ESP_ERROR_CHECK(esp_wifi_init(&cfg));

// //     gpio_config_t io_conf = {
// //         .pin_bit_mask = 1ULL << RELAY_GPIO,
// //         .mode = GPIO_MODE_OUTPUT,
// //         .pull_up_en = 0,
// //         .pull_down_en = 0,
// //         .intr_type = GPIO_INTR_DISABLE
// //     };
// //     ESP_ERROR_CHECK(gpio_config(&io_conf));
// //     gpio_set_level(RELAY_GPIO, 0);

// //     adc_oneshot_unit_init_cfg_t init_config = {.unit_id = ADC_UNIT};
// //     ESP_ERROR_CHECK(adc_oneshot_new_unit(&init_config, &adc_handle));
// //     adc_oneshot_chan_cfg_t chan_cfg = {.bitwidth = ADC_BITWIDTH_DEFAULT, .atten = ADC_ATTEN};
// //     ESP_ERROR_CHECK(adc_oneshot_config_channel(adc_handle, ADC_CHANNEL, &chan_cfg));

// //     /* Provisioning Config (Manual Initialization) */
// //     wifi_prov_mgr_config_t config = {
// //         .scheme = wifi_prov_scheme_ble,
// //         .scheme_event_handler = WIFI_PROV_SCHEME_BLE_EVENT_HANDLER_FREE_BTDM
// //     };


// //     ESP_ERROR_CHECK(wifi_prov_mgr_init(config));

// //     bool provisioned = false;
// //     ESP_ERROR_CHECK(wifi_prov_mgr_is_provisioned(&provisioned));

// //     // Luôn khởi tạo Service Name để in ra JSON (Global var)
// //     // char service_name[12]; // REMOVED local
// //     get_device_service_name(service_name, sizeof(service_name));
    
// //     // CHANGE: Security 0 (No Encryption)
// //     // wifi_prov_security_t security = WIFI_PROV_SECURITY_0; // REMOVED local
// //     const char *pop_null = NULL; // No POP for Security 0

// //     // In JSON Payload ra Log cho người dùng (Dù đã connect hay chưa)
// //     char payload[150];
// //     // CHANGE: remove "pop" from JSON for QR since we don't use it
// //     snprintf(payload, sizeof(payload), 
// //              "{\"ver\":\"v1\",\"name\":\"%s\",\"pop\":\"\",\"transport\":\"ble\"}",
// //              service_name);
// //     ESP_LOGI(TAG, "Provisioning Payload (Paste to QR Gen): %s", payload);
    
// //     // In QR Code luôn nếu cần
// //     print_qr(payload);

// //     // ALWAYS start provisioning so device is discoverable via BLE
// //     // even if Wi-Fi is connected
// //     ESP_LOGI(TAG, "Starting provisioning (Always On Mode)");
// //     ESP_ERROR_CHECK(wifi_prov_mgr_start_provisioning(security, NULL, service_name, NULL));

// //     xEventGroupWaitBits(wifi_event_group, WIFI_CONNECTED_BIT, false, true, portMAX_DELAY);
// //     mqtt_init();
// //     xTaskCreate(acs712_task, "acs712_task", 4096, NULL, 5, NULL);
// //     xTaskCreate(button_task, "button_task", 2048, NULL, 5, NULL);
// // }



// #include <stdio.h>
// #include <string.h>
// #include <stdlib.h>
// #include <math.h>

// #include "freertos/FreeRTOS.h"
// #include "freertos/task.h"
// #include "freertos/event_groups.h"

// #include "esp_log.h"
// #include "esp_wifi.h"
// #include "esp_event.h"
// #include "nvs_flash.h"
// #include "esp_system.h"
// #include "esp_timer.h"

// #include "mqtt_client.h"
// #include "driver/gpio.h"
// #include "esp_adc/adc_oneshot.h"

// /* Wi-Fi Provisioning */
// #include <wifi_provisioning/manager.h>
// #include <wifi_provisioning/scheme_ble.h>

// #include "qrcodegen.h"

// static const char *TAG = "MAIN";
// static const char *TAG_ACS = "ACS712";

// /* ================= CONFIG ================= */
// #define RELAY_GPIO GPIO_NUM_8

// #define MQTT_TOPIC_RELAY "home/relay"
// #define MQTT_TOPIC_POWER "home/power"
// // #define MQTT_BROKER_URI "mqtt://192.168.100.159:1883"
// #define MQTT_BROKER_URI "mqtt://14.225.210.233:1883"

// #define ADC_UNIT ADC_UNIT_1
// #define ADC_CHANNEL ADC_CHANNEL_2
// #define ADC_ATTEN ADC_ATTEN_DB_12
// #define SENSITIVITY 66.0
// #define CALIB_FACTOR 0.95

// /* ================= GLOBAL ================= */
// static esp_mqtt_client_handle_t global_client = NULL;
// static adc_oneshot_unit_handle_t adc_handle = NULL;
// static int adc_zero_point = 0; // Giá trị Raw khi dòng 0A (Sẽ tự động Calib)
// static bool relay_state = false; // Trạng thái Relay hiện tại

// /* Signal Wi-Fi Connected */
// static EventGroupHandle_t wifi_event_group;
// #define WIFI_CONNECTED_BIT BIT0

// /* Provisioning POP (Proof of Possession) */
// const char *pop = "123456";

// /* ================= PROTOTYPES ================= */
// void mqtt_init(void);
// void calibrate_voltage_offset();

// /* ================= QR CODE HELPER ================= */
// void print_qr(const char *text)
// {
//     // Allocate memory for QR code on HEAP to avoid Stack Overflow
//     uint8_t *qrcode = malloc(qrcodegen_BUFFER_LEN_MAX);
//     uint8_t *tempBuffer = malloc(qrcodegen_BUFFER_LEN_MAX);
    
//     if (!qrcode || !tempBuffer) {
//         ESP_LOGE(TAG, "Failed to allocate memory for QR Code");
//         if (qrcode) free(qrcode);
//         if (tempBuffer) free(tempBuffer);
//         return;
//     }

//     // Generate QR Code
//     bool ok = qrcodegen_encodeText(text, tempBuffer, qrcode, qrcodegen_Ecc_LOW,
//                                    qrcodegen_VERSION_MIN, qrcodegen_VERSION_MAX,
//                                    qrcodegen_Mask_AUTO, true);
    
//     if (!ok) {
//         ESP_LOGE(TAG, "Failed to generate QR Code");
//         free(qrcode);
//         free(tempBuffer);
//         return;
//     }

//     int size = qrcodegen_getSize(qrcode);
//     int border = 2;
    
//     printf("\n");
//     for (int y = -border; y < size + border; y++) {
//         for (int x = -border; x < size + border; x++) {
//             if (qrcodegen_getModule(qrcode, x, y)) {
//                 printf("  "); // Black (Inverted for terminal)
//             } else {
//                 printf("██"); // White
//             }
//         }
//         printf("\n");
//     }
//     printf("\n");
    
//     free(qrcode);
//     free(tempBuffer);
// }

// /* ================= EVENT HANDLER ================= */
// static void event_handler(void* arg, esp_event_base_t event_base,
//                           int32_t event_id, void* event_data)
// {
//     if (event_base == WIFI_PROV_EVENT) {
//         switch (event_id) {
//             case WIFI_PROV_START:
//                 ESP_LOGI(TAG, "Provisioning started");
//                 break;
//             case WIFI_PROV_CRED_RECV: {
//                 wifi_sta_config_t *wifi_sta_cfg = (wifi_sta_config_t *)event_data;
//                 ESP_LOGI(TAG, "Received Wi-Fi credentials"
//                          "\n\tSSID     : %s"
//                          "\n\tPassword : %s",
//                          (const char *) wifi_sta_cfg->ssid,
//                          (const char *) wifi_sta_cfg->password);
//                 break;
//             }
//             case WIFI_PROV_CRED_FAIL: {
//                 wifi_prov_sta_fail_reason_t *reason = (wifi_prov_sta_fail_reason_t *)event_data;
//                 ESP_LOGE(TAG, "Provisioning failed!\n\tReason : %s"
//                          "\n\tPlease reset to factory and retry",
//                          (*reason == WIFI_PROV_STA_AUTH_ERROR) ?
//                          "Wi-Fi Auth Error" : "Wi-Fi AP Not Found");
//                 break;
//             }
//             case WIFI_PROV_CRED_SUCCESS:
//                 ESP_LOGI(TAG, "Provisioning successful");
//                 break;
//             case WIFI_PROV_END:
//                 wifi_prov_mgr_deinit();
//                 break;
//             default:
//                 break;
//         }
//     } else if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START) {
//         esp_wifi_connect();
//     } else if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED) {
//         ESP_LOGI(TAG, "Disconnected. Connecting to the AP again...");
//         esp_wifi_connect();
//     } else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP) {
//         ip_event_got_ip_t* event = (ip_event_got_ip_t*) event_data;
//         ESP_LOGI(TAG, "Connected with IP Address:" IPSTR, IP2STR(&event->ip_info.ip));
//         xEventGroupSetBits(wifi_event_group, WIFI_CONNECTED_BIT);
//     }
// }

// /* ================= MQTT EVENT HANDLER (UPDATE) ================= */
// #define MQTT_TOPIC_TIMER "home/timer"

// static esp_timer_handle_t shutdown_timer = NULL;

// static void shutdown_timer_callback(void* arg) {
//     ESP_LOGI(TAG, "Timer Expired! Turning OFF Relay.");
//     gpio_set_level(RELAY_GPIO, 0);
//     relay_state = false;
//     // Publish new status
//     if (global_client) {
//         esp_mqtt_client_publish(global_client, MQTT_TOPIC_RELAY, "0", 0, 1, 0);
//     }
// }

// /* ================= MQTT EVENT HANDLER (UPDATE) ================= */
// static void mqtt_event_handler(void *handler_args, esp_event_base_t base,
//                                int32_t event_id, void *event_data)
// {
//     esp_mqtt_event_handle_t event = event_data;
//     esp_mqtt_client_handle_t client = event->client;

//     switch (event_id)
//     {
//         case MQTT_EVENT_CONNECTED:
//             ESP_LOGI(TAG, "MQTT Connected");
//             esp_mqtt_client_subscribe(client, MQTT_TOPIC_RELAY, 1);
//             esp_mqtt_client_subscribe(client, MQTT_TOPIC_TIMER, 1);
//             break;
//         case MQTT_EVENT_DATA:
//             if (event->topic_len == strlen(MQTT_TOPIC_RELAY) && strncmp(event->topic, MQTT_TOPIC_RELAY, event->topic_len) == 0) {
//                 if (strncmp(event->data, "1", event->data_len) == 0) {
//                     gpio_set_level(RELAY_GPIO, 1);
//                     relay_state = true;
//                     ESP_LOGI(TAG, "Relay ON (MQTT)");
//                 } else if (strncmp(event->data, "0", event->data_len) == 0) {
//                     gpio_set_level(RELAY_GPIO, 0);
//                     relay_state = false;
//                     ESP_LOGI(TAG, "Relay OFF (MQTT)");
//                     // If manually turned OFF, cancel timer if running
//                     if (shutdown_timer) {
//                         esp_timer_stop(shutdown_timer);
//                         ESP_LOGI(TAG, "Timer Cancelled due to Manual OFF");
//                     }
//                 }
//             } else if (event->topic_len == strlen(MQTT_TOPIC_TIMER) && strncmp(event->topic, MQTT_TOPIC_TIMER, event->topic_len) == 0) {
//                 // Parse Timer Duration
//                 char time_str[16];
//                 int len = event->data_len < sizeof(time_str) - 1 ? event->data_len : sizeof(time_str) - 1;
//                 strncpy(time_str, event->data, len);
//                 time_str[len] = '\0';
                
//                 int seconds = atoi(time_str);
//                 ESP_LOGI(TAG, "Received Timer Command: %d seconds", seconds);

//                 // Stop existing timer if any
//                 if (shutdown_timer) {
//                     esp_timer_stop(shutdown_timer);
//                 }

//                 if (seconds > 0) {
//                     // Start new timer
//                     if (!shutdown_timer) {
//                         const esp_timer_create_args_t timer_args = {
//                             .callback = &shutdown_timer_callback,
//                             .name = "shutdown_timer"
//                         };
//                         esp_timer_create(&timer_args, &shutdown_timer);
//                     }
//                     // Start oneshot (input is in microseconds)
//                     esp_timer_start_once(shutdown_timer, (uint64_t)seconds * 1000000);
//                     ESP_LOGI(TAG, "Timer Started for %d seconds", seconds);
//                 } else {
//                     ESP_LOGI(TAG, "Timer Cancelled");
//                 }
//             }
//             break;
//         default:
//             break;
//     }
// }

// void mqtt_init(void)
// {
//     esp_mqtt_client_config_t mqtt_cfg = {
//         .broker.address.uri = MQTT_BROKER_URI
//     };
//     global_client = esp_mqtt_client_init(&mqtt_cfg);
//     esp_mqtt_client_register_event(global_client, ESP_EVENT_ANY_ID, mqtt_event_handler, NULL);
//     esp_mqtt_client_start(global_client);
// }

// /* ================= ACS712 Logic (UPDATED) ================= */

// // Hàm tìm điểm 0 tĩnh (Lúc chưa có tải)
// void calibrate_voltage_offset()
// {
//     long sum = 0;
//     int sample_count = 1000;
//     int raw;

//     ESP_LOGI(TAG_ACS, "Calibrating Zero Point... DO NOT TURN ON LOAD");
    
//     // Đảm bảo Relay tắt khi Calib để chuẩn nhất
//     gpio_set_level(RELAY_GPIO, 0);
//     relay_state = false;
//     vTaskDelay(pdMS_TO_TICKS(500)); 

//     for (int i = 0; i < sample_count; i++) {
//         adc_oneshot_read(adc_handle, ADC_CHANNEL, &raw);
//         sum += raw;
//         // Delay siêu nhỏ để tránh đọc trùng
//         esp_rom_delay_us(100); 
//     }
    
//     adc_zero_point = sum / sample_count;
//     ESP_LOGI(TAG_ACS, "Calibration Done! Zero Point Raw: %d (Expected ~2200-2400 for 3.3V ADC)", adc_zero_point);
// }

// /* ================= ACS712 Logix (IMPROVED RMS) ================= */
// float get_current_rms()
// {
//     // Nếu Relay tắt, ép về 0 để đẹp đội hình
//     if (!relay_state) return 0.0;

//     int sample_count = 0;
//     double sum_voltage_sq = 0.0;  // Tổng bình phương điện áp
//     double sum_voltage = 0.0;     // Tổng điện áp (để tính Mean)
//     int voltage_raw;
//     int voltage_mv;
    
//     uint32_t start_tick = xTaskGetTickCount();

//     // Sampling trong 100ms (5 chu kỳ 50Hz)
//     // Thời gian này đủ dài để lấy trung bình chính xác
//     while ((xTaskGetTickCount() - start_tick) < pdMS_TO_TICKS(100))
//     {
//         adc_oneshot_read(adc_handle, ADC_CHANNEL, &voltage_raw);
        
//         // Chuyển sang mV (0 - 3300mV)
//         // Lưu ý: ESP32 ADC không tuyến tính hoàn hảo ở 2 đầu, nhưng ở giữa (vùng 1.65V) thì ok.
//         voltage_mv = voltage_raw * 3300 / 4095;
        
//         sum_voltage += voltage_mv;
//         sum_voltage_sq += (voltage_mv * voltage_mv);
//         sample_count++;
        
//         // Không delay để lấy mẫu dày đặc nhất có thể
//     }

//     if (sample_count == 0) return 0.0;

//     // 1. Tính Mean (DC Offset thực tế tại thời điểm đo)
//     double mean_voltage = sum_voltage / sample_count;

//     // 2. Tính Variance (Phương sai) = E[X^2] - (E[X])^2
//     //    Variance = (SumSq / N) - (Mean^2)
//     double mean_sq = sum_voltage_sq / sample_count;
//     double variance = mean_sq - (mean_voltage * mean_voltage);

//     // Tránh lỗi căn bậc 2 số âm do sai số double
//     if (variance < 0) variance = 0;

//     // 3. Tính Vrms (của thành phần AC) = Căn bậc 2 Variance
//     double v_rms_mv = sqrt(variance);

//     // 4. Tính dòng điện
//     // ACS712-30A: 66mV/A
//     // CALIB_FACTOR: Tinh chỉnh cuối cùng
//     float current = (v_rms_mv / SENSITIVITY) * CALIB_FACTOR;

//     // 5. TRỪ NHIỄU NỀN (Soft Subtraction)
//     // Hệ thống của anh đang bị nhiễu cố định khoảng 0.16A - 0.17A (35W-37W)
//     // Thay vì cắt bỏ, ta trừ đi giá trị này để đưa điểm 0 về đúng 0
//     float noise_floor = 0.16; 
    
//     current = current - noise_floor;

//     // Nếu trừ xong mà âm thì về 0
//     if (current < 0.0) current = 0.0;

//     // Cắt vụn vặt tí xíu còn sót lại (dưới 4W)
//     if (current < 0.02) current = 0.0;

//     return current;
// }

// void acs712_task(void *pvParameters)
// {
//     // Calib lần đầu khi khởi động task
//     calibrate_voltage_offset();

//     while (1)
//     {
//         float I = get_current_rms();
//         float P = I * 220.0; // Giả định điện lưới 220V
        
//         // Ngưỡng cắt nhiễu cuối cùng cho công suất
//         if (P < 5.0) { P = 0.0; I = 0.0; }

//         ESP_LOGI(TAG_ACS, "Relay:%s | I=%.3fA | P=%.1fW", relay_state ? "ON" : "OFF", I, P);

//         if (global_client != NULL) {
//             char payload[16];
//             snprintf(payload, sizeof(payload), "%.2f", P);
//             esp_mqtt_client_publish(global_client, MQTT_TOPIC_POWER, payload, 0, 1, 0);
//         }

//         vTaskDelay(pdMS_TO_TICKS(2000));
//     }
// }

// /* ================= WI-FI PROVISIONING ================= */
// static void get_device_service_name(char *service_name, size_t max)
// {
//     uint8_t eth_mac[6];
//     const char *ssid_prefix = "PROV_";
//     esp_wifi_get_mac(WIFI_IF_STA, eth_mac);
//     snprintf(service_name, max, "%s%02X%02X%02X",
//              ssid_prefix, eth_mac[3], eth_mac[4], eth_mac[5]);
// }

// /* ================= MAIN ================= */
// void app_main(void)
// {
//     /* Force erase NVS for debugging to ensure Provisioning starts */
//     // ESP_ERROR_CHECK(nvs_flash_erase()); // COMMENTED OUT: Do not erase Wifi Config on boot!

//     esp_err_t err = nvs_flash_init();
//     if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
//         ESP_ERROR_CHECK(nvs_flash_erase());
//         err = nvs_flash_init();
//     }
//     ESP_ERROR_CHECK(err);

//     ESP_ERROR_CHECK(esp_netif_init());
//     ESP_ERROR_CHECK(esp_event_loop_create_default());
//     wifi_event_group = xEventGroupCreate();

//     ESP_ERROR_CHECK(esp_event_handler_register(WIFI_PROV_EVENT, ESP_EVENT_ANY_ID, &event_handler, NULL));
//     ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &event_handler, NULL));
//     ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, &event_handler, NULL));

//     esp_netif_create_default_wifi_sta();
//     wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
//     ESP_ERROR_CHECK(esp_wifi_init(&cfg));
    
//     // TẮT Power Save để ưu tiên kết nối ổn định cho cả Wi-Fi và BLE
//     // Khắc phục lỗi GATT 147 (Timeout)
//     esp_wifi_set_ps(WIFI_PS_NONE);

//     gpio_config_t io_conf = {
//         .pin_bit_mask = 1ULL << RELAY_GPIO,
//         .mode = GPIO_MODE_OUTPUT,
//         .pull_up_en = 0,
//         .pull_down_en = 0,
//         .intr_type = GPIO_INTR_DISABLE
//     };
//     ESP_ERROR_CHECK(gpio_config(&io_conf));
//     gpio_set_level(RELAY_GPIO, 0);

//     adc_oneshot_unit_init_cfg_t init_config = {.unit_id = ADC_UNIT};
//     ESP_ERROR_CHECK(adc_oneshot_new_unit(&init_config, &adc_handle));
//     adc_oneshot_chan_cfg_t chan_cfg = {.bitwidth = ADC_BITWIDTH_DEFAULT, .atten = ADC_ATTEN};
//     ESP_ERROR_CHECK(adc_oneshot_config_channel(adc_handle, ADC_CHANNEL, &chan_cfg));

//     /* Provisioning Config (Manual Initialization) */
//     wifi_prov_mgr_config_t config = {
//         .scheme = wifi_prov_scheme_ble,
//         .scheme_event_handler = WIFI_PROV_SCHEME_BLE_EVENT_HANDLER_FREE_BTDM
//     };


//     ESP_ERROR_CHECK(wifi_prov_mgr_init(config));

//     bool provisioned = false;
//     ESP_ERROR_CHECK(wifi_prov_mgr_is_provisioned(&provisioned));

//     // Luôn khởi tạo Service Name để in ra JSON
//     char service_name[12];
//     get_device_service_name(service_name, sizeof(service_name));
    
//     // CHANGE: Security 0 (No Encryption)
//     wifi_prov_security_t security = WIFI_PROV_SECURITY_0;
//     const char *pop_null = NULL; // No POP for Security 0

//     // In JSON Payload ra Log cho người dùng (Dù đã connect hay chưa)
//     char payload[150];
//     // CHANGE: remove "pop" from JSON for QR since we don't use it
//     snprintf(payload, sizeof(payload), 
//              "{\"ver\":\"v1\",\"name\":\"%s\",\"pop\":\"\",\"transport\":\"ble\"}",
//              service_name);
//     ESP_LOGI(TAG, "Provisioning Payload (Paste to QR Gen): %s", payload);
    
//     // In QR Code luôn nếu cần
//     print_qr(payload);

//     if (!provisioned) {
//         ESP_LOGI(TAG, "Starting provisioning");
//         // CHANGE: Pass NULL for pop
//         ESP_ERROR_CHECK(wifi_prov_mgr_start_provisioning(security, NULL, service_name, NULL));
//     } else {
//         ESP_LOGI(TAG, "Already provisioned, starting Wi-Fi");
        
//         // CẤU HÌNH "ALWAYS ON": Cho phép scan lại QR Code kể cả khi đang chạy
//         // Gỡ bỏ wifi_prov_mgr_deinit()
        
//         // Bật lại Provisioning (BLE) để có thể scan đè Wi-Fi mới nếu muốn
//         ESP_ERROR_CHECK(wifi_prov_mgr_start_provisioning(security, NULL, service_name, NULL));
        
//         // Note: Không cần gọi esp_wifi_start() ở đây vì wifi_prov_mgr_start_provisioning đã tự gọi rồi.
//         // Gọi lại có thể gây xung đột hoặc reset trạng thái BLE.
//     }

//     xEventGroupWaitBits(wifi_event_group, WIFI_CONNECTED_BIT, false, true, portMAX_DELAY);
//     mqtt_init();
//     xTaskCreate(acs712_task, "acs712_task", 4096, NULL, 5, NULL);
// }


#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/event_groups.h"

#include "esp_log.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "nvs_flash.h"
#include "esp_system.h"
#include "esp_timer.h"

#include "mqtt_client.h"
#include "driver/gpio.h"
#include "esp_adc/adc_oneshot.h"

/* Wi-Fi Provisioning */
#include <wifi_provisioning/manager.h>
#include <wifi_provisioning/scheme_ble.h>

#include "qrcodegen.h"

static const char *TAG = "MAIN";
static const char *TAG_ACS = "ACS712";

/* ================= CONFIG ================= */
#define RELAY_GPIO GPIO_NUM_8

#define MQTT_TOPIC_RELAY "home/relay"
#define MQTT_TOPIC_POWER "home/power"
// #define MQTT_BROKER_URI "mqtt://192.168.100.159:1883"
#define MQTT_BROKER_URI "mqtt://14.225.210.233:1883"

#define ADC_UNIT ADC_UNIT_1
#define ADC_CHANNEL ADC_CHANNEL_2
#define ADC_ATTEN ADC_ATTEN_DB_12
#define SENSITIVITY 66.0
#define CALIB_FACTOR 0.95

/* ================= GLOBAL ================= */
static esp_mqtt_client_handle_t global_client = NULL;
static adc_oneshot_unit_handle_t adc_handle = NULL;
static int adc_zero_point = 0; // Giá trị Raw khi dòng 0A (Sẽ tự động Calib)
static bool relay_state = false; // Trạng thái Relay hiện tại

/* Signal Wi-Fi Connected */
static EventGroupHandle_t wifi_event_group;
#define WIFI_CONNECTED_BIT BIT0

/* Provisioning POP (Proof of Possession) */
const char *pop = "123456";

/* ================= PROTOTYPES ================= */
void mqtt_init(void);
void calibrate_voltage_offset();

/* ================= QR CODE HELPER ================= */
void print_qr(const char *text)
{
    // Allocate memory for QR code on HEAP to avoid Stack Overflow
    uint8_t *qrcode = malloc(qrcodegen_BUFFER_LEN_MAX);
    uint8_t *tempBuffer = malloc(qrcodegen_BUFFER_LEN_MAX);
    
    if (!qrcode || !tempBuffer) {
        ESP_LOGE(TAG, "Failed to allocate memory for QR Code");
        if (qrcode) free(qrcode);
        if (tempBuffer) free(tempBuffer);
        return;
    }

    // Generate QR Code
    bool ok = qrcodegen_encodeText(text, tempBuffer, qrcode, qrcodegen_Ecc_LOW,
                                   qrcodegen_VERSION_MIN, qrcodegen_VERSION_MAX,
                                   qrcodegen_Mask_AUTO, true);
    
    if (!ok) {
        ESP_LOGE(TAG, "Failed to generate QR Code");
        free(qrcode);
        free(tempBuffer);
        return;
    }

    int size = qrcodegen_getSize(qrcode);
    int border = 2;
    
    printf("\n");
    for (int y = -border; y < size + border; y++) {
        for (int x = -border; x < size + border; x++) {
            if (qrcodegen_getModule(qrcode, x, y)) {
                printf("  "); // Black (Inverted for terminal)
            } else {
                printf("██"); // White
            }
        }
        printf("\n");
    }
    printf("\n");
    
    free(qrcode);
    free(tempBuffer);
}

/* ================= EVENT HANDLER ================= */
static void event_handler(void* arg, esp_event_base_t event_base,
                          int32_t event_id, void* event_data)
{
    if (event_base == WIFI_PROV_EVENT) {
        switch (event_id) {
            case WIFI_PROV_START:
                ESP_LOGI(TAG, "Provisioning started");
                break;
            case WIFI_PROV_CRED_RECV: {
                wifi_sta_config_t *wifi_sta_cfg = (wifi_sta_config_t *)event_data;
                ESP_LOGI(TAG, "Received Wi-Fi credentials"
                         "\n\tSSID     : %s"
                         "\n\tPassword : %s",
                         (const char *) wifi_sta_cfg->ssid,
                         (const char *) wifi_sta_cfg->password);
                break;
            }
            case WIFI_PROV_CRED_FAIL: {
                wifi_prov_sta_fail_reason_t *reason = (wifi_prov_sta_fail_reason_t *)event_data;
                ESP_LOGE(TAG, "Provisioning failed!\n\tReason : %s"
                         "\n\tPlease reset to factory and retry",
                         (*reason == WIFI_PROV_STA_AUTH_ERROR) ?
                         "Wi-Fi Auth Error" : "Wi-Fi AP Not Found");
                break;
            }
            case WIFI_PROV_CRED_SUCCESS:
                ESP_LOGI(TAG, "Provisioning successful");
                break;
            case WIFI_PROV_END:
                wifi_prov_mgr_deinit();
                break;
            default:
                break;
        }
    } else if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START) {
        esp_wifi_connect();
    } else if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED) {
        ESP_LOGI(TAG, "Disconnected. Connecting to the AP again...");
        esp_wifi_connect();
    } else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP) {
        ip_event_got_ip_t* event = (ip_event_got_ip_t*) event_data;
        ESP_LOGI(TAG, "Connected with IP Address:" IPSTR, IP2STR(&event->ip_info.ip));
        xEventGroupSetBits(wifi_event_group, WIFI_CONNECTED_BIT);
    }
}

/* ================= MQTT EVENT HANDLER (UPDATE) ================= */
#define MQTT_TOPIC_TIMER "home/timer"

static esp_timer_handle_t shutdown_timer = NULL;

static void shutdown_timer_callback(void* arg) {
    ESP_LOGI(TAG, "Timer Expired! Turning OFF Relay.");
    gpio_set_level(RELAY_GPIO, 0);
    relay_state = false;
    // Publish new status
    if (global_client) {
        esp_mqtt_client_publish(global_client, MQTT_TOPIC_RELAY, "0", 0, 1, 0);
    }
}

/* ================= MQTT EVENT HANDLER (UPDATE) ================= */
static void mqtt_event_handler(void *handler_args, esp_event_base_t base,
                               int32_t event_id, void *event_data)
{
    esp_mqtt_event_handle_t event = event_data;
    esp_mqtt_client_handle_t client = event->client;

    switch (event_id)
    {
        case MQTT_EVENT_CONNECTED:
            ESP_LOGI(TAG, "MQTT Connected");
            esp_mqtt_client_subscribe(client, MQTT_TOPIC_RELAY, 1);
            esp_mqtt_client_subscribe(client, MQTT_TOPIC_TIMER, 1);
            break;
        case MQTT_EVENT_DATA:
            if (event->topic_len == strlen(MQTT_TOPIC_RELAY) && strncmp(event->topic, MQTT_TOPIC_RELAY, event->topic_len) == 0) {
                if (strncmp(event->data, "1", event->data_len) == 0) {
                    gpio_set_level(RELAY_GPIO, 1);
                    relay_state = true;
                    ESP_LOGI(TAG, "Relay ON (MQTT)");
                } else if (strncmp(event->data, "0", event->data_len) == 0) {
                    gpio_set_level(RELAY_GPIO, 0);
                    relay_state = false;
                    ESP_LOGI(TAG, "Relay OFF (MQTT)");
                    // If manually turned OFF, cancel timer if running
                    if (shutdown_timer) {
                        esp_timer_stop(shutdown_timer);
                        ESP_LOGI(TAG, "Timer Cancelled due to Manual OFF");
                    }
                }
            } else if (event->topic_len == strlen(MQTT_TOPIC_TIMER) && strncmp(event->topic, MQTT_TOPIC_TIMER, event->topic_len) == 0) {
                // Parse Timer Duration
                char time_str[16];
                int len = event->data_len < sizeof(time_str) - 1 ? event->data_len : sizeof(time_str) - 1;
                strncpy(time_str, event->data, len);
                time_str[len] = '\0';
                
                int seconds = atoi(time_str);
                ESP_LOGI(TAG, "Received Timer Command: %d seconds", seconds);

                // Stop existing timer if any
                if (shutdown_timer) {
                    esp_timer_stop(shutdown_timer);
                }

                if (seconds > 0) {
                    // Start new timer
                    if (!shutdown_timer) {
                        const esp_timer_create_args_t timer_args = {
                            .callback = &shutdown_timer_callback,
                            .name = "shutdown_timer"
                        };
                        esp_timer_create(&timer_args, &shutdown_timer);
                    }
                    // Start oneshot (input is in microseconds)
                    esp_timer_start_once(shutdown_timer, (uint64_t)seconds * 1000000);
                    ESP_LOGI(TAG, "Timer Started for %d seconds", seconds);
                } else {
                    ESP_LOGI(TAG, "Timer Cancelled");
                }
            }
            break;
        default:
            break;
    }
}

void mqtt_init(void)
{
    esp_mqtt_client_config_t mqtt_cfg = {
        .broker.address.uri = MQTT_BROKER_URI
    };
    global_client = esp_mqtt_client_init(&mqtt_cfg);
    esp_mqtt_client_register_event(global_client, ESP_EVENT_ANY_ID, mqtt_event_handler, NULL);
    esp_mqtt_client_start(global_client);
}

/* ================= ACS712 Logic (UPDATED) ================= */

// Hàm tìm điểm 0 tĩnh (Lúc chưa có tải)
void calibrate_voltage_offset()
{
    long sum = 0;
    int sample_count = 1000;
    int raw;

    ESP_LOGI(TAG_ACS, "Calibrating Zero Point... DO NOT TURN ON LOAD");
    
    // Đảm bảo Relay tắt khi Calib để chuẩn nhất
    gpio_set_level(RELAY_GPIO, 0);
    relay_state = false;
    vTaskDelay(pdMS_TO_TICKS(500)); 

    for (int i = 0; i < sample_count; i++) {
        adc_oneshot_read(adc_handle, ADC_CHANNEL, &raw);
        sum += raw;
        // Delay siêu nhỏ để tránh đọc trùng
        esp_rom_delay_us(100); 
    }
    
    adc_zero_point = sum / sample_count;
    ESP_LOGI(TAG_ACS, "Calibration Done! Zero Point Raw: %d (Expected ~2200-2400 for 3.3V ADC)", adc_zero_point);
}

/* ================= ACS712 Logix (IMPROVED RMS) ================= */
float get_current_rms()
{
    // Nếu Relay tắt, ép về 0 để đẹp đội hình
    if (!relay_state) return 0.0;

    int sample_count = 0;
    double sum_voltage_sq = 0.0;  // Tổng bình phương điện áp
    double sum_voltage = 0.0;     // Tổng điện áp (để tính Mean)
    int voltage_raw;
    int voltage_mv;
    
    uint32_t start_tick = xTaskGetTickCount();

    // Sampling trong 100ms (5 chu kỳ 50Hz)
    // Thời gian này đủ dài để lấy trung bình chính xác
    while ((xTaskGetTickCount() - start_tick) < pdMS_TO_TICKS(100))
    {
        adc_oneshot_read(adc_handle, ADC_CHANNEL, &voltage_raw);
        
        // Chuyển sang mV (0 - 3300mV)
        // Lưu ý: ESP32 ADC không tuyến tính hoàn hảo ở 2 đầu, nhưng ở giữa (vùng 1.65V) thì ok.
        voltage_mv = voltage_raw * 3300 / 4095;
        
        sum_voltage += voltage_mv;
        sum_voltage_sq += (voltage_mv * voltage_mv);
        sample_count++;
        
        // Không delay để lấy mẫu dày đặc nhất có thể
    }

    if (sample_count == 0) return 0.0;

    // 1. Tính Mean (DC Offset thực tế tại thời điểm đo)
    double mean_voltage = sum_voltage / sample_count;

    // 2. Tính Variance (Phương sai) = E[X^2] - (E[X])^2
    //    Variance = (SumSq / N) - (Mean^2)
    double mean_sq = sum_voltage_sq / sample_count;
    double variance = mean_sq - (mean_voltage * mean_voltage);

    // Tránh lỗi căn bậc 2 số âm do sai số double
    if (variance < 0) variance = 0;

    // 3. Tính Vrms (của thành phần AC) = Căn bậc 2 Variance
    double v_rms_mv = sqrt(variance);

    // 4. Tính dòng điện
    // ACS712-30A: 66mV/A
    // CALIB_FACTOR: Tinh chỉnh cuối cùng
    float current = (v_rms_mv / SENSITIVITY) * CALIB_FACTOR;

    // 5. TRỪ NHIỄU NỀN (Soft Subtraction)
    // Hệ thống của anh đang bị nhiễu cố định khoảng 0.16A - 0.17A (35W-37W)
    // Thay vì cắt bỏ, ta trừ đi giá trị này để đưa điểm 0 về đúng 0
    float noise_floor = 0.16; 
    
    current = current - noise_floor;

    // Nếu trừ xong mà âm thì về 0
    if (current < 0.0) current = 0.0;

    // Cắt vụn vặt tí xíu còn sót lại (dưới 4W)
    if (current < 0.02) current = 0.0;

    return current;
}

void acs712_task(void *pvParameters)
{
    // Calib lần đầu khi khởi động task
    calibrate_voltage_offset();

    while (1)
    {
        float I = get_current_rms();
        float P = I * 220.0; // Giả định điện lưới 220V
        
        // Ngưỡng cắt nhiễu cuối cùng cho công suất
        if (P < 5.0) { P = 0.0; I = 0.0; }

        ESP_LOGI(TAG_ACS, "Relay:%s | I=%.3fA | P=%.1fW", relay_state ? "ON" : "OFF", I, P);

        if (global_client != NULL) {
            char payload[16];
            snprintf(payload, sizeof(payload), "%.2f", P);
            esp_mqtt_client_publish(global_client, MQTT_TOPIC_POWER, payload, 0, 1, 0);
        }

        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

/* ================= WI-FI PROVISIONING ================= */
static void get_device_service_name(char *service_name, size_t max)
{
    uint8_t eth_mac[6];
    const char *ssid_prefix = "PROV_";
    esp_wifi_get_mac(WIFI_IF_STA, eth_mac);
    snprintf(service_name, max, "%s%02X%02X%02X",
             ssid_prefix, eth_mac[3], eth_mac[4], eth_mac[5]);
}

/* ================= MAIN ================= */
void app_main(void)
{
    /* Force erase NVS for debugging to ensure Provisioning starts */
    ESP_ERROR_CHECK(nvs_flash_erase());

    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }
    ESP_ERROR_CHECK(err);

    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    wifi_event_group = xEventGroupCreate();

    ESP_ERROR_CHECK(esp_event_handler_register(WIFI_PROV_EVENT, ESP_EVENT_ANY_ID, &event_handler, NULL));
    ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &event_handler, NULL));
    ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, &event_handler, NULL));

    esp_netif_create_default_wifi_sta();
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));

    gpio_config_t io_conf = {
        .pin_bit_mask = 1ULL << RELAY_GPIO,
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = 0,
        .pull_down_en = 0,
        .intr_type = GPIO_INTR_DISABLE
    };
    ESP_ERROR_CHECK(gpio_config(&io_conf));
    gpio_set_level(RELAY_GPIO, 0);

    adc_oneshot_unit_init_cfg_t init_config = {.unit_id = ADC_UNIT};
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&init_config, &adc_handle));
    adc_oneshot_chan_cfg_t chan_cfg = {.bitwidth = ADC_BITWIDTH_DEFAULT, .atten = ADC_ATTEN};
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc_handle, ADC_CHANNEL, &chan_cfg));

    /* Provisioning Config (Manual Initialization) */
    wifi_prov_mgr_config_t config = {
        .scheme = wifi_prov_scheme_ble,
        .scheme_event_handler = WIFI_PROV_SCHEME_BLE_EVENT_HANDLER_FREE_BTDM
    };


    ESP_ERROR_CHECK(wifi_prov_mgr_init(config));

    bool provisioned = false;
    ESP_ERROR_CHECK(wifi_prov_mgr_is_provisioned(&provisioned));

    // Luôn khởi tạo Service Name để in ra JSON
    char service_name[12];
    get_device_service_name(service_name, sizeof(service_name));
    
    // CHANGE: Security 0 (No Encryption)
    wifi_prov_security_t security = WIFI_PROV_SECURITY_0;
    const char *pop_null = NULL; // No POP for Security 0

    // In JSON Payload ra Log cho người dùng (Dù đã connect hay chưa)
    char payload[150];
    // CHANGE: remove "pop" from JSON for QR since we don't use it
    snprintf(payload, sizeof(payload), 
             "{\"ver\":\"v1\",\"name\":\"%s\",\"pop\":\"\",\"transport\":\"ble\"}",
             service_name);
    ESP_LOGI(TAG, "Provisioning Payload (Paste to QR Gen): %s", payload);
    
    // In QR Code luôn nếu cần
    print_qr(payload);

    if (!provisioned) {
        ESP_LOGI(TAG, "Starting provisioning");
        // CHANGE: Pass NULL for pop
        ESP_ERROR_CHECK(wifi_prov_mgr_start_provisioning(security, NULL, service_name, NULL));
    } else {
        ESP_LOGI(TAG, "Already provisioned, starting Wi-Fi");
        
        // Nếu muốn cho phép cấu hình lại thì uncomment dòng dưới để bật BLE
        // ESP_ERROR_CHECK(wifi_prov_mgr_start_provisioning(security, (const void *) pop, service_name, NULL));
        
        // Hiện tại: Chỉ Auto-connect, không bật BLE provisioning để tránh xung đột
        wifi_prov_mgr_deinit();
        esp_wifi_set_mode(WIFI_MODE_STA);
        esp_wifi_start();
    }

    xEventGroupWaitBits(wifi_event_group, WIFI_CONNECTED_BIT, false, true, portMAX_DELAY);
    mqtt_init();
    xTaskCreate(acs712_task, "acs712_task", 4096, NULL, 5, NULL);
}