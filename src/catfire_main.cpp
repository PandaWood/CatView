/////////////////////////////////////////////////////
// File: 	CatFiRe_Main.cpp (Catalogue Find and Replace)
// Program:	CatFiRe (FiRePlace)
// Purpose: Multiple word search-and-replace program
// 			designed to be spawned from "CatView"
// Author:  Peter van der Woude
/////////////////////////////////////////////////////
#include "CatFiRe.h"
#include <cstring.h>
#include <iostream.h>
#include <stdio.h>

const char *CLOSING_MESSAGE = "\n\tMultiple Find-and-Replace utility by Peter van der Woude";
// an appropriate global variable

int CatFiRe_Main(char *szCatalogPath, char *szCatalogName) // catalog = filename (one only) to be CatFiRed
{
	CatFiRe catfire;                     // create catfire object
	hvString::set_case_sensitive(false); // remove case sensitivity

	try {
		catfire.CreateDictionary(string(szCatalogName)); // create 'find & replace' dictionary
		catfire.FindReplace(string(szCatalogPath), string(szCatalogName));

		remove(szCatalogPath);                // delete old file
		rename("CatFiRe.tmp", szCatalogPath); // rename newly created file with old filename
		cout << CLOSING_MESSAGE;
		return (1);
	}

	catch (CatFiRe::FileOpenError error) {
		cout << "\n\tThe file '" << error.Filename << "' is invalid or not in CatView directory.\n\n";
		if (error.Filename[0] == 0)
			cout << "- no filename specified.";
		cout << CLOSING_MESSAGE;
		return (0);
	}
}
