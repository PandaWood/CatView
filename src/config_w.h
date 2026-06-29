// config_w.h
// declarations for wrapper functions to config class
// this allows calls to be made from 'straight' C files

#include "catview.h"
#include <dir.h>

#ifndef _CONFIG_W_H
#define _CONFIG_W_H

// maximum length for the identifier in brackets in the config file
#define CONF_MAX_ID_LEN 20

// maximum array necessary for copying config variables (strings) into
#define CONFIG_MAX_LEN MAXPATH + CONF_MAX_ID_LEN + MAXFILE + MAXEXT
// although the characters after MAXPATH can't be used for a path they may still
// be written to before this is known - so length adjusted accordingly

// maximum for length of line in configuration file
#define CONF_MAX_LINE_LEN MAXPATH + CONF_MAX_ID_LEN

// formatting the user name in boxes etc. could be a problem so limit length
#define CONFIG_MAX_USERNAME 40

#ifdef __cplusplus
extern "C" {
#endif
void config_Init(void);
void config_Destroy(void);
void config_getCatalogDir(char *);
void config_getSaveDir(char *);
void config_getUserName(char *);
BOOL config_getConfirmQuit(void);
BOOL config_getDoFindReplace(void);
BOOL config_getReplaceNonAnglo(void);
#ifdef __cplusplus
}
#endif

#endif // _CONFIG_W_H
