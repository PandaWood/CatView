#ifndef _CATVIEW_H_
#define _CATVIEW_H_

#include <dir.h>
#include <io.h>

/* NB: CatView must be compiled with the option 'all chars unsigned'
 *     It also relies on libraries from Borland C++ (for colours etc.)
 */

#define VERSION 3.2
#define VERSION_PRECISION 1
#define MAX_REC_LENGTH 410

typedef int BOOL;

struct User {
	char text[23]; /* array element 0 not used                  */
	int length;    /* (element 4 used as end-of-array indicator)*/
};

typedef struct
{
	char szName[MAXFILE + MAXEXT];
	char szNameOnly[MAXFILE];
	long lRecords;
	long lMatches;
	int nLines;
	BOOL bInSuper;
	BOOL bSuperSearch;
	BOOL bIncompatible;
	long lSize;
	struct ftime Date;
} Catalog;

typedef struct LL_Record {
	long lNumber;
	char *szRecord;
	char *szOwner;
	struct LL_Record *next;
} Record;

#define CAT_MAX 40

#define NOT_CATFIRED 0
#define IS_CATFIRED 1
#define ENDLINE 3

#define CS_CONTINUE 1
#define CS_END_SEARCH 2
#define CS_NEXT_RECORD 3

#define QUIT 0
#define STOP 0

#define P_NO_PRINT_RESULTS 0
#define P_PRINT_RESULTS 1

#define P_OPT_PRINTER 1
#define P_OPT_FILE 2
#define P_OPT_FILE_APPEND 3
#define P_OPT_MANIPULATE_PRICES 4

#define PRN_condensed_on 15
#define PRN_condensed_off 18
#define PRN_italic_on 27, 52
#define PRN_italic_off 27, 53

#define MP_CHANGE_DONE 1
#define MP_CHANGE_QUIT -1

#define USER_CLEAR_KEYWORDS 1
#define USER_NEW_CAT 2
#define USER_DO_SEARCH 3
// the options below can be returned from the function Choose_Catalog
// this function returns a catalog selection number (0-40). Any alterior messages
// must therefore be negative to distinguish them from a valid selection
#define USER_EXIT -1
#define USER_SELECT_CATALOG -2

#define VALID 1
#define INVALID 0

#define SUPER_LINES 5
#define OUT_OF_MEMORY 0
#define SUCCESS 1
#define FALSE 0
#define TRUE 1

void display_message(char *, int);
void file_not_found(char *);
void Catalog_Incompatible(char *);
void Draw_Screen(Catalog *);
int Get_Keywords(void);
char Process_Input(int);
int Search_Catalog(Catalog **, int);
void PrePrint_Record(Catalog *, Catalog *, int);
void Draw_ResultsScreen(int, int);
void kbwait(void);
void Get_FileInfo(Catalog **);
int Choose_Catalog(void);
int Browse_Results(Catalog *);
void Display_Records(int, Catalog *);
void StatusBar(char *, int, int);
void Update_ProgressBar(long, long);
void Get_PrintOption(Catalog *);
void Sort_Catalogs(Catalog **, int);
void initialise(Catalog **);
int Manipulate_Prices(void);
int Get_PriceData(float *, float *, float *);
int Printer_Ready(void);
int DisplayMenuEx(int, int, int, char **, int, char *, int *, int, int);
void CleanUp(Catalog **);
void CatFiRe_Catalog(char *, char *);
void OutOfMemory(void);
void InputError(void);
void Print_NoMatches(Catalog *);
int Print_StatusMessage(int, Catalog *);
void Print_ScreenInfo(Catalog *, int, int);
void Draw_MenuScreen(void);
void Draw_SearchScreen(void);
void Draw_SuperScreen(char *, int);
void Rename_csvFiles(void);
void Prepare_Menu_1(Catalog **);
void Prepare_Menu_2(Catalog **);
void Detect_CatalogFiles(Catalog **);
int Detect_CatFiRed(char *);
void Write_Record(char *, int);
void Display_PriceChangeBox(void);
void Results_to_Printer(void);
void Results_to_File(Catalog *, int);
void Print_PageHeader(int *);
void Display_toFileScreen(char *, int);
void Initialise_Search(Catalog *, char[][256]);
BOOL Add_ToLList(char *, Catalog *);
void Delete_LList(void);
void Delete_Link(long);
Record *Find_Record(long);
void Display_Page(int, Catalog *);
void getkbhit(void);
BOOL Confirm_Quit(void);
void message_NoCatalogs(void);

#endif
