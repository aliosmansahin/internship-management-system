#include "FileHandler.h"

#include "Date.h"
#include "PhoneNumber.h"

FileHandler::FileHandler(const std::string &path, const std::string &rule, const FileHandlerMode &mode)
{
    this->path = path;
    this->rule = rule;
    this->mode = mode;
    this->writeRuleIndex = 0;

    switch (mode)
    {
    case FileHandlerMode::READ:
        file.open(path, std::ios::in); // Read this file
        break;
    case FileHandlerMode::WRITE:
        file.open(path, std::ios::out); // Write this file

        if (!file.is_open())
        {
            std::ofstream outfile(path);
            outfile.close();

            file.open(path, std::ios::out);
        }
        break;
    }
}

FileHandler::~FileHandler()
{
    if (file.is_open())
        file.close();
}

void FileHandler::MoveToNextLine()
{
    if (!IsOpen() || IsEndOfFile())
        return;

    switch (mode)
    {
    case FileHandlerMode::READ:
        // Clearing buffer makes class to read next line
        while (!readBuffer.empty())
            readBuffer.pop();

        break;
    case FileHandlerMode::WRITE:
        file << std::endl;
        writeRuleIndex = 0; // To make index rule start

        break;
    }
}

void FileHandler::ReadLineAndFillBuffer()
{
    if (!std::getline(file, line))
        return;

    if (!line.empty() && line.back() == '\r')
        line.pop_back();

    if (rule.empty())
        return readBuffer.push(line);

    size_t pos = 0;
    size_t oldPos = 0;
    size_t deliminatorIndex = 0;
    while (deliminatorIndex < rule.length() &&
           (pos = line.find_first_of(rule[deliminatorIndex], oldPos)) != std::string::npos)
    {
        std::string token = line.substr(oldPos, pos - oldPos);

        oldPos = pos + 1; // To ignore next deliminator

        readBuffer.push(token);

        deliminatorIndex++;
    }

    std::string token = line.substr(oldPos, line.length() - oldPos);

    readBuffer.push(token);
}

template <typename T>
T FileHandler::ReadNext()
{
    if (!IsModeReading() || !IsOpen())
        return T();

    if (readBuffer.empty())
    {
        // Return after emptying buffer
        if (IsEndOfFile()) {
            line.clear(); // clear line data after reaching eof
            return T();
        }

        ReadLineAndFillBuffer();

        if (readBuffer.empty())
            return T();
    }

    return GetFrontFromQueue<T>();
}

template <typename T>
void FileHandler::WriteNext(T data)
{
    if (!IsModeWriting() || !IsOpen())
        return;

    Write(data);

    if (writeRuleIndex == rule.length())
    {
        file << std::endl;
        writeRuleIndex = 0;
    }
    else
    {
        char deliminator = rule[writeRuleIndex];
        file << deliminator;
        writeRuleIndex++;
    }
}

template <typename T>
T FileHandler::GetFrontFromQueue()
{
    std::string next = readBuffer.front();

    std::stringstream ss(next);

    T value;

    if (!(ss >> value))
    {
        readBuffer.pop();
        return T();
    }

    readBuffer.pop();

    return value;
}

template <> // String has different approach
std::string FileHandler::GetFrontFromQueue<std::string>()
{
    std::string data = readBuffer.front();

    readBuffer.pop();

    return data;
}

template <>
Date FileHandler::GetFrontFromQueue<Date>()
{
    std::string data = readBuffer.front();

    readBuffer.pop();

    return Date(data);
}

template <>
PhoneNumber FileHandler::GetFrontFromQueue<PhoneNumber>()
{
    std::string data = readBuffer.front();

    readBuffer.pop();

    return PhoneNumber(data);
}


template<typename T>
void FileHandler::Write(T data)
{
    file << data;
}

template <>
void FileHandler::Write(Date data)
{
    file << data.GetDateFormatted();
}

template <>
void FileHandler::Write(PhoneNumber data)
{
    file << data.GetNumber();
}

template int FileHandler::ReadNext<int>();
template unsigned int FileHandler::ReadNext<unsigned int>();
template double FileHandler::ReadNext<double>();
template std::string FileHandler::ReadNext<std::string>();
template bool FileHandler::ReadNext<bool>();
template unsigned long long FileHandler::ReadNext<unsigned long long>();
template Date FileHandler::ReadNext<Date>();
template PhoneNumber FileHandler::ReadNext<PhoneNumber>();

template int FileHandler::GetFrontFromQueue<int>();
template double FileHandler::GetFrontFromQueue<double>();

template void FileHandler::WriteNext<int>(int data);
template void FileHandler::WriteNext<double>(double data);
template void FileHandler::WriteNext<std::string>(std::string data);
template void FileHandler::WriteNext<bool>(bool data);
template void FileHandler::WriteNext<Date>(Date data);
template void FileHandler::WriteNext<PhoneNumber>(PhoneNumber data);
template void FileHandler::WriteNext<unsigned long long>(unsigned long long data);
template void FileHandler::WriteNext<char const*>(char const* data);
template void FileHandler::WriteNext<std::string_view>(std::string_view data);
template void FileHandler::WriteNext<unsigned int>(unsigned int data);