#pragma once

#include <fstream>
#include <sstream>
#include <queue>
#include <cstdio>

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
    bool IsOpen() const { return file.is_open(); }
    bool IsEndOfFile() const { return file.eof(); }

public:
    template <typename T> // T is reading type
    T ReadNext();         // Reads by rule

    template <typename T>   // T is writing type
    void WriteNext(T data); // Writes by rule

    void MoveToNextLine();

    bool IsLastReadLineEmpty() const { return line.empty() || line == "\n"; }
    bool IsNextReadLineEmpty() { int next = file.peek(); return (next == '\n' || next == '\r' || next == EOF); }

private:
    // Helper functions
    void ReadLineAndFillBuffer();

    template <typename T>
    T GetFrontFromQueue();

    template <typename T>
    void Write(T data);

private:
    std::fstream file;

    std::string path;
    std::string rule;
    FileHandlerMode mode;

    std::string line;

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
};