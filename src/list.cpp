/*
 * Functions for dealing with linked lists of goodies
 *
 * @(#)list.c	4.12 (Berkeley) 02/05/99
 *
 * Rogue: Exploring the Dungeons of Doom
 * Copyright (C) 1980-1983, 1985, 1999 Michael Toy, Ken Arnold and Glenn Wichman
 * All rights reserved.
 *
 * See the file LICENSE.TXT for full copyright and licensing information.
 */

#include <stdlib.h>
#include <curses.h>
#include "rogue.h"

#ifdef MASTER
int total = 0;			/* total dynamic memory bytes */
#endif

/*
 * detach:
 *	takes an item out of whatever linked list it might be in
 */

void
detach(THING *&list, THING *item)
{
    if (list == item)
	list = next(item);
    if (prev(item) != nullptr)
	item->l_prev->l_next = next(item);
    if (next(item) != nullptr)
	item->l_next->l_prev = prev(item);
    item->l_next = nullptr;
    item->l_prev = nullptr;
}

/*
 * attach:
 *	add an item to the head of a list
 */

void
attach(THING *&list, THING *item)
{
    item->l_prev = nullptr;
    item->l_next = list;
    if (list != nullptr)
	list->l_prev = item;
    list = item;
}

/*
 * free_list:
 *	Throw the whole blamed thing away
 */

void
free_list(THING *&ptr)
{
    while (ptr != nullptr)
    {
	THING *item = ptr;
	ptr = next(item);
	discard(item);
    }
}

/*
 * discard:
 *	Free up an item
 */

void
discard(THING *item)
{
    if (item == nullptr)
	return;
#ifdef MASTER
    total--;
#endif
    delete item;
}

/*
 * new_item
 *	Get a new, zero-initialised item
 */
THING *
new_item()
{
    THING *item = new THING();	/* throws std::bad_alloc on failure */
#ifdef MASTER
    total++;
#endif
    return item;
}
