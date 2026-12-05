#pragma once

#include <stddef.h>

#include "esp_err.h"

void airguard_api_init(void);
esp_err_t airguard_api_make_status_json(char *buffer, size_t buffer_len);
