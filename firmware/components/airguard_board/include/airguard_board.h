#pragma once

#include <stdbool.h>

#include "driver/gpio.h"

#define AIRGUARD_DEVICE_NAME "AirGuard 300"
#define AIRGUARD_BOARD_REVISION "rev1"

/*
 * Board mapping is fixed for AirGuard 300 Rev.1.
 * Profiles may not override these pins.
 */

typedef enum {
    AIRGUARD_OUTPUT_SSR = 0,
    AIRGUARD_OUTPUT_RELAY,
    AIRGUARD_OUTPUT_BUZZER,
    AIRGUARD_OUTPUT_FAN_PWM,
} airguard_output_t;

typedef enum {
    AIRGUARD_INPUT_CURRENT_ADC = 0,
    AIRGUARD_INPUT_CURRENT_DOUT,
    AIRGUARD_INPUT_TEMP_CHAMBER,
    AIRGUARD_INPUT_TEMP_OUTLET,
    AIRGUARD_INPUT_FAN_TACH,
    AIRGUARD_INPUT_TCA_INT,
    AIRGUARD_INPUT_USB_VBUS_DET,
} airguard_input_t;

typedef enum {
    AIRGUARD_BUS_DISPLAY_DIN = 0,
    AIRGUARD_BUS_DISPLAY_CLK,
    AIRGUARD_BUS_DISPLAY_CS,
    AIRGUARD_BUS_I2C_SDA,
    AIRGUARD_BUS_I2C_SCL,
    AIRGUARD_BUS_PMS_RX_FROM_SENSOR,
    AIRGUARD_BUS_PMS_TX_TO_SENSOR,
    AIRGUARD_BUS_PMS_SET,
    AIRGUARD_BUS_PMS_RESET,
    AIRGUARD_BUS_USB_D_MINUS,
    AIRGUARD_BUS_USB_D_PLUS,
    AIRGUARD_BUS_UART0_TX,
    AIRGUARD_BUS_UART0_RX,
    AIRGUARD_BUS_BOOT,
} airguard_bus_signal_t;

void airguard_board_apply_safe_boot_state(void);
gpio_num_t airguard_board_output_gpio(airguard_output_t output);
bool airguard_board_output_active_high(airguard_output_t output);
bool airguard_board_output_inverted_at_load(airguard_output_t output);
void airguard_board_set_output_off(airguard_output_t output);
void airguard_board_set_output_level(airguard_output_t output, bool active);
gpio_num_t airguard_board_input_gpio(airguard_input_t input);
gpio_num_t airguard_board_bus_gpio(airguard_bus_signal_t signal);
