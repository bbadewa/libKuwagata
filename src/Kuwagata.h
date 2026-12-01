#ifndef LIB_KUWAGATA_MAIN
#define LIB_KUWAGATA_MAIN

#if defined(_WIN32) || defined(_WIN64)
    #ifndef LIB_KUWAGATA_EXPORTS
        #define LIB_KUWAGATA __declspec(dllexport)
    #else 
        #define LIB_KUWAGATA __declspec(dllimport)
    #endif
#else
    #define LIB_KUWAGATA __attribute__((visibility("default")))
#endif

#include<string>
#include<vector>
#include"UserException.h"

namespace libKuwagata {
	class Kuwagata {
	public:
		LIB_KUWAGATA static void Initialize(std::string OSISpath);
		LIB_KUWAGATA static void ChangeOSISPath(std::string newOSISPath);
		LIB_KUWAGATA static void StartNewRequest(std::string Verse);
		LIB_KUWAGATA static std::string GetCurrentVersion();
		LIB_KUWAGATA static std::vector<UserException> GetRaisedExceptions();
		LIB_KUWAGATA static std::vector<std::string> GetVerses();
		LIB_KUWAGATA static std::vector<std::string> GetReferences();
		LIB_KUWAGATA static std::vector<int> GetVerseIDs();
		LIB_KUWAGATA static void Release();
	};
}

#endif