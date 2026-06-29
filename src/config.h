// class to encapsulate reading of configuration file for CatView
// author: Peter van der Woude
// date  : 15/Oct/1999

#ifndef _CONFIG_H
#define _CONFIG_H

#include <cstring.h>

class CatConfig {
public:
	enum eConfigItem { E_CATALOG_DIR,
		                 E_SAVE_DIR,
		                 E_USER_NAME,
		                 E_CONFIRM_QUIT,
		                 E_FINDREPLACE,
		                 E_REPLACE_NONANGLO,

		                 E_MAX_ITEMS,
		                 E_MAX_CONF_LINES = E_MAX_ITEMS * 5 };

	// 5 lines permitted per config line/item to allow for comments

	CatConfig();
	void getConfigItem(eConfigItem, char *);
	int getConfigItem(eConfigItem);

private:
	void parseConfig();
	void setConfigItem(eConfigItem, string);
	void setDefaultValues();

	string m_sLines[E_MAX_CONF_LINES];
	string m_sConfigItem[E_MAX_ITEMS];
};

#endif
