#include "Kuwagata.h"
#include"BibleIndexes.h"
#include"OSISReader.h"

namespace libKuwagata {
	std::vector<String> verses;
	std::vector<String> plainVerseReferences;
	std::vector<int> verseIds;
	OSISReader* reader;

	/*
	Initializes the library.
	@param OSISpath the path to the current verses.json that the
	library should read.
	*/
	LIB_KUWAGATA void Kuwagata::Initialize(std::string OSISpath){
		reader = new OSISReader(OSISpath);
	}

	/*
	Releases all dynamically allocated memory held by the library.
	De-initializes the current OSISReader. 
	*/
	LIB_KUWAGATA void Kuwagata::Release()
	{
		delete reader;
	}

	/*
	* Gets the current vector of UserExceptions.
	* @return the vector of UserExceptions held by the current OSISReader.
	*/
	LIB_KUWAGATA std::vector<UserException> Kuwagata::GetRaisedExceptions()
	{
		return reader->getRaisedExceptions();
	}

	/*
	Changes the OSIS path.
	@param newOSISPath the path to the new verses.json that the
	library should read.
	*/
	LIB_KUWAGATA void Kuwagata::ChangeOSISPath(std::string newOSISPath){
		reader->ChangeOSISPath(newOSISPath);
	}

	/*
	Starts a new verse request. 
	@param Verse the reference to retrieve.
	*/
	LIB_KUWAGATA void Kuwagata::StartNewRequest(std::string Verse){


		verseIds = reader->GetReferencesFromString(Verse, false);
		verses = reader->GetVersesFromReferences(verseIds);

		plainVerseReferences = reader->BatchDecodeAllReferences(verseIds);
	}

	/*
	Returns the OSISReader.
	*/
	LIB_KUWAGATA std::string Kuwagata::GetCurrentVersion()
	{
		return reader->getVersion();
	}

	/*
	Returns a pointer to the verses retrieved by this library.
	*/
	LIB_KUWAGATA std::vector<String> Kuwagata::GetVerses()
	{
		return verses;
	}

	/*
	Returns a copy of the references retrieved by this library.
	*/
	LIB_KUWAGATA std::vector<String> Kuwagata::GetReferences()
	{
		return plainVerseReferences;
	}

	/*
	Returns a pointer to the verse IDs retrieved by this library.
	*/
	LIB_KUWAGATA std::vector<int> Kuwagata::GetVerseIDs()
	{
		return verseIds;
	}
}
