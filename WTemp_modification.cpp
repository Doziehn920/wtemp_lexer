// WTemp_modification.cpp

#include "WTemp_definition.hpp"

#include <iostream>
#include <fstream>
#include <cctype>
#include <cstdlib>


bool WTemp::load(
    const std::filesystem::path& filePath
)
{
    // ---------------------------------
    // RESET WTemp STATE
    // ---------------------------------

    mode = WTempMode::Normal;
    schemaStarted = false;
    schemaEnded = false;
    firstMeaningfulContentFound = false;
    schemaConfigurationStarted = false;
    enumStarted = false;

    activeSchemaVariable.clear();
    data.clear();
    schema.clear();
    declarations.clear();


    // ---------------------------------
    // CHECK FILE EXTENSION
    // ---------------------------------

    if (!hasValidExtension(filePath, ".wtemp"))
    {
        std::cout
            << "Cannot read this file. "
            << "The expected file name must end with .wtemp.\n";

        return false;
    }


    // ---------------------------------
    // OPEN FILE
    // ---------------------------------

    std::ifstream file(filePath);

    if (!file.is_open())
    {
        std::cout
            << "Failed to open WTemp file. "
            << "Check if the file actually exists in this directory.\n";

        return false;
    }


    std::string line;

    bool insideComment = false;

    std::size_t lineNumber = 0;


    // ---------------------------------
    // READ FILE
    // ---------------------------------

    while (std::getline(file, line))
    {
        lineNumber++;

        std::cout
    << "\n[DEBUG] ---------------------------------\n";

std::cout
    << "[DEBUG] Processing line: "
    << lineNumber
    << '\n';

std::cout
    << "[DEBUG] Raw line: '"
    << line
    << "'\n";

std::cout
    << "[DEBUG] schemaStarted: "
    << schemaStarted
    << '\n';

std::cout
    << "[DEBUG] schemaEnded: "
    << schemaEnded
    << '\n';

std::cout
    << "[DEBUG] schemaConfigurationStarted: "
    << schemaConfigurationStarted
    << '\n';

std::cout
    << "[DEBUG] activeSchemaVariable: '"
    << activeSchemaVariable
    << "'\n'"; 

std::cout
    << "[DEBUG] enumStarted: "
    << enumStarted
    << '\n';

std::cout
    << "[DEBUG] ---------------------------------\n";



        // ---------------------------------
        // PROCESS COMMENTS
        // ---------------------------------

        if (!processComments(line, insideComment))
        {
            continue;
        }


        // ---------------------------------
        // TRIM LINE
        // ---------------------------------

        while (
            !line.empty() &&
            std::isspace(
                static_cast<unsigned char>(line.front())
            )
        )
        {
            line.erase(line.begin());
        }

        while (
            !line.empty() &&
            std::isspace(
                static_cast<unsigned char>(line.back())
            )
        )
        {
            line.pop_back();
        }


        // ---------------------------------
        // DETECT FIRST MEANINGFUL CONTENT
        // ---------------------------------

        if (!firstMeaningfulContentFound)
        {
            // The first meaningful content determines
            // whether this file is a schema file.

            if (detectSchemaStart(line))
            {
                mode = WTempMode::Schema;
                schemaStarted = true;

                firstMeaningfulContentFound = true;

                std::cout
                    << "Schema mode started.\n";

                continue;
            }
            // The file did not start with '['.
            // Therefore this is a normal WTemp file.

            firstMeaningfulContentFound = true;

            mode = WTempMode::Normal;
        }


        // ---------------------------------
        // DETECT SCHEMA END
        // ---------------------------------

        if (schemaStarted && !schemaEnded)
        {
            if (line == "]")
            {
                // ---------------------------------
                // CANNOT CLOSE SCHEMA WHILE
                // CONFIGURATION IS STILL OPEN
                // ---------------------------------

                if (schemaConfigurationStarted)
                {
                    reportError(
                        filePath,
                        lineNumber,
                        "Cannot close schema block. Schema configuration for '" +
                        activeSchemaVariable +
                        "' is still open. Expected ')'."
                    );

                    continue;
                }


                schemaEnded = true;

                std::cout
                    << "Schema mode ended.\n";

                continue;
            }
        }

        
        // ---------------------------------
        // BLOCK CONTENT AFTER SCHEMA END
        // ---------------------------------

        if (mode == WTempMode::Schema && schemaEnded)
        {
            reportError(
                filePath,
                lineNumber,
                "This is schema mode, so no values are allowed outside the schema block."
            );

            continue;
        }

// ---------------------------------
// UNMATCHED SCHEMA CONFIGURATION )
// ---------------------------------

if (
    mode == WTempMode::Schema &&
    !schemaConfigurationStarted &&
    line == ")"
)
{
    reportError(
        filePath,
        lineNumber,
        "Unexpected ')'. No schema configuration is currently open."
    );

    continue;
}


// ---------------------------------
// ENUM OUTSIDE SCHEMA CONFIGURATION
// ---------------------------------

if (
    mode == WTempMode::Schema &&
    !schemaConfigurationStarted &&
    line.rfind("enum(", 0) == 0
)
{
    reportError(
        filePath,
        lineNumber,
        "Unexpected enum(). Enum declarations are only allowed inside a schema configuration."
    );

    continue;
}

// ---------------------------------
// SCHEMA CONFIGURATION MODE
// ---------------------------------

if (
    mode == WTempMode::Schema &&
    schemaStarted &&
    !schemaEnded &&
    schemaConfigurationStarted
)
{
    // ---------------------------------
    // ENUM MODE
    // ---------------------------------

    if (enumStarted)
    {
        // ---------------------------------
        // ENUM END
        // ---------------------------------
        std::cout
    << "[DEBUG] Configuration state: "
    << schemaConfigurationStarted
    << " | Enum state: "
    << enumStarted
    << " | Line: '"
    << line
    << "'\n";

        if (line == ")")
        {
            enumStarted = false;

            std::cout
                << "Enum ended.\n";

            continue;
        }


        // ---------------------------------
        // ENUM CONTENT
        // ---------------------------------

        std::cout
            << "Enum value: "
            << line
            << '\n';

        continue;
    }


    // ---------------------------------
    // ENUM START
    // ---------------------------------

    if (line.rfind("enum(", 0) == 0)
    {
        enumStarted = true;

        std::cout
            << "Enum started.\n";


        // ---------------------------------
        // ENUM STARTS AND ENDS
        // ON SAME LINE
        // ---------------------------------

        if (
            line.size() > 5 &&
            line.back() == ')'
        )
        {
            enumStarted = false;

            std::cout
                << "Enum ended.\n";
        }

        continue;
    }


// ---------------------------------
// CONFIGURATION END
// ---------------------------------

if (line == ")")
{
    std::cout
        << "[DEBUG] Closing schema configuration.\n";

    std::cout
        << "[DEBUG] Configuration: '"
        << activeSchemaVariable
        << "'\n";


    // ---------------------------------
    // CONFIGURATION MUST NOT BE CLOSED
    // WHILE ENUM IS STILL OPEN
    // ---------------------------------

    if (enumStarted)
    {
        reportError(
            filePath,
            lineNumber,
            "Cannot close schema configuration while enum is still open. Expected ')' to close enum first."
        );

        continue;
    }


    // ---------------------------------
    // CLOSE CONFIGURATION
    // ---------------------------------

    schemaConfigurationStarted = false;


    // ---------------------------------
    // CLEAR ACTIVE CONFIGURATION
    // ---------------------------------

    activeSchemaVariable.clear();


    // ---------------------------------
    // RESET ENUM STATE
    // ---------------------------------

    enumStarted = false;


    std::cout
        << "Schema configuration ended.\n";

    std::cout
        << "----------------\n";


    continue;
}


    // -----------------------------
    // 6D. we will add the  CONFIGURATION PROPERTies
    // -----------------------------

    // parse:
    //
    // type = string
    // default = "Dozie"
    //
    // here.


    std::size_t equalPosition =
        line.find('=');


    if (equalPosition == std::string::npos)
    {
        reportError(
            filePath,
            lineNumber,
            "Invalid schema configuration line. Expected '='."
        );

        continue;
    }


    // ---------------------------------
    // SEPARATE PROPERTY KEY/VALUE
    // ---------------------------------

    std::string propertyKey =
        line.substr(
            0,
            equalPosition
        );


    std::string propertyValue =
        line.substr(
            equalPosition + 1
        );


    // ---------------------------------
    // TRIM PROPERTY KEY
    // ---------------------------------

    while (
        !propertyKey.empty() &&
        std::isspace(
            static_cast<unsigned char>(
                propertyKey.front()
            )
        )
    )
    {
        propertyKey.erase(
            propertyKey.begin()
        );
    }


    while (
        !propertyKey.empty() &&
        std::isspace(
            static_cast<unsigned char>(
                propertyKey.back()
            )
        )
    )
    {
        propertyKey.pop_back();
    }


    // ---------------------------------
    // TRIM PROPERTY VALUE
    // ---------------------------------

    while (
        !propertyValue.empty() &&
        std::isspace(
            static_cast<unsigned char>(
                propertyValue.front()
            )
        )
    )
    {
        propertyValue.erase(
            propertyValue.begin()
        );
    }


    while (
        !propertyValue.empty() &&
        std::isspace(
            static_cast<unsigned char>(
                propertyValue.back()
            )
        )
    )
    {
        propertyValue.pop_back();
    }


    // ---------------------------------
    // CHECK EMPTY PROPERTY KEY
    // ---------------------------------

    if (propertyKey.empty())
    {
        reportError(
            filePath,
            lineNumber,
            "Schema configuration property name cannot be empty."
        );

        continue;
    }


    // ---------------------------------
    // CHECK EMPTY PROPERTY VALUE
    // ---------------------------------

    if (propertyValue.empty())
    {
        reportError(
            filePath,
            lineNumber,
            "Schema configuration property '" +
            propertyKey +
            "' has no value."
        );

        continue;
    }


    // ---------------------------------
    // HANDLE TYPE
    // ---------------------------------

    if (propertyKey == "type")
    {
        if (propertyValue == "string")
        {
            std::cout
                << "Configuration type: string\n";
        }
        else if (
            propertyValue == "integer" ||
            propertyValue == "number" ||
            propertyValue == "num"
        )
        {
            std::cout
                << "Configuration type: number\n";
        }
        else if (propertyValue == "boolean")
        {
            std::cout
                << "Configuration type: boolean\n";
        }
        else
        {
            reportError(
                filePath,
                lineNumber,
                "Unknown configuration type '" +
                propertyValue +
                "'."
            );

            continue;
        }

        continue;
    }


    // ---------------------------------
    // HANDLE DEFAULT
    // ---------------------------------

    if (propertyKey == "default")
    {
        std::cout
            << "Configuration default: "
            << propertyValue
            << '\n';

        continue;
    }


    // ---------------------------------
    // UNKNOWN CONFIGURATION PROPERTY
    // ---------------------------------

    reportError(
        filePath,
        lineNumber,
        "Unknown schema configuration property '" +
        propertyKey +
        "'."
    );

    continue;
}

// ---------------------------------
// START SCHEMA CONFIGURATION
// ---------------------------------

if (
    mode == WTempMode::Schema &&
    schemaStarted &&
    !schemaEnded &&
    !schemaConfigurationStarted
)
{
    std::size_t equalPosition =
        line.find('=');


    if (equalPosition != std::string::npos)
    {
        std::string key =
            line.substr(
                0,
                equalPosition
            );


        std::string value =
            line.substr(
                equalPosition + 1
            );


        // ---------------------------------
        // TRIM KEY
        // ---------------------------------

        while (
            !key.empty() &&
            std::isspace(
                static_cast<unsigned char>(
                    key.front()
                )
            )
        )
        {
            key.erase(
                key.begin()
            );
        }


        while (
            !key.empty() &&
            std::isspace(
                static_cast<unsigned char>(
                    key.back()
                )
            )
        )
        {
            key.pop_back();
        }


        // ---------------------------------
        // TRIM VALUE
        // ---------------------------------

        while (
            !value.empty() &&
            std::isspace(
                static_cast<unsigned char>(
                    value.front()
                )
            )
        )
        {
            value.erase(
                value.begin()
            );
        }


        while (
            !value.empty() &&
            std::isspace(
                static_cast<unsigned char>(
                    value.back()
                )
            )
        )
        {
            value.pop_back();
        }


        // ---------------------------------
        // DETECT = (
        // ---------------------------------

        if (value == "(")
        {
            if (key.empty())
            {
                reportError(
                    filePath,
                    lineNumber,
                    "Schema configuration variable name cannot be empty."
                );

                continue;
            }


            // ---------------------------------
            // START CONFIGURATION
            // ---------------------------------

            schemaConfigurationStarted = true;

            activeSchemaVariable = key;

            enumStarted = false;


            std::cout
                << "Schema configuration started: "
                << activeSchemaVariable
                << '\n';

            std::cout
                << "----------------\n";

            continue;
        }
    }
}





                            // ---------------------------------
                            // ---------------------------------
                            // ---------------------------------
                            // ---------------------------------
                            // SCHEMA MODE
                            // ---------------------------------

                            if (mode == WTempMode::Schema)
                            {
                                // ---------------------------------
                                // FIND =
                                // ---------------------------------

                                std::size_t equalPosition =
                                    line.find('=');


                                if (equalPosition == std::string::npos)
                                {
                                    reportError(
                                        filePath,
                                        lineNumber,
                                        "Invalid schema line. Expected '='."
                                    );

                                    continue;
                                }


                                // ---------------------------------
                                // SEPARATE KEY AND TYPE
                                // ---------------------------------

                                std::string key =
                                    line.substr(
                                        0,
                                        equalPosition
                                    );


                                std::string type =
                                    line.substr(
                                        equalPosition + 1
                                    );


                                // ---------------------------------
                                // TRIM KEY
                                // ---------------------------------

                                while (
                                    !key.empty() &&
                                    std::isspace(
                                        static_cast<unsigned char>(key.front())
                                    )
                                )
                                {
                                    key.erase(key.begin());
                                }


                                while (
                                    !key.empty() &&
                                    std::isspace(
                                        static_cast<unsigned char>(key.back())
                                    )
                                )
                                {
                                    key.pop_back();
                                }


                                // ---------------------------------
                                // TRIM TYPE
                                // ---------------------------------

                                while (
                                    !type.empty() &&
                                    std::isspace(
                                        static_cast<unsigned char>(type.front())
                                    )
                                )
                                {
                                    type.erase(type.begin());
                                }


                                while (
                                    !type.empty() &&
                                    std::isspace(
                                        static_cast<unsigned char>(type.back())
                                    )
                                )
                                {
                                    type.pop_back();
                                }


                                // ---------------------------------
                                // CHECK EMPTY KEY
                                // ---------------------------------

                                if (key.empty())
                                {
                                    reportError(
                                        filePath,
                                        lineNumber,
                                        "Schema variable name cannot be empty."
                                    );

                                    continue;
                                }


                                // ---------------------------------
                                // CHECK EMPTY TYPE
                                // ---------------------------------

                                if (type.empty())
                                {
                                    reportError(
                                        filePath,
                                        lineNumber,
                                        "Schema variable '" +
                                        key +
                                        "' has no type."
                                    );

                                    continue;
                                }

                                // ---------------------------------
                                // REJECT NORMAL VALUES
                                // ---------------------------------

                                if (
                                    type.front() == '"' ||
                                    type == "true" ||
                                    type == "false" ||
                                    type == "yes" ||
                                    type == "no" ||
                                    std::isdigit(
                                        static_cast<unsigned char>(type.front())
                                    ) ||
                                    type.front() == '-'
                                )
                                {
                                    reportError(
                                        filePath,
                                        lineNumber,
                                        "Invalid schema declaration. Values are not allowed in schema mode. Use a schema type such as string, integer, or boolean."
                                    );

                                    continue;
                                }


                                // ---------------------------------
                                // CHECK DUPLICATE SCHEMA VARIABLE
                                // ---------------------------------

                                if (schema.find(key) != schema.end())
                                {
                                    reportError(
                                        filePath,
                                        lineNumber,
                                        "Duplicate schema variable '" +
                                        key +
                                        "'."
                                    );

                                    continue;
                                }


                                // ---------------------------------
                                // STRING
                                // ---------------------------------

                                if (type == "string")
                                {
                                    schema[key] = WTempType::String;

                                    std::cout
                                        << "Schema type: string\n";
                                }


                                // ---------------------------------
                                // NUMBER
                                // ---------------------------------

                                else if (
                                    type == "number" ||
                                    type == "num" ||
                                    type == "integer"
                                )
                                {
                                    schema[key] = WTempType::Number;

                                    std::cout
                                        << "Schema type: number\n";
                                }


                                // ---------------------------------
                                // BOOLEAN
                                // ---------------------------------

                                else if (type == "boolean")
                                {
                                    schema[key] = WTempType::Boolean;

                                    std::cout
                                        << "Schema type: boolean\n";
                                }


                                // ---------------------------------
                                // UNKNOWN SCHEMA TYPE
                                // ---------------------------------

                                else
                                {
                                    reportError(
                                        filePath,
                                        lineNumber,
                                        "Unknown schema type '" +
                                        type +
                                        "'."
                                    );

                                    continue;
                                }


                                // ---------------------------------
                                // DEBUG OUTPUT
                                // ---------------------------------

                                std::cout
                                    << "Schema key: "
                                    << key
                                    << '\n';

                                std::cout
                                    << "Schema type: "
                                    << type
                                    << '\n';

                                std::cout
                                    << "----------------\n";


                                continue;
                            }

        // ---------------------------------
        // CHECK FOR INCOMPLETE STRING
        // ---------------------------------

        bool insideString = false;


        for (std::size_t i = 0; i < line.length(); i++)
        {
            if (line[i] == '"')
            {
                insideString = !insideString;
            }
        }


        if (insideString)
        {
            reportError(
                filePath,
                lineNumber,
                "Incomplete string. Missing closing quotation mark."
            );

            continue;
        }


        // ---------------------------------
        // IGNORE EMPTY LINE
        // ---------------------------------

        if (isEmpty(line))
        {
            continue;
        }


        // ---------------------------------
        // FIND =
        // ---------------------------------

        std::size_t equalPosition = line.find('=');


        if (equalPosition == std::string::npos)
        {
            reportError(
                filePath,
                lineNumber,
                "Invalid WTemp line. Expected '='."
            );

            continue;
        }


        // ---------------------------------
        // SEPARATE KEY AND VALUE
        // ---------------------------------

        std::string key =
            line.substr(
                0,
                equalPosition
            );


        std::string value =
            line.substr(
                equalPosition + 1
            );


        // ---------------------------------
        // TRIM KEY
        // ---------------------------------

        while (
            !key.empty() &&
            std::isspace(
                static_cast<unsigned char>(key.front())
            )
        )
        {
            key.erase(key.begin());
        }


        while (
            !key.empty() &&
            std::isspace(
                static_cast<unsigned char>(key.back())
            )
        )
        {
            key.pop_back();
        }


        // ---------------------------------
        // TRIM VALUE
        // ---------------------------------

        while (
            !value.empty() &&
            std::isspace(
                static_cast<unsigned char>(value.front())
            )
        )
        {
            value.erase(value.begin());
        }


        while (
            !value.empty() &&
            std::isspace(
                static_cast<unsigned char>(value.back())
            )
        )
        {
            value.pop_back();
        }


        // ---------------------------------
        // CHECK EMPTY KEY
        // ---------------------------------

        if (key.empty())
        {
            reportError(
                filePath,
                lineNumber,
                "Variable name cannot be empty."
            );

            continue;
        }


        // ---------------------------------
        // CHECK EMPTY VALUE
        // ---------------------------------

        if (value.empty())
        {
            reportError(
                filePath,
                lineNumber,
                "Variable '" + key + "' has no value."
            );

            continue;
        }


        // ---------------------------------
        // CHECK DUPLICATE VARIABLE
        // ---------------------------------
        if (
    data.find(key) != data.end() ||
    declarations.find(key) != declarations.end()
     ) 
        {
            reportError(
                filePath,
                lineNumber,
                "Duplicate variable '" +
                key +
                "'. A variable with this name already exists."
            );

            continue;
        }


        // ---------------------------------
        // CHECK TYPE DECLARATION
        // ---------------------------------

        if (
            value == "string" ||
            value == "integer" ||
            value == "number" ||
            value == "num" ||
            value == "boolean"
        )
        {
            WTempType declaredType;

            if (value == "string")
            {
                declaredType = WTempType::String;
            }
            else if (
                value == "integer" ||
                value == "number" ||
                value == "num"
            )
            {
                declaredType = WTempType::Number;
            }
            else
            {
                declaredType = WTempType::Boolean;
            }

            // ---------------------------------
            // CHECK DUPLICATE DECLARATION
            // ---------------------------------

            if (declarations.find(key) != declarations.end())
            {
                reportError(
                    filePath,
                    lineNumber,
                    "Duplicate declaration '" +
                    key +
                    "'."
                );

                continue;
            }

            // ---------------------------------
            // STORE DECLARATION
            // ---------------------------------

            declarations[key] = declaredType;

            std::cout
                << "Type declaration: "
                << value
                << '\n';

            std::cout
                << "Key: "
                << key
                << '\n';

            std::cout
                << "Value: <unassigned>\n";

            std::cout
                << "----------------\n";

            continue;
        }


        // ---------------------------------
        // CONVERT VALUE
        // ---------------------------------

        WTempValue parsedValue;


        // ---------------------------------
        // BOOLEAN
        // ---------------------------------

        if (
            value == "true" ||
            value == "false" ||
            value == "yes" ||
            value == "no"
        )
        {
            std::cout
                << "Type: boolean\n";


            bool booleanValue;


            if (
                value == "true" ||
                value == "yes"
            )
            {
                booleanValue = true;
            }
            else
            {
                booleanValue = false;
            }


            parsedValue = booleanValue;
        }


        // ---------------------------------
        // STRING
        // ---------------------------------

        else if (
            value.front() == '"' &&
            value.back() == '"'
        )
        {
            std::cout
                << "Type: string\n";


            // Remove surrounding quotes
            std::string stringValue =
                value.substr(
                    1,
                    value.length() - 2
                );


            parsedValue = stringValue;
        }


        // ---------------------------------
        // INTEGER / FLOAT
        // ---------------------------------

        else
        {
            char* end;


            long integerValue =
                std::strtol(
                    value.c_str(),
                    &end,
                    10
                );


            // ---------------------------------
            // INTEGER
            // ---------------------------------

            if (*end == '\0')
            {
                std::cout
                    << "Type: integer\n";


                parsedValue =
                    static_cast<int>(integerValue);
            }


            // ---------------------------------
            // FLOAT
            // ---------------------------------

            else
            {
                double floatValue =
                    std::strtod(
                        value.c_str(),
                        &end
                    );


                if (*end == '\0')
                {
                    std::cout
                        << "Type: float\n";


                    parsedValue = floatValue;
                }


                // ---------------------------------
                // UNKNOWN
                // ---------------------------------

                else
                {
                    reportError(
                        filePath,
                        lineNumber,
                        "Unknown value '" +
                        value +
                        "'."
                    );

                    continue;
                }
            }
        }


        // ---------------------------------
        // STORE VARIABLE
        // ---------------------------------

        data[key] = parsedValue;


        // ---------------------------------
        // DEBUG OUTPUT
        // ---------------------------------

        std::cout
            << "Key: "
            << key
            << '\n';


        std::cout
            << "Value: "
            << value
            << '\n';


        std::cout
            << "----------------\n";
    }

    // ---------------------------------
    // CHECK FOR UNTERMINATED SCHEMA
    // ---------------------------------

    if (
        mode == WTempMode::Schema &&
        schemaStarted &&
        !schemaEnded
    )
    {
        reportError(
            filePath,
            lineNumber,
            "Schema block was started with '[' but was never closed with ']'."
        );

        file.close();

        return false;
    }


    file.close();


    return true;
}


// ---------------------------------
// GET VALUE
// ---------------------------------

const WTemp::WTempValue*
WTemp::get(
    const std::string& key
) const
{
    auto found = data.find(key);


    if (found == data.end())
    {
        return nullptr;
    }


    return &found->second;
}