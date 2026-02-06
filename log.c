#include "log.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

// Hier brauchst du HAL:
#include "stm32l4xx_hal.h"

static UART_HandleTypeDef *s_huart = NULL;

void log_init(UART_HandleTypeDef *huart) {
  s_huart = huart;
}

static const char *lvl_str(int lvl) {
  switch (lvl) {
    case LOG_LEVEL_ERROR: return "E";
    case LOG_LEVEL_WARN:  return "W";
    case LOG_LEVEL_INFO:  return "I";
    case LOG_LEVEL_DEBUG: return "D";
    case LOG_LEVEL_TRACE: return "T";
    default:              return "?";
  }
}

static void uart_write(const char *s, uint16_t len) {
  if (!s_huart || !s || !len) return;
  (void)HAL_UART_Transmit(s_huart, (uint8_t*)s, len, 50); // blocking & simpel
}

void log_printf_impl(int lvl,
#if LOG_WITH_FILELINE
                     const char *file, int line,
#endif
#if LOG_WITH_FUNC
                     const char *func,
#endif
                     const char *fmt, ...)
{
  char buf[256];
  int n = 0;

  n += snprintf(buf + n, sizeof(buf) - n, "[%s]", lvl_str(lvl));

#if LOG_WITH_FILELINE
  // nur basename (ohne Pfad) -> spart Platz in der Ausgabe
  const char *base = file;
  const char *s1 = strrchr(file, '/');
  const char *s2 = strrchr(file, '\\');
  if (s1 && s1[1]) base = s1 + 1;
  if (s2 && s2[1]) base = s2 + 1;
  n += snprintf(buf + n, sizeof(buf) - n, "[%s:%d]", base, line);
#endif

#if LOG_WITH_FUNC
  n += snprintf(buf + n, sizeof(buf) - n, "[%s]", func);
#endif

  n += snprintf(buf + n, sizeof(buf) - n, " ");

  va_list ap;
  va_start(ap, fmt);
  n += vsnprintf(buf + n, sizeof(buf) - n, fmt, ap);
  va_end(ap);

  // CRLF
  if (n < (int)sizeof(buf) - 2) {
    buf[n++] = '\r';
    buf[n++] = '\n';
  } else {
    buf[sizeof(buf) - 2] = '\r';
    buf[sizeof(buf) - 1] = '\n';
    n = sizeof(buf);
  }

  uart_write(buf, (uint16_t)n);
}
