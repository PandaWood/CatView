#ifndef _CATFIRE_H
#define _CATFIRE_H

//////////////////////////////////////////////////////////////
// File: 	CatFiRe.h (Catalogue Find and Replace header file)
// Program:	CatFiRe (FiRePlace)
// Purpose: Multiple word search-and-replace program
// 			designed to be spawned from "CatView"
// Author:  Peter van der Woude
//////////////////////////////////////////////////////////////
#include <classlib\assoc.h>
#include <classlib\dict.h>
#include <cstring.h>
#include <fstream.h>

extern "C" int CatFiRe_Main(char *, char *);

// hash class library requires class with HashValue() function so derive new
// string class and add
class hvString : public string {
public:
	hvString() : string() {}
	hvString(const char *str) : string(str) {}
	unsigned int HashValue() const { return hash(); }
};

typedef TDDAssociation<hvString, hvString> strAssoc;
typedef TDictionary<strAssoc> dicAssoc;

class CatFiRe {
private:
	char Ch;
	char Word[256];
	string DicFilename;
	long FileSize;

	strAssoc *ptrSA;
	dicAssoc dictionary;
	ifstream oldCatFile;
	ofstream newCatFile;
	void OpenFiles(string, string);

public:
	class FileOpenError {
	public:
		string Filename;
		FileOpenError(string filename) { Filename = filename; }
	};
	CatFiRe();
	void CreateDictionary(string);
	void FindReplace(string, string);
};

#endif
