// wrapper functions for access to config class functionality

#include "config.h"
#include "config_w.h"

static CatConfig *config_obj = 0;


void config_Init() {
	if (!config_obj) {
		config_obj = new CatConfig();
	}
}

void config_getCatalogDir(char *szCatalogDir) {
	if (config_obj && szCatalogDir) {
		config_obj->getConfigItem(CatConfig::E_CATALOG_DIR, szCatalogDir);
	}
}

void config_getSaveDir(char *szSaveDir) {
	if (config_obj && szSaveDir) {
		config_obj->getConfigItem(CatConfig::E_SAVE_DIR, szSaveDir);
	}
}

void config_getUserName(char *szUserName) {
	if (config_obj && szUserName) {
		config_obj->getConfigItem(CatConfig::E_USER_NAME, szUserName);
		// limit text (chop off) if too large
		szUserName[CONFIG_MAX_USERNAME] = '\0';
	}
}

BOOL config_getConfirmQuit(void) {
	return (config_obj && config_obj->getConfigItem(CatConfig::E_CONFIRM_QUIT)) ?
				 TRUE : FALSE;
}

BOOL config_getDoFindReplace(void) {
	return (config_obj && config_obj->getConfigItem(CatConfig::E_FINDREPLACE)) ?
				 TRUE : FALSE;
}

BOOL config_getReplaceNonAnglo(void) {
	return (config_obj && config_obj->getConfigItem(CatConfig::E_REPLACE_NONANGLO)) ?
				 TRUE : FALSE;
}

void config_Destroy() {
	delete config_obj;
	config_obj = 0;
}
