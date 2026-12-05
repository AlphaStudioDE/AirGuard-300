#pragma once

#include <stdbool.h>

#include "esp_err.h"

esp_err_t airguard_setup_start_if_needed(bool force_setup);
bool airguard_setup_is_running(void);
