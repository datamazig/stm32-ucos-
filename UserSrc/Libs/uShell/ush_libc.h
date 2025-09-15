/*****************************************************************************
 ** File:
 **   $Id: ush_libc.h 1.0 2020/12/08 14:56:35EST thanhnt Exp  $
 **
 **  This software was created by VHT MbedTeam and may be used, distributed
 **  and modified only pursuant to the terms of that agreement.
 **
 ** Purpose: 
 **     This file contains the custom LibC functions prototype.
 **
 ** References:
 **   
 ** Notes:
 **
 **   $Log: ush_libc.h  $
 **   Revision 1.0 2020/12/08 14:56:35EST thanhnt 
 **   Implement the lib.
 *****************************************************************************/
#ifndef __USH_LIBC_H__
#define __USH_LIBC_H__
#include <stdint.h>

int32_t  ush_strncmp(const uint8_t *cs, const uint8_t *ct, uint32_t count);
int32_t  ush_strcmp(const uint8_t *cs, const uint8_t *ct);
int32_t  ush_strnlen(const uint8_t *s, uint32_t maxlen);
int32_t  ush_strlen(const uint8_t *s);
uint8_t *ush_strncpy(uint8_t *dst, const uint8_t *src, uint32_t n);
uint8_t *ush_strcpy(uint8_t *dest, const uint8_t *src);
uint8_t *ush_strcat(uint8_t * dest, const uint8_t * src);
uint8_t *ush_strncat(uint8_t *dest, const uint8_t *src, uint32_t count);
void    *ush_memmove(void *dest, const void *src, uint32_t n);
void    *ush_memset(void *s, int c, uint32_t count);
void    *ush_memcpy(void *dst, const void *src, uint32_t count);
int32_t  ush_memcmp(const void *cs, const void *ct, uint32_t count);
long     ush_strtol(const char *str, char **endptr, int base);
long long ush_strtoll(const char *cp,char **endp,unsigned int base);

#endif /* __USH_LIBC_H__ */
