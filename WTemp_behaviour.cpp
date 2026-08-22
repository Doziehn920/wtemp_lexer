// WTemp_behaviour.cpp

#include "WTemp_definition.hpp"

#include <iostream>
#include <cctype>


bool WTemp::processComments(
    std::string& line,
    bool& insideComment
) const
{

    std::string processedLine;

    bool insideString = false;
    bool escapedCharacter = false;

    std::size_t i = 0;


    while (i < line.length())
    {
        char character = line[i];


        // =================================
        // BLOCK COMMENT
        // =================================

        if (insideComment)
        {
            // We are already inside a
            // single-# block comment.
            //
            // Everything is ignored until
            // another SINGLE # is found.

            if (character == '#')
            {
                insideComment = false;
            }

            i++;

            continue;
        }


        // =================================
        // INSIDE STRING
        // =================================

        if (insideString)
        {
            // Everything here belongs to
            // the string.
            //
            // Therefore:
            //
            // #
            // ##
            // =
            // spaces
            //
            // are all ordinary characters.

            processedLine += character;


            // ---------------------------------
            // ESCAPED CHARACTER
            // ---------------------------------

            if (escapedCharacter)
            {
                // This character was escaped,
                // so it cannot close the string.

                escapedCharacter = false;

                i++;

                continue;
            }


            // ---------------------------------
            // BACKSLASH
            // ---------------------------------

            if (character == '\\')
            {
                // The next character is escaped.

                escapedCharacter = true;

                i++;

                continue;
            }


            // ---------------------------------
            // CLOSING QUOTE
            // ---------------------------------

            if (character == '"')
            {
                insideString = false;
            }


            i++;

            continue;
        }


        // =================================
        // START OF STRING
        // =================================

        if (character == '"')
        {
            insideString = true;

            processedLine += character;

            i++;

            continue;
        }


        // =================================
        // DOUBLE HASH
        // =================================

        if (
            character == '#' &&
            i + 1 < line.length() &&
            line[i + 1] == '#'
        )
        {
            // ## is a SINGLE-LINE comment.
            //
            // We do NOT modify insideComment.
            //
            // We simply stop processing this
            // line.
            //
            // The next line starts normally.

            break;
        }


        // =================================
        // SINGLE HASH
        // =================================

        if (character == '#')
        {
            // A SINGLE # starts a block comment.
            //
            // IMPORTANT:
            //
            // Everything we already placed into
            // processedLine stays there.
            //
            // We are NOT deleting the previous
            // part of the line.

            insideComment = true;

            i++;

            continue;
        }


        // =================================
        // NORMAL CHARACTER
        // =================================

        processedLine += character;

        i++;
    }


    // =================================
    // SAVE PROCESSED LINE
    // =================================

    line = processedLine;

    // =================================
    // INCOMPLETE STRING
    // =================================

    if (insideString)
    {
        // Do NOT silently discard this line.
        //
        // WTemp_modification.cpp will report:
        //
        // Incomplete string.
        //
        return true;
    }


    // =================================
    // BLOCK COMMENT
    // =================================

    if (insideComment)
    {
        // The current line contained the
        // beginning of a block comment.
        //
        // If there was nothing before the #,
        // there is nothing to parse.
        //
        // If there WAS something before the #,
        // processedLine still contains it.
        //
        // Therefore we must check whether
        // processedLine contains actual data.

        if (isEmpty(line))
        {
            return false;
        }

        return true;
    }


    // =================================
    // EMPTY LINE
    // =================================

    if (isEmpty(line))
    {
        return false;
    }


    return true;
}


bool WTemp::isEmpty(
    const std::string& line
) const
{
    for (char character : line)
    {
        if (!std::isspace(
                static_cast<unsigned char>(character)
            ))
        {
            return false;
        }
    }

    return true;
}


bool WTemp::hasValidExtension(
    const std::filesystem::path& filePath,
    const std::string& expectedExtension
) const
{
    return filePath.extension() == expectedExtension;
}

bool WTemp::detectSchemaStart(
    const std::string& line
) const
{
    // Look for the first meaningful character.
    for (char character : line)
    {
        // Ignore whitespace.
        if (
            std::isspace(
                static_cast<unsigned char>(character)
            )
        )
        {
            continue;
        }

        // The first meaningful character
        // must be '[' for schema mode.
        return character == '[';
    }

    // The line contained nothing meaningful.
    return false;
}

void WTemp::reportError(
    const std::filesystem::path& filePath,
    std::size_t lineNumber,
    const std::string& message
) const
{
    std::cout
        << "File: "
        << filePath.string()
        << '\n';

    std::cout
        << "Line: "
        << lineNumber
        << '\n';

    std::cout
        << "Message: "
        << message
        << '\n';

    std::cout
        << "----------------\n";
}
