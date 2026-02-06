Verwendung (STM32L4 / HAL)
// z.B. in main.c nach MX_USART2_UART_Init();
log_init(&huart2);

LOGI("Boot ok");
LOGD("x=%d", 123);
LOGE("Fehler %d", err);

Compile-Time Abschalten (keine Strings/Calls im Binärfile)

In deinen Compiler-Defines (oder vor #include "log.h"):

Alles aus:

#define LOG_ENABLE 0


Level begrenzen:

#define LOG_LEVEL LOG_LEVEL_WARN


Datei/Zeile aus (spart Flash):

#define LOG_WITH_FILELINE 0