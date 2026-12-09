#include "logger.h"

#include <stdio.h>
#include <time.h>
#include <windows.h>

void log_message(log_level level, const char *format, ...) {
  static const WORD colors[] = {FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE,
                                FOREGROUND_GREEN | FOREGROUND_INTENSITY,
                                FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY,
                                FOREGROUND_RED | FOREGROUND_INTENSITY};
  const char *names[] = {"INFO", "OK", "WARN", "ERROR"};
  time_t now = time(NULL);
  struct tm local_time;
  char timestamp[20];
  va_list arguments;

  localtime_s(&local_time, &now);
  strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", &local_time);
  SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), colors[level]);
  printf("[%s] %-5s ", timestamp, names[level]);
  va_start(arguments, format);
  vprintf(format, arguments);
  va_end(arguments);
  putchar('\n');
  SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
}
