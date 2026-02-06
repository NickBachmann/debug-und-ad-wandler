#pragma once
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// ===================== Konfiguration per Defines =====================

#ifndef LOG_ENABLE
#define LOG_ENABLE 1
#endif

#define LOG_LEVEL_ERROR 0
#define LOG_LEVEL_WARN  1
#define LOG_LEVEL_INFO  2
#define LOG_LEVEL_DEBUG 3
#define LOG_LEVEL_TRACE 4

#ifndef LOG_LEVEL
#define LOG_LEVEL LOG_LEVEL_INFO
#endif

#ifndef LOG_WITH_FILELINE
#define LOG_WITH_FILELINE 1
#endif

#ifndef LOG_WITH_FUNC
#define LOG_WITH_FUNC 0
#endif

// ===================== API =====================

// STM32 HAL UART forward declaration (ohne HAL-Header im .h zu erzwingen)
typedef struct __UART_HandleTypeDef UART_HandleTypeDef;

// UART setzen (bei Init aufrufen)
void log_init(UART_HandleTypeDef *huart);

// Logging-Calls
#if LOG_ENABLE

  void log_printf_impl(int lvl,
#if LOG_WITH_FILELINE
                       const char *file, int line,
#endif
#if LOG_WITH_FUNC
                       const char *func,
#endif
                       const char *fmt, ...);

  // interne Helfer für optionale Argumente
  #if LOG_WITH_FILELINE
    #define _LOG_FL __FILE__, __LINE__,
  #else
    #define _LOG_FL
  #endif

  #if LOG_WITH_FUNC
    #define _LOG_FN __func__,
  #else
    #define _LOG_FN
  #endif

  #if LOG_LEVEL >= LOG_LEVEL_ERROR
    #define LOGE(fmt, ...) log_printf_impl(LOG_LEVEL_ERROR, _LOG_FL _LOG_FN fmt, ##__VA_ARGS__)
  #else
    #define LOGE(...) ((void)0)
  #endif

  #if LOG_LEVEL >= LOG_LEVEL_WARN
    #define LOGW(fmt, ...) log_printf_impl(LOG_LEVEL_WARN,  _LOG_FL _LOG_FN fmt, ##__VA_ARGS__)
  #else
    #define LOGW(...) ((void)0)
  #endif

  #if LOG_LEVEL >= LOG_LEVEL_INFO
    #define LOGI(fmt, ...) log_printf_impl(LOG_LEVEL_INFO,  _LOG_FL _LOG_FN fmt, ##__VA_ARGS__)
  #else
    #define LOGI(...) ((void)0)
  #endif

  #if LOG_LEVEL >= LOG_LEVEL_DEBUG
    #define LOGD(fmt, ...) log_printf_impl(LOG_LEVEL_DEBUG, _LOG_FL _LOG_FN fmt, ##__VA_ARGS__)
  #else
    #define LOGD(...) ((void)0)
  #endif

  #if LOG_LEVEL >= LOG_LEVEL_TRACE
    #define LOGT(fmt, ...) log_printf_impl(LOG_LEVEL_TRACE, _LOG_FL _LOG_FN fmt, ##__VA_ARGS__)
  #else
    #define LOGT(...) ((void)0)
  #endif

#else
  #define LOGE(...) ((void)0)
  #define LOGW(...) ((void)0)
  #define LOGI(...) ((void)0)
  #define LOGD(...) ((void)0)
  #define LOGT(...) ((void)0)
#endif

#ifdef __cplusplus
}
#endif
