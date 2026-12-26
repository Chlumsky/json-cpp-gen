
#include "text-file-io.h"

#include <cstdio>

bool readTextFile(std::string &fileContents, const char *filename) {
    if (FILE *f = fopen(filename, "rb")) {
        fileContents.clear();
        char buffer[4096];
        while (size_t length = fread(buffer, 1, sizeof(buffer), f))
            fileContents.append(buffer, length);
        bool success = !ferror(f); // reports an error e.g. if filename is a directory
        fclose(f);
        // Skip UTF-8 byte order mark
        if (!fileContents.compare(0, 3, "\xef\xbb\xbf"))
            fileContents.erase(0, 3);
        return success;
    }
    return false;
}

bool writeTextFile(const std::string &fileContents, const char *filename, Settings::LineEndingStyle lineEndingStyle) {
    bool success = false;
    if (FILE *f = fopen(filename, lineEndingStyle == Settings::LineEndingStyle::NATIVE ? "w" : "wb")) {
        if (lineEndingStyle == Settings::LineEndingStyle::CRLF) {
            std::string processedFileContents;
            processedFileContents.reserve(size_t(1.125*fileContents.size()));
            for (char c : fileContents) {
                if (c == '\n')
                    processedFileContents.push_back('\r');
                processedFileContents.push_back(c);
            }
            success = fwrite(processedFileContents.c_str(), 1, processedFileContents.size(), f) == processedFileContents.size();
        } else
            success = fwrite(fileContents.c_str(), 1, fileContents.size(), f) == fileContents.size();
        fclose(f);
    }
    return success;
}
