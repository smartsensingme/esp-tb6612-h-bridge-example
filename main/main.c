#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "tb6612_bridge.h"
#include <stdio.h>

// Check if Kconfig macros are defined, otherwise fallback to defaults
#ifndef CONFIG_TB6612_PIN_PWMA
#define CONFIG_TB6612_PIN_PWMA GPIO_NUM_4
#endif
#ifndef CONFIG_TB6612_PIN_AIN1
#define CONFIG_TB6612_PIN_AIN1 GPIO_NUM_5
#endif
#ifndef CONFIG_TB6612_PIN_AIN2
#define CONFIG_TB6612_PIN_AIN2 GPIO_NUM_6
#endif
#ifndef CONFIG_TB6612_PIN_STBY
#define CONFIG_TB6612_PIN_STBY GPIO_NUM_7
#endif
#ifndef CONFIG_TB6612_PIN_BIN1
#define CONFIG_TB6612_PIN_BIN1 GPIO_NUM_15
#endif
#ifndef CONFIG_TB6612_PIN_BIN2
#define CONFIG_TB6612_PIN_BIN2 GPIO_NUM_16
#endif
#ifndef CONFIG_TB6612_PIN_PWMB
#define CONFIG_TB6612_PIN_PWMB GPIO_NUM_17
#endif
#ifndef CONFIG_TB6612_PWM_FREQ_HZ
#define CONFIG_TB6612_PWM_FREQ_HZ 3000
#endif
#ifndef CONFIG_TB6612_SPEED_THRESHOLD
#define CONFIG_TB6612_SPEED_THRESHOLD 1000
#endif

static const char *TAG = "ROBOT_DEMO";

void robot_control_task(void *pvParameters) {
  ESP_LOGI(TAG, "Starting Differential Robot Control Loop Task...");

  while (1) {
    // 1. Move forward (speed_left = 60.0, speed_right = 60.0) for 5 seconds.
    ESP_LOGI(TAG, "[STATE 1/4] Moving Forward (Speed: L=60.0, R=60.0)");
    tb6612_set_speed(.01f, 0.01f);
    vTaskDelay(pdMS_TO_TICKS(15000));

    // 2. Spin right on its own axis (speed_left = 50.0, speed_right = -50.0)
    // for 1.5 seconds.
    ESP_LOGI(
        TAG,
        "[STATE 2/4] Spinning Right on Center Axis (Speed: L=50.0, R=-50.0)");
    tb6612_set_speed(5.0f, -5.0f);
    vTaskDelay(pdMS_TO_TICKS(15000));

    // 3. Move backward in a straight line (speed_left = -60.0, speed_right =
    // -60.0) for 5 seconds.
    ESP_LOGI(TAG, "[STATE 3/4] Moving Backward (Speed: L=-60.0, R=-60.0)");
    tb6612_set_speed(-6.0f, -6.0f);
    vTaskDelay(pdMS_TO_TICKS(15000));

    // 4. Fully brake (speed_left = 0.0, speed_right = 0.0) for 2 seconds.
    ESP_LOGI(TAG,
             "[STATE 4/4] Active Electronic Braking (Speed: L=0.0, R=0.0)");
    tb6612_set_speed(0.0f, 0.0f);
    vTaskDelay(pdMS_TO_TICKS(20000));
  }
}

void app_main(void) {
  ESP_LOGI(TAG, "Initializing differential chassis motor controller...");

  // Setup configuration structure from Kconfig macros
  tb6612_config_t bridge_config = {.pin_pwma = CONFIG_TB6612_PIN_PWMA,
                                   .pin_ain1 = CONFIG_TB6612_PIN_AIN1,
                                   .pin_ain2 = CONFIG_TB6612_PIN_AIN2,
                                   .pin_pwmb = CONFIG_TB6612_PIN_PWMB,
                                   .pin_bin1 = CONFIG_TB6612_PIN_BIN1,
                                   .pin_bin2 = CONFIG_TB6612_PIN_BIN2,
                                   .pin_stby = CONFIG_TB6612_PIN_STBY,
                                   .pwm_freq_hz = CONFIG_TB6612_PWM_FREQ_HZ,
                                   .speed_threshold =
                                       CONFIG_TB6612_SPEED_THRESHOLD};
  // CONFIG_TB6612_SPEED_THRESHOLD};

  // Initialize driver
  esp_err_t err = tb6612_init(&bridge_config);
  if (err != ESP_OK) {
    ESP_LOGE(TAG, "Failed to initialize TB6612 H-Bridge driver: %s",
             esp_err_to_name(err));
    return;
  }

  // Spawn the FreeRTOS demonstration loop task
  // Using Stack size of 4096 bytes and Priority 5
  BaseType_t ret =
      xTaskCreate(robot_control_task, "robot_control", 4096, NULL, 5, NULL);
  if (ret != pdPASS) {
    ESP_LOGE(TAG, "Failed to create FreeRTOS control task");
  }

  // Loop para finalizar o app sem chmar o WD.
  while (1) {
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}
