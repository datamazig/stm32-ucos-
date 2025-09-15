#include <stdarg.h>
#include <stdint.h>
#include "debug_printf.h"
#include "debug.h"

volatile log_output_fn_type write_callback = 0;

static LogLevel logLevel = LOG_LEVEL_ALL;

void LoggerInit(log_output_fn_type output_fn, LogLevel level)
{
    write_callback = output_fn;
    logLevel = level;
}

int log_enabled(int level)
{
    if (level >= logLevel)
    {
        return 1;
    }
    return 0;
}

void log_message(LogLevel level, const char *format, ...)
{
    if (!write_callback || (level < logLevel))
    {
        return;
    }

    va_list vArgs;
    int n;
    static uint8_t buf[LOG_MAX_MESSAGE_LENGTH];

    va_start(vArgs, format);
    n = vsnprintf((char*)buf, sizeof(buf), format, vArgs);
    va_end(vArgs);

    if (n > (int)sizeof(buf) - 1)
    {
        buf[sizeof(buf) - 2] = '~';
        n = sizeof(buf) - 1;
    }

    if (write_callback)
        write_callback((uint8_t*)buf, n);
}

void out_byte(uint8_t byte)
{
    if (write_callback)
        write_callback((uint8_t*)&byte, 1);
}

void log_hexdump(LogLevel level, const void *_ptr, int size)
{
    if (size <= 0 || !write_callback || (level < logLevel))
    {
        return;
    }

    const unsigned char *ptr = _ptr;
    const char hex[] = "0123456789abcdef";
    unsigned int i;
    int offs = 0;
    
    // Hex data is flushed in chunks (1byte ~ [xx][ ] => take 3 slots)
    static char buf[LOG_MAX_HEXDUMP_BYTE_PER_LINE * 3 + 1];

    // Compatibility callback expects null-terminated strings
    buf[sizeof(buf) - 1] = 0;

    log_message(level, "\r\n[HEXDUMP ptr %p, len %zd]", ptr, size);

    while (size > 0)
    {
        log_message(level, "\r\n%p: ", ptr);
        for (i = 0; i < (size > LOG_MAX_HEXDUMP_BYTE_PER_LINE ? LOG_MAX_HEXDUMP_BYTE_PER_LINE : size); i++)
        {
            buf[offs++] = hex[*ptr >> 4];
            buf[offs++] = hex[*ptr & 0x0f];
            buf[offs++] = ' ';
            ptr++;
        }
        buf[offs] = 0x00;
        log_message(level, "%s", buf);
        if (size < LOG_MAX_HEXDUMP_BYTE_PER_LINE)
            break;
        size -= LOG_MAX_HEXDUMP_BYTE_PER_LINE;
        offs = 0;
    }
}
