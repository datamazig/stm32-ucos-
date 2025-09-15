/*****************************************************************************
 ** File:
 **   $Id: ush_cmd.c 1.0 2020/12/08 14:56:35EST thanhnt Exp  $
 **
 **  This software was created by VHT MbedTeam and may be used, distributed
 **  and modified only pursuant to the terms of that agreement.
 **
 ** Purpose: 
 **     This file contains the Command parsing, process and build-in commands.
 **
 ** References:
 **   
 ** Notes:
 **
 **   $Log: ush_cmd.c  $
 **   Revision 1.0 2020/12/08 14:56:35EST thanhnt 
 **   Implement the lib.
 *****************************************************************************/
#include "ush_cmd.h"
#include "ush_libc.h"

/*****************************************************************************
 * PRIVATE TYPEDEF
 * ***************************************************************************/
typedef struct {
    uint8_t    isUseCustomPrompt;
    uint8_t    strCustomPrompt[USH_CFG_PROMPT_MAX_SIZE];
} USH_CustomPrompt_t;

/*****************************************************************************
 * PRIVATE BUILDIN CMD PROTOTYPE DECLARATION
 * ***************************************************************************/
static int USH_CMD_Buildin_help(int argc, char **argv);
static int USH_CMD_Buildin_clear(int argc, char **argv);
static int USH_CMD_Buildin_hexdump(int argc, char **argv);
static int USH_CMD_Buildin_hexdump_handle(const void *_ptr, int size);

/*****************************************************************************
 * PRIVATE FUNCTION PROTOTYPE DECLRATION
 *****************************************************************************/
static int ush_str_common(const uint8_t *str1, const uint8_t *str2);
static void USH_CMD_AutoCompleteHandler(uint8_t *prefix);
static int USH_CMD_Exec_Cmd(uint8_t *cmd, uint32_t length, int *retp);
static int USH_CMD_SplitArgs(uint8_t *cmd, uint32_t length, uint8_t *argv[USH_CFG_ARG_MAX]);

/*****************************************************************************
 * PRIVATE RESOURCE
 * ***************************************************************************/
static USH_CustomPrompt_t gCustomPrompt = {
    .isUseCustomPrompt = USH_FALSE,
    .strCustomPrompt= { 0 }
};

static SList_t gCmdList = SLIST_OBJECT_INIT(gCmdList);

static USH_Syscall_t gSystemBuildinCmds[] = {
    {
        .name = "help",
        .desc = "List all the registered commands.",
        .func = USH_CMD_Buildin_help
    },
    {
        .name = "clear",
        .desc = "Clear the console screen.",
        .func = USH_CMD_Buildin_clear
    },
    {
        .name = "hexdump",
        .desc = "Display memory data in hexadecimal format.",
        .func = USH_CMD_Buildin_hexdump
    },
};

/*****************************************************************************
 * CMD BUILDIN
 * ***************************************************************************/
static int USH_CMD_Buildin_help(int argc, char **argv)
{
    SList_t *curNode;
    USH_Syscall_t *cmd;

    USH_Printf("\r\nuShell v%d.%d.%d (build: %s)",
        USH_VERSION, USH_SUBVERSION, USH_REVISION,
        USH_BUILDDATE);
    USH_Printf("\r\nCopyright (c) 2020 MBed Team - VHT");
    USH_Printf("\r\n----------------------------------");
    USH_Printf("\r\nuShell commands:\r\n");
    {
        slist_for_each(curNode, &gCmdList)
        {
            cmd = (USH_Syscall_t*) curNode;
            USH_Printf(" %-16s - %s\r\n", cmd->name, cmd->desc);
        }
    }
    return 0;
}

static int USH_CMD_Buildin_clear(int argc, char **argv)
{
    // Clear console screen
    USH_Printf("\033[2J\r");
    return 0;
}

