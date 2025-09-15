/*****************************************************************************
 ** File:
 **   $Id: ush.c 1.0 2020/12/08 14:56:35EST thanhnt Exp  $
 **
 **  This software was created by VHT MbedTeam and may be used, distributed
 **  and modified only pursuant to the terms of that agreement.
 **
 ** Purpose: 
 **     This file contains the implement of uShell.
 **
 ** References:
 **   
 ** Notes:
 **
 **   $Log: ush.c  $
 **   Revision 1.0 2020/12/08 14:56:35EST thanhnt 
 **   Implement the lib.
 *****************************************************************************/
#include <stdarg.h>
#include <stdio.h>
#include "ush.h"
#include "ush_libc.h"
#include "ush_cmd.h"

/*****************************************************************************
 * PRIVATE TYPEDEF
 * ***************************************************************************/

typedef enum
{
    WAIT_NORMAL,
    WAIT_SPEC_KEY,
    WAIT_FUNC_KEY,
} USH_InputStat_t;

typedef struct {
    USH_InputStat_t            stat;
    uint8_t                    line[USH_CFG_CMD_SIZE];
    uint8_t                    line_position;
    uint8_t                    line_curpos;
    SList_t                    shellList;

    USH_PrintMsgFunc_t         fcnPrintOut;
    USH_GetCharFunc_t          fcnGetChar;

#ifdef USH_USING_HISTORY
    uint16_t                   current_history;
    uint16_t                   history_count;
    uint8_t                    cmd_history[USH_CFG_HISTORY_LINES][USH_CFG_CMD_SIZE];
#endif

#ifdef USH_USING_AUTH
    uint8_t                    password[USH_AUTH_PASSWD_MAX];
#endif
} USH_Shell_t;

/*****************************************************************************
 * PRIVATE RESOURCE
 * ***************************************************************************/
static USH_Shell_t gShell;

/*****************************************************************************
 * PRIVATE PROTOTYPE DECLARATION
 * ***************************************************************************/
static int USH_mGetchar(USH_Shell_t *shell);

#ifdef USH_USING_HISTORY
static void USH_HistoryHandle(USH_Shell_t *shell);
static void USH_HistoryPush(USH_Shell_t *shell);
#endif

#ifdef USH_USING_AUTH
static uint8_t* USH_GetPassword(USH_Shell_t *shell);
static void USH_WaitAuth(USH_Shell_t *shell);
#endif

/*****************************************************************************
 * PRIVATE FUNCTIONS
 * ***************************************************************************/
static int USH_mGetchar(USH_Shell_t *shell)
{
    if (shell->fcnGetChar)
    {
        return shell->fcnGetChar();
    }
    return '\0';
}

#ifdef USH_USING_HISTORY
static void USH_HistoryHandle(USH_Shell_t *shell)
{
    // Clear current line
    USH_Printf("\033[2K\r");
    USH_Printf("%s%s", USH_GetPrompt(), shell->line);
}

static void USH_HistoryPush(USH_Shell_t *shell)
{
    if (shell->line_position != 0)
    {
        /* push history */
        if (shell->history_count >= USH_CFG_HISTORY_LINES)
        {
            /* if current cmd is same as last cmd, don't push */
            if (ush_memcmp(&shell->cmd_history[USH_CFG_HISTORY_LINES - 1], shell->line, USH_CFG_CMD_SIZE))
            {
                /* move history */
                int index;
                for (index = 0; index < USH_CFG_HISTORY_LINES - 1; index ++)
                {
                    ush_memcpy(&shell->cmd_history[index][0],
                           &shell->cmd_history[index + 1][0], USH_CFG_CMD_SIZE);
                }
                ush_memset(&shell->cmd_history[index][0], 0, USH_CFG_CMD_SIZE);
                ush_memcpy(&shell->cmd_history[index][0], shell->line, shell->line_position);

                /* it's the maximum history */
                shell->history_count = USH_CFG_HISTORY_LINES;
            }
        }
        else
        {
            /* if current cmd is same as last cmd, don't push */
            if (shell->history_count == 0 || ush_memcmp(&shell->cmd_history[shell->history_count - 1], shell->line, USH_CFG_CMD_SIZE))
            {
                shell->current_history = shell->history_count;
                ush_memset(&shell->cmd_history[shell->history_count][0], 0, USH_CFG_CMD_SIZE);
                ush_memcpy(&shell->cmd_history[shell->history_count][0], shell->line, shell->line_position);

                /* increase count and set current history position */
                shell->history_count ++;
            }
        }
    }
    shell->current_history = shell->history_count;
}
#endif

#ifdef USH_USING_AUTH
static uint8_t* USH_GetPassword(USH_Shell_t *shell)
{
    return shell->password;
}

