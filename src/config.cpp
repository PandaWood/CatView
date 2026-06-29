// config.cpp
//  class to encapsulate reading and retrieving of configuration information

#include "config.h"
#include "config_w.h"
#include <fstream.h>

// --------------------------------------------------------
static char *szConfigFilename = "catview.cfg";

// text in config file to recognise when parsing
// NOTE: keep the length of these strings to CONF_MAX_ID_LEN
static char *szConfigIdentifier[] = {"CATALOG_DIR",
                                     "SAVE_DIR",
                                     "USER_NAME",
                                     "CONFIRM_QUIT",
                                     "FINDREPLACE",
                                     "REPLACE_NONANGLO"};

// default values
static char *szConfigDefaultValue[] = {".\\",
                                       ".\\quotes",
                                       "CatView User",
                                       "NO",
                                       "NO",
                                       "YES"};
// --------------------------------------------------------

CatConfig::CatConfig() {
	char szLine[CONF_MAX_LINE_LEN];

	setDefaultValues();

	ifstream fileConfig(szConfigFilename);
	if (fileConfig) {
		// collect text lines into string array for parsing
		for (short x = 0; fileConfig && x < E_MAX_CONF_LINES; x++) {
			fileConfig.getline(szLine, CONF_MAX_LINE_LEN);
			m_sLines[x] = string(szLine);
		}

		parseConfig();
	}
}

void CatConfig::parseConfig() {
	int nValueStartPos = 0, nValueEndPos = 0, nLine = 0;
	short nConfigID = 0;

	try {
		for (nLine = 0; nConfigID < E_MAX_ITEMS && nLine < E_MAX_CONF_LINES; nLine++) {
			// locate config identifer specified (by default) inside square brackets []
			if (m_sLines[nLine].contains(szConfigIdentifier[nConfigID])) {
				// find "
				if ((nValueStartPos = m_sLines[nLine].find('\"')) > 0) {
					// find the ending quote "
					if ((nValueEndPos = m_sLines[nLine].find('\"', nValueStartPos + 1)) > 0)
						;
					{
						// remove remainder of string either side of config value.
						// since this can cater for multiple tabs and spaces either side
						// the config file value being inside quotes is preferrable
						m_sLines[nLine] = m_sLines[nLine].remove(nValueEndPos);
						m_sLines[nLine] = m_sLines[nLine].remove(0, nValueStartPos);
						nValueStartPos = 0;
					}
				} else
					// " not found, look for '='
					if ((nValueStartPos = m_sLines[nLine].find('=')) < 0)
						// not found either, this must be a comment line - ignore it
						continue;

				string sConfigItem = m_sLines[nLine].substr(nValueStartPos + 1);

				// strip spaces, tabs and quotes from both sides of value
				sConfigItem = sConfigItem.strip(string::Both, '\t');
				sConfigItem = sConfigItem.strip(string::Both, ' ');
				sConfigItem = sConfigItem.strip(string::Both, '\"');

				// add string to internal config value array
				setConfigItem((eConfigItem)nConfigID++, sConfigItem);
			}
		}
	} catch (string::outofrange &e) {
	} // we're not too concerned about this, obviously finished reading lines
}

void CatConfig::getConfigItem(eConfigItem item, char *szItem) {
	if (szItem) {
		strcpy(szItem, m_sConfigItem[item].c_str());
	}
}

int CatConfig::getConfigItem(eConfigItem item) {
	return m_sConfigItem[item].contains('Y');
}

void CatConfig::setConfigItem(eConfigItem item, string sItem) {
	m_sConfigItem[item] = sItem;
}

void CatConfig::setDefaultValues() {
	for (short x = 0; x < E_MAX_ITEMS; x++) {
		setConfigItem((eConfigItem)x, string(szConfigDefaultValue[x]));
	}
}
