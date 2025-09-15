/*****************************************************************************
 ** File:
 **   $Id: ush.h 1.0 2020/12/08 14:56:35EST thanhnt Exp  $
 **
 **  This software was created by VHT MbedTeam and may be used, distributed
 **  and modified only pursuant to the terms of that agreement.
 **
 ** Purpose: 
 **     This file contains the uShell public API.
 **
 ** References:
 **   
 ** Notes:
 **
 **   $Log: ush.h  $
 **   Revision 1.0 2020/12/08 14:56:35EST thanhnt 
 **   Implement the program.
 *****************************************************************************/
#ifndef __USH_H__
#define __USH_H__
#include <stdint.h>
#include "ush_slist.h"

/* uSH - version information */
#define USH_VERSION                      1L              /**< major version number */
#define USH_SUBVERSION                   0L              /**< minor version number */
#define USH_REVISION                     0L              /**< revise version number */

/* uSH - version */
#define USH_LIBVERSION                   ((USH_VERSION * 10000) + \
                                         (USH_SUBVERSION * 100) + USH_REVISION)
#define USH_BUILDDATE                    (__DATE__)

/* uSH - Configuration */
#define USH_CFG_THREAD_NAME              "ush"
#define USH_CFG_CMD_SIZE                 120
#define USH_CFG_ARG_MAX                  10
#define USH_CFG_PRINT_BUF_SIZE           120
#define USH_CFG_PROMPT_MAX_SIZE          32

// #define USH_USING_AUTH
#define USH_USING_HISTORY
#define USH_USING_ASSERT

#ifdef USH_USING_AUTH
    #define USH_AUTH_PASSWD_MIN          6
    #define USH_AUTH_PASSWD_MAX          64
    #define USH_AUTH_DEFAULT_PASSWD      "ushpasswd"
#endif
#ifdef USH_USING_HISTORY
    #define USH_CFG_HISTORY_LINES        10
#endif

/* uSH - Return value */
#define USH_ERROR_OK                     0              /**< No error           */
#define USH_ERROR_FAILED                 1              /**< Error              */
#define USH_TRUE                         1
#define USH_FALSE                        0

#ifdef USH_USING_ASSERT
/* Macro to convert a number to a string. */
#define USH_TOSTRING(x) _USH_TOSTRING(x)
/* A helper macro used by \ref USH_TOSTRING. */
#define _USH_TOSTRING(x) #x
#define USH_ASSERT_NONVOID(f, ret)                                                                    \
    do                                                                                                \
    {                                                                                                 \
        if (!(f))                                                                                     \
        {                                                                                             \
            USH_Printf("\r\nASSERT failed (" __FILE__ ":" USH_TOSTRING(__LINE__) "). Expected: " #f); \
            return ret;                                                                               \
        }                                                                                             \
    } while (0)
#define USH_ASSERT_VOID(f)                                                                            \
    do                                                                                                \
    {                                                                                                 \
        if (!(f))                                                                                     \
        {                                                                                             \
            USH_Printf("\r\nASSERT failed (" __FILE__ ":" USH_TOSTRING(__LINE__) "). Expected: " #f); \
            return;                                                                                   \
        }                                                                                             \
    } while (0)
#define USH_ASSERT(f, desc)                                                                              \
    do                                                                                                   \
    {                                                                                                    \
        if (!(f))                                                                                        \
        {                                                                                                \
            USH_Printf("\r\nASSERT failed (" __FILE__ ":" USH_TOSTRING(__LINE__) "). Expected: " #desc); \
        }                                                                                                \
    } while (0)
#else
#define USH_ASSERT_NONVOID(f, ret) \
    do                             \
    {                              \
        if (!(f))                  \
        {                          \
            return ret;            \
        }                          \
    } while (0)
#define USH_ASSERT_VOID(f) \
    do                     \
    {                      \
        if (!(f))          \
        {                  \
            return;        \
        }                  \
    } while (0)
#define USH_ASSERT(f, desc) \
    (void)0
#endif

typedef int (*USH_SyscallFunc_t)(int argc, char **argv);
typedef void (*USH_PrintMsgFunc_t)(uint8_t* str, uint32_t size);
typedef int (*USH_GetCharFunc_t)(void);

typedef struct {
    SList_t                    cmdNode;            /**< Mark the command as a node in command list */
    const char*                name;               /**< Command name for call in the console       */
    const char*                desc;               /**< Short description for the command          */
    USH_SyscallFunc_t          func;               /**< Execute function for the command           */
} USH_Syscall_t;

/*****************************************************************************
 * PUBLIC FUNCTION PROTOTYPE
 * ***************************************************************************/
int         USH_RegisterCommand(USH_Syscall_t* cmd);
int         USH_UnRegisterCommand(USH_Syscall_t* cmd);
int         USH_UnRegisterAllCommand(void);
int         USH_RegisterIO_Printf(USH_PrintMsgFunc_t outFcn);
int         USH_RegisterIO_Getchar(USH_GetCharFunc_t inFcn);
int         USH_SetPrompt(const char *prompt);
const char* USH_GetPrompt(void);
void        USH_Printf(const char *format, ...);
int         USH_Getchar(void);
void        USH_Thread_Entry(void *params);

#ifdef USH_USING_AUTH
    int     USH_SetPassword(const char* passwd);
#else
    #define USH_SetPassword(x)
#endif

#endif /* __USH_H__ */