static void USH_WaitAuth(USH_Shell_t *shell)
{
    int ch;
    uint8_t input_finish = USH_FALSE;
    uint8_t password[USH_AUTH_PASSWD_MAX] = { 0 };
    uint32_t cur_pos = 0;
    /* password not set */
    if (ush_strlen(USH_GetPassword(shell)) == 0) return;

    while (1)
    {
        USH_Printf("Password for login: ");
        while (!input_finish)
        {
            while (1)
            {
                /* read one character from device */
                ch = USH_mGetchar(shell);
                if (ch < 0)
                {
                    continue;
                }

                if (ch >= ' ' && ch <= '~' && cur_pos < USH_AUTH_PASSWD_MAX)
                {
                    /* change the printable characters to '*' */
                    USH_Printf("*");
                    password[cur_pos++] = ch;
                }
                else if (ch == '\b' && cur_pos > 0)
                {
                    /* backspace */
                    password[cur_pos] = '\0';
                    cur_pos--;
                    USH_Printf("\b \b");
                }
                else if (ch == '\r' || ch == '\n')
                {
                    USH_Printf("\r\n");
                    input_finish = USH_TRUE;
                    break;
                }
            }
        }

        if (!ush_strncmp(shell->password, password, USH_AUTH_PASSWD_MAX)) return;
        else
        {
            /* authentication failed */
            USH_Printf("Sorry, try again.\r\n");
            cur_pos = 0;
            input_finish = USH_FALSE;
            ush_memset(password, '\0', USH_AUTH_PASSWD_MAX);
        }
    }
}
#endif

/*****************************************************************************
 * PUBLIC FUNCTIONS
 * ***************************************************************************/
int USH_RegisterIO_Printf(USH_PrintMsgFunc_t outFcn)
{
    gShell.fcnPrintOut = outFcn;
    return USH_ERROR_OK;
}

int USH_RegisterIO_Getchar(USH_GetCharFunc_t inFcn)
{
    gShell.fcnGetChar = inFcn;
    return USH_ERROR_OK;
}

void USH_Printf(const char *format, ...)
{
    if (!gShell.fcnPrintOut)
    {
        return;
    }

    va_list vArgs;
    int n;
    static uint8_t buf[USH_CFG_PRINT_BUF_SIZE];

    va_start(vArgs, format);
    n = vsnprintf((char*)buf, sizeof(buf), format, vArgs);
    va_end(vArgs);

    if (n > (int)sizeof(buf) - 1)
    {
        buf[sizeof(buf) - 2] = '~';
        n = sizeof(buf) - 1;
    }

    // End of message set be null
    buf[n] = '\0';

    if (gShell.fcnPrintOut)
        gShell.fcnPrintOut(buf, n);
}

int USH_Getchar()
{
    return USH_mGetchar(&gShell);
}

#ifdef USH_USING_AUTH
int USH_SetPassword(const char* passwd)
{
    int32_t pw_len = ush_strlen((const uint8_t*)passwd);
    if (pw_len < USH_AUTH_PASSWD_MIN || pw_len > USH_AUTH_PASSWD_MAX)
    {
        return USH_ERROR_FAILED;
    }
    ush_strncpy(gShell.password, (const uint8_t*)passwd, USH_AUTH_PASSWD_MAX);
    return USH_ERROR_OK;
}
#endif