static int USH_CMD_Buildin_hexdump(int argc, char **argv)
{
    if(argc < 2 || argc > 3)
    {
        USH_Printf("\r\nUsage:\r\n hexdump <address> <size>\r\n");
        USH_Printf("\r\nExample:\r\n hexdump 0xA12345 100\r\n");
        return USH_ERROR_FAILED;
    }

    long address = ush_strtol(argv[1], NULL, 0);
    uint32_t size = ush_strtol(argv[2], NULL, 0);

    USH_CMD_Buildin_hexdump_handle((void*)address, size);

    USH_Printf("\r\n\n");

    return USH_ERROR_OK;
}

/*****************************************************************************
 * CMD BUILDIN HANDLER
 * ***************************************************************************/
#define USH_LOG_MAX_HEXDUMP_BYTE_PER_LINE (16)
#define __is_print(ch)                    ((unsigned int)((ch) - ' ') < 127u - ' ')
static int USH_CMD_Buildin_hexdump_handle(const void *_ptr, int size)
{
    if (size <= 0)
    {
        return 0;
    }

    const unsigned char *ptr = _ptr;
    const char hex[] = "0123456789abcdef";
    unsigned int i;
    int offsHex = 0;
    int offsChar = 0;
    
    // Hex data is flushed in chunks (1byte ~ [xx][ ] => take 3 slots)
    static uint8_t buf_hexdump[USH_LOG_MAX_HEXDUMP_BYTE_PER_LINE * 3 + 1];
    // Plain text data in chunks (1byte ~ [ ] + 1 space before string)
    static uint8_t buf_chardump[USH_LOG_MAX_HEXDUMP_BYTE_PER_LINE + 1];

    // Compatibility callback expects null-terminated strings
    ush_memset(buf_hexdump, 0, sizeof(buf_hexdump));
    ush_memset(buf_chardump, 0, sizeof(buf_chardump));

    USH_Printf("\r\nHexdump data from 0x%08X, size is %ld.\r\n", ptr, size);
    USH_Printf("\r\n-Offset- (h)  0  1  2  3  4  5  6  7  8  9  A  B  C  D  E  F");
    while (size > 0)
    {
        USH_Printf("\r\n0x%08X:  ", ptr);
        for (i = 0; i < (size > USH_LOG_MAX_HEXDUMP_BYTE_PER_LINE ? USH_LOG_MAX_HEXDUMP_BYTE_PER_LINE : size); i++)
        {
            // Print hex
            buf_hexdump[offsHex++] = hex[*ptr >> 4];
            buf_hexdump[offsHex++] = hex[*ptr & 0x0f];
            buf_hexdump[offsHex++] = ' ';
            // Print plain text
            buf_chardump[offsChar++] = __is_print(*ptr) ? *ptr : '.';

            ptr++;
        }
        buf_hexdump[offsHex] = '\0';
        buf_chardump[offsChar] = '\0';

        USH_Printf("%-*s", USH_LOG_MAX_HEXDUMP_BYTE_PER_LINE * 3, (char*)buf_hexdump);
        USH_Printf(" %s", (char*)buf_chardump);

        if (size < USH_LOG_MAX_HEXDUMP_BYTE_PER_LINE)
            break;
        size -= USH_LOG_MAX_HEXDUMP_BYTE_PER_LINE;
        offsHex = 0;
        offsChar = 0;
    }

    return 0;
}

/*****************************************************************************
 * PRIVATE FUNCTIONS
 * ***************************************************************************/
static int ush_str_common(const uint8_t *str1, const uint8_t *str2)
{
    const uint8_t *str = str1;

    while ((*str != 0) && (*str2 != 0) && (*str == *str2))
    {
        str ++;
        str2 ++;
    }

    return (str - str1);
}

