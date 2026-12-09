#pragma once

#include <stdarg.h>

typedef enum log_level {
  LOG_INFO,
  LOG_SUCCESS,
  LOG_WARNING,
  LOG_ERROR
} log_level;

void log_message(log_level level, const char *format, ...);
