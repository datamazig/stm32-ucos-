/*****************************************************************************
 ** File:
 **   $Id: ush_cmd.h 1.0 2020/12/08 14:56:35EST thanhnt Exp  $
 **
 **  This software was created by VHT MbedTeam and may be used, distributed
 **  and modified only pursuant to the terms of that agreement.
 **
 ** Purpose: 
 **     This file contains the Command management functions prototype.
 **
 ** References:
 **   
 ** Notes:
 **
 **   $Log: ush_cmd.h  $
 **   Revision 1.0 2020/12/08 14:56:35EST thanhnt 
 **   Implement the lib.
 *****************************************************************************/
#ifndef __USH_CMD_H__
#define __USH_CMD_H__
#include "ush.h"

int            USH_CMD_RegisterBuildinCommands(void);
USH_Syscall_t* USH_CMD_FindCommand(const uint8_t* strCmd, uint32_t size);
void           USH_CMD_AutoComplete(uint8_t *prefix);
int            USH_CMD_Exec(uint8_t* cmd, uint32_t length);

#endif /* __USH_CMD_H__ */
