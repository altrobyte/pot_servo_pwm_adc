//#include "pot_pwm_led.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/adc.h"
#include "driver/ledc.h"
#include "esp_log.h"

#define TAG_PWM "AI_TO_PWM"

// AI-1: Potentiometer
#define AI_POT_CH       ADC1_CHANNEL_6 
#define ADC_RAW_MIN     0
#define ADC_RAW_MAX     4095

// DO-1: PWM LED
#define DO_PWM_GPIO     GPIO_NUM_26
#define LEDC_MODE       LEDC_LOW_SPEED_MODE
#define LEDC_TIMER      LEDC_TIMER_0
#define LEDC_CHANNEL    LEDC_CHANNEL_0
#define LEDC_FREQ_HZ    1000
#define LEDC_DUTY_RES   LEDC_TIMER_10_BIT
#define LEDC_DUTY_MAX   ((1 << LEDC_DUTY_RES) - 1)

void pot_pwm_led_run(void)
{
    /*
     * LESSON 2: ANALOG COMMAND → PWM ACTUATOR
     * ---------------------------------------
     * - Potentiometer = operator knob (0..100% command).
     * - LED with PWM = actuator (brightness = power).
     */
    adc1_config_width(ADC_WIDTH_BIT_12);                     // [web:57][web:83]
    adc1_config_channel_atten(AI_POT_CH, ADC_ATTEN_DB_11);   // [web:80]

    ledc_timer_config_t ledc_timer = {
        .speed_mode      = LEDC_MODE,
        .timer_num       = LEDC_TIMER,
        .duty_resolution = LEDC_DUTY_RES,
        .freq_hz         = LEDC_FREQ_HZ,
        .clk_cfg         = LEDC_AUTO_CLK
    };
    ledc_timer_config(&ledc_timer);                          // [web:21][web:97]

    ledc_channel_config_t ledc_channel = {
        .gpio_num   = DO_PWM_GPIO,
        .speed_mode = LEDC_MODE,
        .channel    = LEDC_CHANNEL,
        .timer_sel  = LEDC_TIMER,
        .duty       = 0,
        .hpoint     = 0
    };
    ledc_channel_config(&ledc_channel);                      // [web:92]

    ESP_LOGI(TAG_PWM, "==================================================");
    ESP_LOGI(TAG_PWM, "LESSON 2: Potentiometer Controls LED Brightness");
    ESP_LOGI(TAG_PWM, "AI-1 POT: ADC1_CH%d (0..4095)", AI_POT_CH);
    ESP_LOGI(TAG_PWM, "DO-1 PWM: GPIO%d, %d Hz, 10-bit duty (0..%d)",
             DO_PWM_GPIO, LEDC_FREQ_HZ, LEDC_DUTY_MAX);
    ESP_LOGI(TAG_PWM, "Turn the pot = change command = LED brightness changes.");
    ESP_LOGI(TAG_PWM, "==================================================");

    while (1) {
        int raw_cmd = adc1_get_raw(AI_POT_CH);              // [web:57][web:80]
        if (raw_cmd < ADC_RAW_MIN) raw_cmd = ADC_RAW_MIN;
        if (raw_cmd > ADC_RAW_MAX) raw_cmd = ADC_RAW_MAX;

        int duty = (raw_cmd * LEDC_DUTY_MAX) / ADC_RAW_MAX;

        ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, duty);
        ledc_update_duty(LEDC_MODE, LEDC_CHANNEL);          // [web:21][web:99]

        ESP_LOGI(TAG_PWM, "AI-1 raw: %4d  ->  LED duty: %4d / %d",
                 raw_cmd, duty, LEDC_DUTY_MAX);

        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
#define TAG_MAIN "TRAINING_MAIN"

void app_main(void)
{
    ESP_LOGI(TAG_MAIN, "Industrial Analog Training – one lesson at a time.");

    // Run exactly ONE lesson (each has its own while(1)):

    // LESSON 1: Potentiometer ADC monitor
    // pot_adc_monitor_run();

    // LESSON 2: Potentiometer → PWM LED brightness
    pot_pwm_led_run();

    // LESSON 3: DAC ramp analog output
    // dac_ramp_run();
}