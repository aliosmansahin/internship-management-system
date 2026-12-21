#pragma once

#include <string>
#include "Types.h"

/*
	This file contains constant macros for loading and saving file paths
*/

/* ----- OPTIONS ----- */

// Comment   -> Uses LOAD_FOLDER
// Uncomment -> Uses different location to save data (uses DIFFERENT_FILE_LOCATION)
//#define USE_DIFFERENT_SAVE_LOCATION

// NOTE: USE_DIFFERENT_SAVE_LOCATION must be defined to effect
#define DIFFERENT_SAVE_LOCATION "test_saves"

/* ----- DEFINITIONS ----- */

/* Folders */
// The load folder destination
#define LOAD_FOLDER "test_data"

#if defined(USE_DIFFERENT_SAVE_LOCATION)
// The save folder destination
#define SAVE_FOLDER DIFFERENT_SAVE_LOCATION
#else
// The save folder destination
#define SAVE_FOLDER LOAD_FOLDER
#endif

/* File Names */
#define APPLICATIONS_FILE_NAME "basvurular.txt"
#define REVIEWS_FILE_NAME "degerlendirmeler.txt"
#define SEMESTERS_FILE_NAME "donemler.txt"
#define COMMISSION_MEMBERS_FILE_NAME "komisyon.txt"
#define STUDENTS_FILE_NAME "ogrenciler.txt"
#define HOLIDAYS_FILE_NAME "resmi_tatiller.txt"
#define RESULTS_FILE_NAME "staj_sonuclari.txt"

// Terminations have different file naming style (<prefix> + <id> + <suffix>)
#define TERMINATIONS_FILE_PREFIX "sonlandirma_"
#define TERMINATIONS_FILE_SUFFIX ".txt"

/* File Destinations (Save and Load) */

// Applications
#define APPLICATIONS_LOAD_PATH LOAD_FOLDER "/" APPLICATIONS_FILE_NAME
#define APPLICATIONS_SAVE_PATH SAVE_FOLDER "/" APPLICATIONS_FILE_NAME

// Reviews
#define REVIEWS_LOAD_PATH LOAD_FOLDER "/" REVIEWS_FILE_NAME
#define REVIEWS_SAVE_PATH SAVE_FOLDER "/" REVIEWS_FILE_NAME

// Results
#define RESULTS_LOAD_PATH LOAD_FOLDER "/" RESULTS_FILE_NAME
#define RESULTS_SAVE_PATH SAVE_FOLDER "/" RESULTS_FILE_NAME

// Terminations (format: <folder>/<prefix><id><suffix>)
inline std::string TERMINATIONS_LOAD_PATH(InternshipId id) {
	return
		std::string(LOAD_FOLDER) +
		"/" +
		TERMINATIONS_FILE_PREFIX +
		std::to_string(id) +
		TERMINATIONS_FILE_SUFFIX;
}
inline std::string TERMINATIONS_SAVE_PATH(InternshipId id) {
	return
		std::string(SAVE_FOLDER) +
		"/" +
		TERMINATIONS_FILE_PREFIX +
		std::to_string(id) +
		TERMINATIONS_FILE_SUFFIX;
}

/* File Destinations (Load) */

// Semesters
#define SEMESTERS_LOAD_PATH LOAD_FOLDER "/" SEMESTERS_FILE_NAME

// Commission Members
#define COMMISSION_MEMBERS_LOAD_PATH LOAD_FOLDER "/" COMMISSION_MEMBERS_FILE_NAME

// Students
#define STUDENTS_LOAD_PATH LOAD_FOLDER "/" STUDENTS_FILE_NAME

// Holidays
#define HOLIDAYS_LOAD_PATH LOAD_FOLDER "/" HOLIDAYS_FILE_NAME