static int USH_CMD_SplitArgs(uint8_t *cmd, uint32_t length, uint8_t *argv[USH_CFG_ARG_MAX])
{
    uint8_t *ptr;
    uint32_t position;
    uint32_t argc;
    uint32_t i;

    ptr = cmd;
    position = 0; argc = 0;

    while (position < length)
    {
        /* strip bank and tab */
        while ((*ptr == ' ' || *ptr == '\t') && position < length)
        {
            *ptr = '\0';
            ptr ++; position ++;
        }

        if(argc >= USH_CFG_ARG_MAX)
        {
            USH_Printf("Too many args ! We only Use:\r\n");
            for(i = 0; i < argc; i++)
            {
                USH_Printf("%s ", argv[i]);
            }
            USH_Printf("\r\n");
            break;
        }

        if (position >= length) break;

        /* handle string */
        if (*ptr == '"')
        {
            ptr ++; position ++;
            argv[argc] = ptr; argc ++;

            /* skip this string */
            while (*ptr != '"' && position < length)
            {
                if (*ptr == '\\')
                {
                    if (*(ptr + 1) == '"')
                    {
                        ptr ++; position ++;
                    }
                }
                ptr ++; position ++;
            }
            if (position >= length) break;

            /* skip '"' */
            *ptr = '\0'; ptr ++; position ++;
        }
        else
        {
            argv[argc] = ptr;
            argc ++;
            while ((*ptr != ' ' && *ptr != '\t') && position < length)
            {
                ptr ++; position ++;
            }
            if (position >= length) break;
        }
    }

    return argc;
}

static int USH_CMD_Exec_Cmd(uint8_t *cmd, uint32_t length, int *retp)
{
    int argc;
    uint32_t cmd0_size = 0;
    USH_Syscall_t* cmd_func;
    uint8_t *argv[USH_CFG_ARG_MAX];

    USH_ASSERT(cmd, "cmd not NULL");
    USH_ASSERT(retp, "retp not NULL");

    /* find the size of first command */
    while ((cmd[cmd0_size] != ' ' && cmd[cmd0_size] != '\t') && cmd0_size < length)
        cmd0_size ++;
    if (cmd0_size == 0)
        return USH_ERROR_FAILED;

    cmd_func = USH_CMD_FindCommand(cmd, cmd0_size);
    if (cmd_func == NULL)
        return USH_ERROR_FAILED;

    /* split arguments */
    ush_memset(argv, 0, sizeof(argv));
    argc = USH_CMD_SplitArgs(cmd, length, argv);
    if (argc == 0)
        return USH_ERROR_FAILED;

    /* exec this command */
    *retp = cmd_func->func(argc, (char**)argv);
    return USH_ERROR_OK;
}

static void USH_CMD_AutoCompleteHandler(uint8_t *prefix)
{
    SList_t *curNode;
    USH_Syscall_t *cmd;
    int length, min_length;
    const uint8_t *name_ptr;

    min_length = 0;
    name_ptr = NULL;

    /* Empty tab, list all commands */
    if (*prefix == '\0')
    {
        USH_CMD_Buildin_help(0, NULL);
        return;
    }

    /* Checks in internal command */
    slist_for_each(curNode, &gCmdList)
    {
        cmd = (USH_Syscall_t*) curNode;
        if(ush_strncmp(prefix, (const uint8_t*)cmd->name, ush_strlen(prefix)) == 0)
        {
            if (min_length == 0)
            {
                /* set name_ptr */
                name_ptr = (uint8_t*)cmd->name;
                /* set initial length */
                min_length = ush_strlen(name_ptr);
            }

            length = ush_str_common(name_ptr, (uint8_t*)cmd->name);
            if (length < min_length)
                min_length = length;

            /* Show possible matches */
            USH_Printf("%s\r\n", cmd->name);
        }
    }

    /* Auto complete string */
    if (name_ptr != NULL)
    {
        ush_strncpy(prefix, name_ptr, min_length);
    }

    return ;
}

/*****************************************************************************
 * PUBLIC FUNCTIONS
 * ***************************************************************************/
int USH_CMD_RegisterBuildinCommands()
{
    int i;
    for(i = 0; i < sizeof(gSystemBuildinCmds) / sizeof(gSystemBuildinCmds[0]); i++)
    {
        USH_RegisterCommand(&gSystemBuildinCmds[i]);
    }
    return USH_ERROR_OK;
}