void USH_Thread_Entry(void *params)
{
    int ch;
    USH_Shell_t *shell = &gShell;

    // Check input source
    if(!shell->fcnGetChar)
    {
        USH_Printf("\r\n[USH] ERROR: There is no input source.\r\nUSH stopped!");
        return;
    }

#ifdef USH_USING_AUTH
    /* set the default password when the password isn't setting */
    if (ush_strlen(USH_GetPassword(shell)) == 0)
    {
        if (USH_SetPassword(USH_AUTH_DEFAULT_PASSWD) != USH_ERROR_OK)
        {
            USH_Printf("USH password set failed.\r\n");
        }
    }
    /* waiting authenticate success */
    USH_WaitAuth(shell);
#endif

    // Register build-in CMD
    USH_CMD_RegisterBuildinCommands();

    USH_Printf(USH_GetPrompt());
    while (1)
    {
        ch = USH_mGetchar(shell);

        if(ch < 0)
        {
            continue;
        }

        /*
         * handle control key
         * up key  : 0x1b 0x5b 0x41
         * down key: 0x1b 0x5b 0x42
         * right key:0x1b 0x5b 0x43
         * left key: 0x1b 0x5b 0x44
         */
        if (ch == 0x1b)
        {
            shell->stat = WAIT_SPEC_KEY;
            continue;
        }
        else if (shell->stat == WAIT_SPEC_KEY)
        {
            if (ch == 0x5b)
            {
                shell->stat = WAIT_FUNC_KEY;
                continue;
            }

            shell->stat = WAIT_NORMAL;
        }
        else if (shell->stat == WAIT_FUNC_KEY)
        {
            shell->stat = WAIT_NORMAL;

            if(ch == 0x41) /* UP key */
            {
#ifdef USH_USING_HISTORY
                /* prev history */
                if (shell->current_history > 0)
                    shell->current_history --;
                else
                {
                    shell->current_history = 0;
                    continue;
                }

                /* copy the history command */
                ush_memcpy(shell->line, &shell->cmd_history[shell->current_history][0],
                       USH_CFG_CMD_SIZE);
                shell->line_curpos = shell->line_position = ush_strlen(shell->line);
                USH_HistoryHandle(shell);
#endif
                continue;
            }
            else if(ch == 0x42) /* DOWN key */
            {
#ifdef USH_USING_HISTORY                
                /* next history */
                if (shell->current_history < shell->history_count - 1)
                    shell->current_history ++;
                else
                {
                    /* set to the end of history */
                    if (shell->history_count != 0)
                        shell->current_history = shell->history_count - 1;
                    else
                        continue;
                }

                ush_memcpy(shell->line, &shell->cmd_history[shell->current_history][0],
                       USH_CFG_CMD_SIZE);
                shell->line_curpos = shell->line_position = ush_strlen(shell->line);
                USH_HistoryHandle(shell);
#endif
                continue;
            }
            else if(ch == 0x43) /* RIGHT key */
            {
                if (shell->line_curpos < shell->line_position)
                {
                    USH_Printf("%c", shell->line[shell->line_curpos]);
                    shell->line_curpos ++;
                }
                continue;
            }
            else if(ch == 0x44) /* LEFT key */
            {
                if (shell->line_curpos)
                {
                    USH_Printf("\b");
                    shell->line_curpos --;
                }
                continue;
            }
        }

        /* received null or error */
        if (ch == '\0' || ch == 0xFF) continue;
        /* handle tab key */
        else if (ch == '\t')
        {
            int i;
            /* move the cursor to the beginning of line */
            for (i = 0; i < shell->line_curpos; i++)
                USH_Printf("\b");

            /* auto complete */
            USH_CMD_AutoComplete(&shell->line[0]);
            /* re-calculate position */
            shell->line_curpos = shell->line_position = ush_strlen(shell->line);
            continue;
        }
        /* handle backspace key */
        else if (ch == 0x7f || ch == 0x08)
        {
            /* note that shell->line_curpos >= 0 */
            if (shell->line_curpos == 0)
                continue;

            shell->line_position--;
            shell->line_curpos--;

            if (shell->line_position > shell->line_curpos)
            {
                int i;

                ush_memmove(&shell->line[shell->line_curpos],
                           &shell->line[shell->line_curpos + 1],
                           shell->line_position - shell->line_curpos);
                shell->line[shell->line_position] = 0;

                USH_Printf("\b%s  \b", &shell->line[shell->line_curpos]);

                /* move the cursor to the origin position */
                for (i = shell->line_curpos; i <= shell->line_position; i++)
                    USH_Printf("\b");
            }
            else
            {
                USH_Printf("\b \b");
                shell->line[shell->line_position] = 0;
            }

            continue;
        }

        /* handle end of line, break */
        if (ch == '\r' || ch == '\n')
        {
#ifdef USH_USING_HISTORY
            USH_HistoryPush(shell);
#endif            
            USH_Printf("\r\n");
            USH_CMD_Exec(shell->line, shell->line_position);

            // End of process
            USH_Printf(USH_GetPrompt());
            ush_memset(shell->line, 0, sizeof(shell->line));
            shell->line_curpos = shell->line_position = 0;
            continue;
        }

        /* it's a large line, discard it */
        if (shell->line_position >= USH_CFG_CMD_SIZE)
            shell->line_position = 0;

        /* normal character */
        if (shell->line_curpos < shell->line_position)
        {
            int i;

            ush_memmove(&shell->line[shell->line_curpos + 1],
                       &shell->line[shell->line_curpos],
                       shell->line_position - shell->line_curpos);
            shell->line[shell->line_curpos] = ch;
            USH_Printf("%s", &shell->line[shell->line_curpos]);

            /* move the cursor to new position */
            for (i = shell->line_curpos; i < shell->line_position; i++)
                USH_Printf("\b");
        }
        else
        {
            shell->line[shell->line_position] = ch;
            USH_Printf("%c", ch);
        }

        shell->line_position ++;
        shell->line_curpos++;
        if (shell->line_position >= USH_CFG_CMD_SIZE)
        {
            /* clear command line */
            shell->line_position = 0;
            shell->line_curpos = 0;
        }
    }
}
