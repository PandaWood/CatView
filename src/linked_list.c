#include "cathead.h"
#include <stdlib.h>
#include <string.h>
#include <conio.h>

static Record *Head = NULL, *Tail = NULL;
static long LIST_ELEMENTS = 0L;
BOOL Out_Of_Memory = FALSE;

BOOL Add_ToLList(char *newrecord, Catalog *catalog) {
	Record *newlink;

	if ((newlink = (Record *) malloc(sizeof(Record))) == NULL) {
		Delete_Link(LIST_ELEMENTS);              /* delete previous link to free additional memory */
		Out_Of_Memory = TRUE;
		return (OUT_OF_MEMORY);
	}
	if ((newlink->szRecord = (char *) malloc(strlen(newrecord) + 1)) == NULL) {
		free(newlink);
		Delete_Link(LIST_ELEMENTS);
		Out_Of_Memory = TRUE;
		return (OUT_OF_MEMORY);
	}

	strcpy(newlink->szRecord, newrecord);
	newlink->szOwner = catalog->szName;

	if (!Head)                         /* if no records, initialise list with new record */
		Head = newlink;
	else
		Tail->next = newlink;         /* point 'next' pointer of last record to new record */

	newlink->next = NULL;
	Tail = newlink;               /* add new record to the end of the list */
	newlink->lNumber = ++LIST_ELEMENTS;   /* increment link count */

	textbackground(LIGHTGRAY);
	gotoxy(74, 25);
	cprintf("%ld", LIST_ELEMENTS);
	textbackground(BLACK);

	return (SUCCESS);
}


Record *Find_Record(long recnum) {
	Record *link = Head;

	while (link)                       /* until end of list */
	{
		if (link->lNumber == recnum)   /* check for equality */
			return (link);
		else
			link = link->next;         /* point to next record on list */
	}
	return (NULL);                     /* NULL return value indicates not found */
}


void Delete_Link(long recnum) {
	Record *rec = Find_Record(recnum);
	Record *before = Find_Record(recnum - 1);
	Record *after = Find_Record(recnum + 1);

	if (before && after)
		before->next = after;
	else if (before && !after)
		before->next = NULL;
	else if (!before && after)
		Head = after;
	else
		return;

	if (rec) {
		if (rec->szRecord)              /* free structure element if exists */
		{
			free(rec->szRecord);
			rec->szRecord = NULL;
		}
		free(rec);                     /* free structure */
		LIST_ELEMENTS--;
	}

	while (after)                       /* renumber remaining records */
	{
		after->lNumber = recnum++;
		after = after->next;
	}
}


void Delete_LList() {
	Record *current = Head;
	Record *behind;

	while (current)                       /* delete/free all links */
	{
		behind = current;                /* 'stepping stone' deletion */
		current = current->next;         /* step on stone(link), delete one behind... */
		if (behind->szRecord)
			free(behind->szRecord);
		free(behind);
	}

	Head = NULL;
	Tail = NULL;
	LIST_ELEMENTS = 0L;
}
