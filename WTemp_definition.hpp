// WTemp_definition.hpp
#ifndef WTEMP_DEFINITION_HPP
#define WTEMP_DEFINITION_HPP

#include <string>
#include <variant>
#include <unordered_map>
#include <filesystem>


class WTemp
{
public:

// The types supported by WTemp
using WTempValue = std::variant<
        std::string,
        int,
        double,
        bool
>;

enum class WTempMode
{
    Normal,
    Schema
};

enum class WTempType
{
    String,
    Number,
    Boolean
};

private:

// Stores variables that have actual values.
std::unordered_map<std::string, WTempValue> data;
// Stores schema-mode declarations.
std::unordered_map<std::string, WTempType> schema;
// Stores normal-mode variables that have
// been declared with a type but have no value yet.
std::unordered_map<std::string, WTempType> declarations;

    // Current interpretation mode of the WTemp file
    WTempMode mode = WTempMode::Normal;
    // Whether the schema '[' has been found
    bool schemaStarted = false;
    // Whether the schema ']' has been found
    bool schemaEnded = false;
    // Whether the first meaningful content
    // of the file has already been processed.
    bool firstMeaningfulContentFound = false;

    // ---------------------------------
    // SCHEMA CONFIGURATION
    // ---------------------------------

    bool schemaConfigurationStarted = false;
    bool enumStarted = false;
    std::string activeSchemaVariable;


public:

    // Load a WTemp data file
    bool load(const std::filesystem::path& filePath
    );
    // Detect whether the first meaningful
    // content starts a schema block.
    bool detectSchemaStart(
        const std::string& line
    ) const;


    // Get a stored value by key
    const WTempValue* get(const std::string& key) const;


    // Get a specific type by key
    template <typename T>
    const T* get(const std::string& key) const
    {
        auto found = data.find(key);

        if (found == data.end())
        {
            return nullptr;
        }

        return std::get_if<T>(&found->second);
    }


    // ---------------------------------
    // WTemp behaviour
    // ---------------------------------

    // Process # and ## comments
    bool processComments(
        std::string& line,
        bool& insideComment
    ) const;


    // Check whether a line is empty
    bool isEmpty(
        const std::string& line
    ) const;


    // Check file extension
    bool hasValidExtension(
        const std::filesystem::path& filePath,
        const std::string& expectedExtension
    ) const;


    // Report a WTemp parsing error
    void reportError(
        const std::filesystem::path& filePath,
        std::size_t lineNumber,
        const std::string& message
    ) const;
};

#endif