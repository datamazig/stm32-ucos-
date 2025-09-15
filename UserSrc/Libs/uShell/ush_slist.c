/*****************************************************************************
 ** File:
 **   $Id: ush_slist.c 1.0 2020/12/08 14:56:35EST thanhnt Exp  $
 **
 **  This software was created by VHT MbedTeam and may be used, distributed
 **  and modified only pursuant to the terms of that agreement.
 **
 ** Purpose: 
 **     This file contains the Single List functions implement.
 **
 ** References:
 **   
 ** Notes:
 **
 **   $Log: ush_slist.c  $
 **   Revision 1.0 2020/12/08 14:56:35EST thanhnt 
 **   Implement the lib.
 *****************************************************************************/
#include "ush_slist.h"

void SList_init(SList_t *l)
{
    l->next = NULL;
}

void SList_append(SList_t *l, SList_t *n)
{
    SList_t *node;

    node = l;
    while (node->next) node = node->next;

    /* append the node to the tail */
    node->next = n;
    n->next = NULL;
}

void SList_insert(SList_t *l, SList_t *n)
{
    n->next = l->next;
    l->next = n;
}

unsigned int SList_len(const SList_t *l)
{
    unsigned int len = 0;
    const SList_t *list = l->next;
    while (list != NULL)
    {
        list = list->next;
        len ++;
    }

    return len;
}

SList_t *SList_remove(SList_t *l, SList_t *n)
{
    /* remove slist head */
    SList_t *node = l;
    while (node->next && node->next != n) node = node->next;

    /* remove node */
    if (node->next != (SList_t *)0) node->next = node->next->next;

    return l;
}

SList_t *SList_first(SList_t *l)
{
    return l->next;
}

SList_t *SList_tail(SList_t *l)
{
    while (l->next) l = l->next;

    return l;
}

SList_t *SList_next(SList_t *n)
{
    return n->next;
}

int SList_isempty(SList_t *l)
{
    return l->next == NULL;
}

void SList_empty(SList_t *l)
{
    SList_t *cur = l;
    SList_t *next;
    // Unlink all nodes in the list
    while(cur != NULL)
    {
        next = cur->next;
        cur->next = NULL;
        cur = next;
    }
}
