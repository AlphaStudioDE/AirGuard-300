#include "airguard_board.h"

#include "esp_log.h"

static const char *TAG = "airguard_board";

static const gpio_num_t OUTPUT_GPIO[] = {
    [AIRGUARD_OUTPUT_SSR] = GPIO_NUM_4,      /* SSR_CTRL */
    [AIRGUARD_OUTPUT_RELAY] = GPIO_NUM_5,    /* HEATER_ENABLE */
    [AIRGUARD_OUTPUT_BUZZER] = GPIO_NUM_7,   /* BUZZER_CTRL */
    [AIRGUARD_OUTPUT_FAN_PWM] = GPIO_NUM_6,  /* FAN_PWM */
};

static const bool OUTPUT_ACTIVE_HIGH[] = {
    [AIRGUARD_OUTPUT_SSR] = true,
    [AIRGUARD_OUTPUT_RELAY] = true,
    [AIRGUARD_OUTPUT_BUZZER] = true,
    /* Rev.1 drives the gate of the external fan PWM open-drain adapter. */
    [AIRGUARD_OUTPUT_FAN_PWM] = true,
};

static const bool OUTPUT_INVERTED_AT_LOAD[] = {
    [AIRGUARD_OUTPUT_SSR] = false,
    [AIRGUARD_OUTPUT_RELAY] = false,
    [AIRGUARD_OUTPUT_BUZZER] = false,
    [AIRGUARD_OUTPUT_FAN_PWM] = true,
};

static const gpio_num_t INPUT_GPIO[] = {
    [AIRGUARD_INPUT_CURRENT_ADC] = GPIO_NUM_1,      /* CURRENT_ADC_NODE */
    [AIRGUARD_INPUT_CURRENT_DOUT] = GPIO_NUM_2,     /* CURRENT_DOUT, untrusted on Rev.1 */
    [AIRGUARD_INPUT_TEMP_CHAMBER] = GPIO_NUM_8,     /* TEMP_CHAMBER_GPIO */
    [AIRGUARD_INPUT_TEMP_OUTLET] = GPIO_NUM_9,      /* TEMP_OUTLET_GPIO */
    [AIRGUARD_INPUT_FAN_TACH] = GPIO_NUM_15,        /* FAN_TACH_GPIO */
    [AIRGUARD_INPUT_TCA_INT] = GPIO_NUM_38,         /* TCA_INT */
    [AIRGUARD_INPUT_USB_VBUS_DET] = GPIO_NUM_39,    /* USB_VBUS_DET */
};

static const gpio_num_t BUS_GPIO[] = {
    [AIRGUARD_BUS_DISPLAY_DIN] = GPIO_NUM_10,
    [AIRGUARD_BUS_DISPLAY_CLK] = GPIO_NUM_11,
    [AIRGUARD_BUS_DISPLAY_CS] = GPIO_NUM_12,
    [AIRGUARD_BUS_I2C_SDA] = GPIO_NUM_13,
    [AIRGUARD_BUS_I2C_SCL] = GPIO_NUM_14,
    [AIRGUARD_BUS_PMS_RX_FROM_SENSOR] = GPIO_NUM_16,
    [AIRGUARD_BUS_PMS_TX_TO_SENSOR] = GPIO_NUM_17,
    [AIRGUARD_BUS_PMS_SET] = GPIO_NUM_18,
    [AIRGUARD_BUS_PMS_RESET] = GPIO_NUM_21,
    [AIRGUARD_BUS_USB_D_MINUS] = GPIO_NUM_19,
    [AIRGUARD_BUS_USB_D_PLUS] = GPIO_NUM_20,
    [AIRGUARD_BUS_UART0_TX] = GPIO_NUM_43,
    [AIRGUARD_BUS_UART0_RX] = GPIO_NUM_44,
    [AIRGUARD_BUS_BOOT] = GPIO_NUM_0,
};

static void configure_output_safe(airguard_output_t output)
{
    gpio_num_t pin = airguard_board_output_gpio(output);

    if (pin == GPIO_NUM_NC) {
        ESP_LOGW(TAG, "output %d has no assigned GPIO yet; leaving disabled", output);
        return;
    }

    bool active_high = airguard_board_output_active_high(output);
    int off_level = active_high ? 0 : 1;

    gpio_config_t cfg = {
        .pin_bit_mask = 1ULL << pin,
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };

    gpio_set_level(pin, off_level);
    gpio_config(&cfg);
    gpio_set_level(pin, off_level);
}

