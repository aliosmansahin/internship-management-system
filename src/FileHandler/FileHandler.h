#pragma once

#include <fstream>
#include <sstream>

/*
    RULES

    Rules are simple strings that controls reading and writing.

    The FileHandler class provides simple ReadNext template function.
    This function reads data between two deliminators provided by rules.
    Recall it to read next piece.

    For instance,
    ;;;; means there are four ; in one line,
    which means FileHandler will expect four ; until it goes next line.

    empty ("") means there is no deliminator in the lines,
    so the class will read all the line for call to ReadNext

*/

enum class FileHandlerMode
{
    READ,
    WRITE,
};

class FileHandler
{
public:
    FileHandler() = delete;
    FileHandler(const std::string &path, const std::string &rule, const FileHandlerMode &mode);
    ~FileHandler();

public:
    bool IsModeReading() const { return mode == FileHandlerMode::READ; }
    bool IsModeWriting() const { return mode == FileHandlerMode::WRITE; }
    bool IsOpen() { return file.is_open(); }
    bool IsEndOfFile() { return file.eof(); }

public:
    template <typename T> // T is reading type
    T ReadNext();         // Reads by rule

    template <typename T>   // T is writing type
    void WriteNext(T data); // Writes by rule

    void MoveToNextLine();

    bool IsLastReadLineEmpty() { return isLastLineEmpty; }

private:
    // Helper functions
    void ReadLineAndFillBuffer();

    template <typename T>
    T GetFrontFromQueue();

private:
    std::fstream file;

    std::string path;
    std::string rule;
    FileHandlerMode mode;

private:
    std::queue<std::string> readBuffer;
    /*
        Explanation for readBuffer:

        FileHandler class reads the next line if the buffer is empty. (First reading is counted)
        Then splits it by rule string. Splitted ones is stored in readBuffer.
        When ReadNext is called, the data comes from buffer, not reading the file each time.
    */

    size_t writeRuleIndex;
    /*
        Explanation for writeRuleIndex:

        FileHandler class writes the data comes from the parameter.
        After that, adds current deliminator from rule string,
        the current one is reached by writeRuleIndex.
        If the index reaches the end of rule string, writes endl into file.
    */

    bool isLastLineEmpty = false;
    /*
        Explanation for isLastLineEmpty:

        If FileHandler class reads an empty line, when ReadNext is called,
        this member will be switched as true.
        Next call to ReadNext switches this member back: false.
    */
};