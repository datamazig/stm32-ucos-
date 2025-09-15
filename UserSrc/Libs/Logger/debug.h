#ifndef _LIB_LOGGING_H
#define _LIB_LOGGING_H
#include <stdint.h>

#ifndef DEBUG_ENABLED
#define DEBUG_ENABLED (1)
#endif

#ifndef ASSERT_ENABLED
#define ASSERT_ENABLED (1)
#endif

#ifndef RELEASE_BUILD
#define RELEASE_BUILD (0)
#endif

#ifndef OBFUSCATED_LOGGING
#if RELEASE_BUILD
#define OBFUSCATED_LOGGING (1)
#define LOG_COMPILE_TIME_LEVEL LOG_LEVEL_ERROR
#else
#define OBFUSCATED_LOGGING (0)
#endif
#endif

#ifndef LOG_MAX_MESSAGE_LENGTH
#define LOG_MAX_MESSAGE_LENGTH (160)
#endif

#ifndef LOG_MAX_HEXDUMP_BYTE_PER_LINE
#define LOG_MAX_HEXDUMP_BYTE_PER_LINE (16)
#endif

#ifndef LOG_COMPILE_TIME_LEVEL
#define LOG_COMPILE_TIME_LEVEL LOG_LEVEL_ALL
#endif

typedef enum LogLevel
{
    LOG_LEVEL_ALL = 1,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARN,
    LOG_LEVEL_ERROR,
    LOG_LEVEL_ASSERT,
    LOG_LEVEL_PANIC,
    LOG_LEVEL_DEBUG,
    LOG_LEVEL_NONE
} LogLevel;

typedef void (*log_output_fn_type)(uint8_t *msg, uint32_t len);

void LoggerInit(log_output_fn_type output_fn, LogLevel level);
int log_enabled(int level);
void log_message(LogLevel level, const char *format, ...);
void log_hexdump(LogLevel level, const void *_ptr, int size);
void out_byte(uint8_t byte);

#if DEBUG_ENABLED
#define LOG_C(_level, _fmt, ...)                                                 \
    do                                                                           \
    {                                                                            \
        if (LOG_LEVEL_##_level >= LOG_COMPILE_TIME_LEVEL && !OBFUSCATED_LOGGING) \
        {                                                                        \
            log_message(LOG_LEVEL_##_level, _fmt, ##__VA_ARGS__);                \
        }                                                                        \
        else                                                                     \
        {                                                                        \
            log_message(LOG_LEVEL_##_level, "\r\n%s:%d", __FILE__, __LINE__);    \
        }                                                                        \
    } while (0)

#define LOG_DUMP_C(_level, _data, _size)                                         \
    do                                                                           \
    {                                                                            \
        if (LOG_LEVEL_##_level >= LOG_COMPILE_TIME_LEVEL && !OBFUSCATED_LOGGING) \
        {                                                                        \
            log_hexdump(LOG_LEVEL_##_level, _data, _size);                       \
        }                                                                        \
        else                                                                     \
        {                                                                        \
            log_message(LOG_LEVEL_##_level, "\r\n%s:%d", __FILE__, __LINE__);    \
        }                                                                        \
    } while (0)

#define DEBUG(fmt, ...) LOG_C(DEBUG, "" fmt, ##__VA_ARGS__)
#define INFO(fmt, ...) LOG_C(INFO, "[INFO ]  " fmt, ##__VA_ARGS__)
#define WARN(fmt, ...) LOG_C(WARN, "[WARN ]  " fmt, ##__VA_ARGS__)
#define ERROR(fmt, ...) LOG_C(ERROR, "[ERROR]  " fmt, ##__VA_ARGS__)
#define PANIC(fmt, ...) LOG_C(PANIC, "[PANIC]  " fmt, ##__VA_ARGS__)
#define LOG_ASS(fmt, ...) LOG_C(ASSERT, fmt, ##__VA_ARGS__)
#define HEXDUMP(data, size) LOG_DUMP_C(PANIC, data, size)
#define LOG_ISENABLED(_level) (LOG_LEVEL_##_level >= LOG_COMPILE_TIME_LEVEL && log_enabled(LOG_LEVEL_##_level))
#else
#define DEBUG(fmt, ...)
#define INFO(fmt, ...)
#define WARN(fmt, ...)
#define ERROR(fmt, ...)
#define PANIC(fmt, ...)
#define LOG_ASS(fmt, ...)
#define HEXDUMP(data, size)
#define LOG_ISENABLED(_level) (0)
#endif

#if ASSERT_ENABLED
/* Macro to convert a number to a string. */
#define TOSTRING(x) _TOSTRING(x)
/* A helper macro used by \ref TOSTRING. */
#define _TOSTRING(x) #x
#define ASSERT_NONVOID(f, ret)                                                                 \
    do                                                                                         \
    {                                                                                          \
        if (!(f))                                                                              \
        {                                                                                      \
            LOG_ASS("\r\nASSERT failed (" __FILE__ ":" TOSTRING(__LINE__) "). Expected: " #f); \
            return ret;                                                                        \
        }                                                                                      \
    } while (0)
#define ASSERT_VOID(f)                                                                         \
    do                                                                                         \
    {                                                                                          \
        if (!(f))                                                                              \
        {                                                                                      \
            LOG_ASS("\r\nASSERT failed (" __FILE__ ":" TOSTRING(__LINE__) "). Expected: " #f); \
            return;                                                                            \
        }                                                                                      \
    } while (0)
#define ASSERT(f, desc)                                                                           \
    do                                                                                            \
    {                                                                                             \
        if (!(f))                                                                                 \
        {                                                                                         \
            LOG_ASS("\r\nASSERT failed (" __FILE__ ":" TOSTRING(__LINE__) "). Expected: " #desc); \
        }                                                                                         \
    } while (0)
#else
#define ASSERT_NONVOID(f, ret) \
    do                         \
    {                          \
        if (!(f))              \
        {                      \
            return ret;        \
        }                      \
    } while (0)
#define ASSERT_VOID(f) \
    do                 \
    {                  \
        if (!(f))      \
        {              \
            return;    \
        }              \
    } while (0)
#define ASSERT(f, desc) \
    (void)0
#endif

#endif