int USH_RegisterCommand(USH_Syscall_t* cmd)
{
    if(cmd == NULL)
    {
        USH_Printf("\r\n[USH] ERROR: New CMD is NULL.");
        return USH_ERROR_FAILED;
    }

    if(USH_CMD_FindCommand((uint8_t*)cmd->name, ush_strlen((uint8_t*)cmd->name)) != NULL)
    {
        USH_Printf("\r\n[USH] ERROR: New CMD \'%s\' existed.", cmd->name);
        return USH_ERROR_FAILED;
    }

    SList_insert(&gCmdList, (SList_t*)cmd);
    return USH_ERROR_OK;
}

int USH_UnRegisterCommand(USH_Syscall_t* cmd)
{
    if(cmd == NULL)
    {
        USH_Printf("\r\nERROR: CMD to remove is NULL");
        return USH_ERROR_FAILED;
    }

    SList_remove(&gCmdList, &cmd->cmdNode);
    return USH_ERROR_OK;
}

int USH_UnRegisterAllCommand(void)
{
    // Empty all cmd in the list
    SList_empty(&gCmdList);

    // Add system cmd to list again
    USH_CMD_RegisterBuildinCommands();
    return USH_ERROR_OK;
}

USH_Syscall_t* USH_CMD_FindCommand(const uint8_t* strCmd, uint32_t size)
{
    SList_t *curNode;
    USH_Syscall_t *cmd;

    if(strCmd == NULL || ush_strnlen(strCmd, USH_CFG_CMD_SIZE) == 0)
    {
        return NULL;
    }

    slist_for_each(curNode, &gCmdList)
    {
        cmd = (USH_Syscall_t*) curNode;
        if(ush_strncmp(strCmd, (const uint8_t*)cmd->name, size) == 0 && cmd->name[size] == '\0')
        {
            return cmd;
        }
    }
    return NULL;
}

int USH_SetPrompt(const char *prompt)
{
    ush_memset(gCustomPrompt.strCustomPrompt, 0, sizeof(gCustomPrompt.strCustomPrompt));
    ush_strncpy(gCustomPrompt.strCustomPrompt, (const uint8_t*)prompt, USH_CFG_PROMPT_MAX_SIZE);
    gCustomPrompt.isUseCustomPrompt = USH_TRUE;
    return USH_ERROR_OK;
}

const char* USH_GetPrompt()
{
#define _USH_PROMPT "ush> "
    static uint8_t ush_prompt[USH_CFG_PROMPT_MAX_SIZE + 1] = {0};
    if(gCustomPrompt.isUseCustomPrompt) {
        ush_strncpy(ush_prompt, gCustomPrompt.strCustomPrompt, USH_CFG_PROMPT_MAX_SIZE);
        return (const char*)ush_prompt;
    }
    else {
        // ush_strcpy(ush_prompt, (const uint8_t*)_USH_PROMPT);
        // ush_strcat(ush_prompt, (const uint8_t*)"> ");
        // return (const char*)ush_prompt;
        return _USH_PROMPT;
    }
}

void USH_CMD_AutoComplete(uint8_t *prefix)
{
    USH_Printf("\r\n");
    USH_CMD_AutoCompleteHandler(prefix);
    USH_Printf("\r\n%s%s", USH_GetPrompt(), prefix);
}

int USH_CMD_Exec(uint8_t* cmd, uint32_t length)
{
    int cmd_ret;

    /* strim the beginning of command */
    while (*cmd  == ' ' || *cmd == '\t')
    {
        cmd++;
        length--;
    }

    if (length == 0)
        return 0;
    
    if (USH_CMD_Exec_Cmd(cmd, length, &cmd_ret) == 0)
    {
        return cmd_ret;
    }

    /* truncate the cmd at the first space. */
    {
        uint8_t *tcmd;
        tcmd = cmd;
        while (*tcmd != ' ' && *tcmd != '\0')
        {
            tcmd++;
        }
        *tcmd = '\0';
    }
    USH_Printf("%s: command not found.\r\n", cmd);
    return -1;
}