void airguard_board_set_output_off(airguard_output_t output)
{
    gpio_num_t pin = airguard_board_output_gpio(output);

    if (pin == GPIO_NUM_NC) {
        return;
    }

    bool active_high = airguard_board_output_active_high(output);
    gpio_set_level(pin, active_high ? 0 : 1);
}

void airguard_board_set_output_level(airguard_output_t output, bool active)
{
    gpio_num_t pin = airguard_board_output_gpio(output);

    if (pin == GPIO_NUM_NC) {
        return;
    }

    bool active_high = airguard_board_output_active_high(output);
    int level = active ? (active_high ? 1 : 0) : (active_high ? 0 : 1);
    gpio_set_level(pin, level);
}

static void configure_input_safe(airguard_input_t input)
{
    gpio_num_t pin = airguard_board_input_gpio(input);

    if (pin == GPIO_NUM_NC) {
        ESP_LOGW(TAG, "input %d has no assigned GPIO; leaving disabled", input);
        return;
    }

    gpio_config_t cfg = {
        .pin_bit_mask = 1ULL << pin,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };

    gpio_config(&cfg);
}

void airguard_board_apply_safe_boot_state(void)
{
    configure_output_safe(AIRGUARD_OUTPUT_SSR);
    configure_output_safe(AIRGUARD_OUTPUT_RELAY);
    configure_output_safe(AIRGUARD_OUTPUT_BUZZER);
    configure_output_safe(AIRGUARD_OUTPUT_FAN_PWM);

    ESP_LOGW(TAG, "CURRENT_DOUT/GPIO2 is not configured; use CURRENT_ADC_NODE until external DOUT level is verified");
    ESP_LOGW(TAG, "FAN_PWM/GPIO6 assumes external open-drain adapter; fan PWM load is inverted");
    ESP_LOGW(TAG, "external TCA9555 IO is 3V3-only; raw expander IO must remain role-protected");
    ESP_LOGW(TAG, "PMS UART and fan tach lines require verified 3V3/open-drain compatible modules");
    configure_input_safe(AIRGUARD_INPUT_FAN_TACH);
    configure_input_safe(AIRGUARD_INPUT_TCA_INT);
    configure_input_safe(AIRGUARD_INPUT_USB_VBUS_DET);

    ESP_LOGI(TAG, "safe boot state applied; high-risk outputs are OFF");
}

gpio_num_t airguard_board_output_gpio(airguard_output_t output)
{
    if (output < 0 || output >= (airguard_output_t)(sizeof(OUTPUT_GPIO) / sizeof(OUTPUT_GPIO[0]))) {
        return GPIO_NUM_NC;
    }
    return OUTPUT_GPIO[output];
}

bool airguard_board_output_active_high(airguard_output_t output)
{
    if (output < 0 || output >= (airguard_output_t)(sizeof(OUTPUT_ACTIVE_HIGH) / sizeof(OUTPUT_ACTIVE_HIGH[0]))) {
        return true;
    }
    return OUTPUT_ACTIVE_HIGH[output];
}

bool airguard_board_output_inverted_at_load(airguard_output_t output)
{
    if (output < 0 || output >= (airguard_output_t)(sizeof(OUTPUT_INVERTED_AT_LOAD) / sizeof(OUTPUT_INVERTED_AT_LOAD[0]))) {
        return false;
    }
    return OUTPUT_INVERTED_AT_LOAD[output];
}

gpio_num_t airguard_board_input_gpio(airguard_input_t input)
{
    if (input < 0 || input >= (airguard_input_t)(sizeof(INPUT_GPIO) / sizeof(INPUT_GPIO[0]))) {
        return GPIO_NUM_NC;
    }
    return INPUT_GPIO[input];
}

gpio_num_t airguard_board_bus_gpio(airguard_bus_signal_t signal)
{
    if (signal < 0 || signal >= (airguard_bus_signal_t)(sizeof(BUS_GPIO) / sizeof(BUS_GPIO[0]))) {
        return GPIO_NUM_NC;
    }
    return BUS_GPIO[signal];
}
