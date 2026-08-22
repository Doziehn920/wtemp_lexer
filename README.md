# ⚠️ Proprietary Project — WTemp

> **Copyright © 2026 WTemp Organization / Welcome Template. All Rights Reserved.**
>
> WTemp is a proprietary project owned and maintained by **WTemp Organization**, under **Welcome Template**.
>
> This project, including its source code, `.wtemp` file format, syntax, parser architecture, type system, schema system, configuration system, runtime behavior, documentation, and related project concepts, is the property of **WTemp Organization / Welcome Template**.
>
> **No permission is granted to copy, reproduce, modify, distribute, publish, sublicense, sell, commercially use, or create derivative works from this project or any substantial portion of it without prior written permission from WTemp Organization / Welcome Template.**
>
> Viewing, cloning, or downloading this repository does **not** grant any license or ownership rights to the project.
>
> For permission to use, modify, distribute, or incorporate WTemp into another project, please contact the project owner.
>
> **This repository is provided for viewing and development purposes only unless explicit written permission is granted.**




# WTemp

**WTemp (Welcome Template)** is a custom human-readable data format and C++ data-management system designed for storing structured application data in `.wtemp` files.

The project is being built from scratch in C++ with its own parser, type system, schema system, validation rules, comments, enums, defaults, and runtime data access.

The goal of WTemp is not simply to create another JSON-like syntax. The goal is to create a format and engine with rules that are explicitly defined by the WTemp project itself.

---

# 1. What Is WTemp?

WTemp is a custom configuration and data-storage format.

A WTemp file can contain:

- variables
- strings
- numbers
- booleans
- type declarations
- schemas
- schema configurations
- default values
- enum definitions
- comments
- validation rules

A basic WTemp file can look like this:

```wtemp
name = "John"
age = 25
score = 1500
height = 1.75
temperature = -12.5
active = true
```

The WTemp parser reads the file and converts its values into C++ types.

For example:

```text
name          -> std::string
age           -> int
score         -> int
height        -> double
temperature   -> double
active        -> bool
```

The data is then stored internally by the `WTemp` class and can be accessed by the application while it is running.

---

# 2. Main Purpose

The main purpose of WTemp is to provide a simple, readable, custom data format that can be controlled completely by the WTemp engine.

Instead of depending on an existing format such as JSON, YAML, or XML, WTemp defines its own:

- syntax
- parser
- data types
- schema rules
- configuration rules
- validation behavior
- error reporting
- runtime access system

The project is therefore both:

1. a custom file format
2. a C++ engine for reading and managing that format

---

# 3. File Extension

WTemp files use:

```text
.wtemp
```

Example:

```text
usersData.wtemp
```

The parser checks the file extension before attempting to load the file.

If a file does not end with `.wtemp`, the parser rejects it.

---

# 4. Basic WTemp Syntax

The basic syntax is:

```text
key = value
```

Examples:

```wtemp
name = "Dozie"
age = 32
active = true
married = no
```

The left side is the variable name.

The right side is the value.

---

# 5. Supported Runtime Types

WTemp currently supports the following runtime value types.

## String

Strings use double quotation marks:

```wtemp
name = "Dozie"
city = "Umuahia"
```

Internally:

```cpp
std::string
```

---

## Integer

Whole numbers are supported:

```wtemp
age = 32
score = 1500
balance = 400
```

Internally:

```cpp
int
```

---

## Floating-Point Number

Decimal values are supported:

```wtemp
height = 1.75
temperature = -12.5
```

Internally:

```cpp
double
```

---

## Boolean

WTemp supports:

```wtemp
active = true
active = false
```

It also supports:

```wtemp
active = yes
active = no
```

The meaning is:

```text
true / yes -> true
false / no -> false
```

Internally:

```cpp
bool
```

---

# 6. Internal WTemp Value System

The parser uses a variant-based value system.

Conceptually:

```cpp
using WTempValue =
    std::variant<
        std::string,
        int,
        double,
        bool
    >;
```

This allows WTemp to store different types inside the same data container.

The parsed variables can therefore exist together:

```text
name = "Dozie"
age = 32
height = 1.75
active = true
```

---

# 7. Loading a WTemp File

The main class is:

```cpp
WTemp
```

A file can be loaded with:

```cpp
WTemp wtemp;

wtemp.load("sample/file.wtemp");
```

The `load()` function:

1. resets the previous parser state
2. checks the file extension
3. opens the file
4. reads it line by line
5. processes comments
6. determines the file mode
7. parses schemas when necessary
8. parses configurations
9. parses values
10. stores the resulting data
11. reports errors when invalid syntax is encountered

---

# 8. Runtime Data Access

After loading the file, data can be retrieved while the application is running.

Example:

```cpp
const int* age =
    wtemp.get<int>("age");

const std::string* name =
    wtemp.get<std::string>("name");

const double* height =
    wtemp.get<double>("height");

const bool* active =
    wtemp.get<bool>("active");
```

This means WTemp is not only a file parser.

It is also a runtime data-management system.

---

# 9. Comments

WTemp supports comments.

The project uses `#` as the comment marker according to the parser's comment-processing rules.

Example:

```wtemp
##usersData.wtemp
# sample for checking
if our file actually works #
```

Comments are processed before the rest of the parser handles the line.

This allows comments to exist without becoming variables or schema declarations.

The comment processor also needs to respect strings so that a `#` appearing inside a quoted string does not incorrectly become a comment marker.

---

# 10. Schema Mode

WTemp has a special schema mode.

A schema begins with:

```text
[
```

and ends with:

```text
]
```

Example:

```wtemp
[
name = string
age = integer
active = boolean
]
```

Once the first meaningful content of a file is `[` the parser enters:

```cpp
WTempMode::Schema
```

The schema describes the expected structure of the data.

---

# 11. Schema Declarations

A normal schema declaration looks like:

```wtemp
fullname = string
balance = integer
verified = boolean
married = boolean
```

Supported schema types currently include:

```text
string
integer
number
num
boolean
```

`integer`, `number`, and `num` are currently mapped to the WTemp numeric type.

For example:

```wtemp
balance = integer
```

is internally represented as a numeric schema type.

---

# 12. Schema Does Not Store Normal Values

Schema mode describes structure.

It does not allow normal runtime values to be placed directly into the schema.

For example:

```wtemp
[
fullname = string
balance = integer

fullname = "Dozie"
balance = 400
]
```

is invalid because:

```text
fullname = "Dozie"
balance = 400
```

are values rather than schema type declarations.

The parser reports an error when normal values are encountered in schema mode.

---

# 13. Schema Configurations

WTemp supports an extended schema configuration syntax.

A configuration begins with:

```wtemp
variable = (
```

and ends with:

```wtemp
)
```

Example:

```wtemp
userName = (
type = string
default = "Dozie"
)
```

The configuration belongs to the variable immediately before the opening `(`.

In this example:

```text
userName
```

is the active schema variable.

---

# 14. Configuration Properties

A schema configuration can contain properties such as:

```wtemp
type = string
default = "Dozie"
```

The parser currently recognizes:

```text
type
default
```

Unknown properties are rejected.

Example:

```wtemp
userName = (
type = string
default = "Dozie"
)
```

---

# 15. Configuration Type

The `type` property defines the type of the schema variable.

Examples:

```wtemp
type = string
```

```wtemp
type = integer
```

```wtemp
type = boolean
```

The parser accepts the numeric aliases:

```text
integer
number
num
```

---

# 16. Configuration Default

The `default` property specifies a default value.

Example:

```wtemp
userName = (
type = string
default = "Dozie"
)
```

Another example:

```wtemp
brave = (
type = boolean
default = true
)
```

The parser currently recognizes and reports the default value.

The larger goal is for schema configuration to provide rules that can later be used for validation and default assignment.

---

# 17. Enums

WTemp schema configurations can contain enum definitions.

Example:

```wtemp
role = (
type = string
default = "user"
enum(
"Dozie"
"james"
"chris"
)
)
```

Enums define a collection of allowed values for a configuration.

The parser supports both:

```wtemp
enum("Dozie", "james", "chris")
```

and a multiline form:

```wtemp
enum(
"Dozie"
"james"
"chris"
)
```

When the parser enters an enum, it enters an internal enum state.

---

# 18. Enum State

The parser maintains a separate state for enums.

Conceptually:

```cpp
enumStarted
```

When:

```wtemp
enum(
```

is encountered:

```text
enumStarted = true
```

The following lines are treated as enum values.

When:

```text
)
```

is encountered while enum mode is active:

```text
enumStarted = false
```

The enum is closed.

This state is important because `)` can mean different things depending on what is currently open.

---

# 19. Configuration State

The parser also maintains:

```cpp
schemaConfigurationStarted
```

This determines whether a schema configuration is currently open.

It also maintains:

```cpp
activeSchemaVariable
```

which stores the name of the configuration currently being processed.

Example:

```wtemp
userName = (
type = string
default = "Dozie"
)
```

While processing the configuration:

```text
schemaConfigurationStarted = true
activeSchemaVariable = "userName"
```

When the closing `)` is reached:

```text
schemaConfigurationStarted = false
activeSchemaVariable = ""
```

This allows the next configuration to start cleanly.

---

# 20. Multiple Schema Configurations

A major requirement of WTemp is that configurations must be independent.

For example:

```wtemp
[
userName = (
type = string
default = "Dozie"
)

role = (
type = string
default = "user"
)

brave = (
type = boolean
default = true
)
]
```

Each configuration must:

1. start independently
2. process its own properties
3. process its own enum
4. close independently
5. clear the active configuration
6. allow the next configuration to begin

The parser must never leave the previous configuration open after its closing `)` has been processed.

This is why the state variables are explicitly reset when a configuration closes.

---

# 21. Configuration Closing Rules

When the parser sees:

```text
)
```

while a normal schema configuration is open, it closes that configuration.

The important state transition is:

```text
schemaConfigurationStarted
        true
          |
          v
        false
```

and:

```text
activeSchemaVariable
        "userName"
          |
          v
        ""
```

This ensures:

```wtemp
userName = (
...
)

role = (
...
)
```

works correctly.

The second configuration must not inherit the state of the first configuration.

---

# 22. Enum Closing vs Configuration Closing

The parser distinguishes between:

```text
enumStarted
```

and:

```text
schemaConfigurationStarted
```

This is important because both enum blocks and schema configurations use `)`.

For example:

```wtemp
brave = (
type = boolean

enum(
"Dozie"
"james"
"chris"
)

)
```

The first `)` closes the enum.

The second `)` closes the schema configuration.

Therefore, the parser checks enum state before closing the configuration.

Conceptually:

```text
If enum is open:
    ')' closes enum

Otherwise if configuration is open:
    ')' closes configuration
```

This prevents the enum's closing parenthesis from accidentally closing the entire configuration.

---

# 23. Schema Closing

The schema itself is closed with:

```text
]
```

Example:

```wtemp
[
name = string
age = integer
]
```

The parser will not close the schema if a schema configuration is still open.

For example:

```wtemp
[
userName = (
type = string
]
```

is invalid.

The parser reports that the configuration must be closed first.

---

# 24. State-Based Parser Architecture

The WTemp parser is fundamentally state-driven.

Important state variables include:

```cpp
mode
schemaStarted
schemaEnded
firstMeaningfulContentFound
schemaConfigurationStarted
enumStarted
activeSchemaVariable
```

These states tell the parser what a line means at the moment it is encountered.

For example, the same:

```text
)
```

can mean:

- close enum
- close schema configuration
- unexpected closing parenthesis

depending on the current parser state.

This state-machine approach is a central part of the WTemp parser architecture.

---

# 25. Duplicate Variables

WTemp does not allow duplicate variable names.

Example:

```wtemp
name = "Dozie"
name = "James"
```

The second declaration is rejected.

The parser checks both:

```cpp
data
```

and:

```cpp
declarations
```

to prevent duplicate names from being introduced.

An error includes:

- file name
- line number
- error message

Example:

```text
File: sample/file.wtemp
Line: 10
Message: Duplicate variable 'name'. A variable with this name already exists.
```

---

# 26. Duplicate Schema Variables

Schema variables cannot be declared more than once.

Example:

```wtemp
[
name = string
name = integer
]
```

The second declaration is rejected.

The parser checks:

```cpp
schema.find(key)
```

before adding the schema variable.

---

# 27. Error Reporting

WTemp reports parsing errors with useful context.

The error system is designed to identify:

```text
File
Line
Message
```

Example:

```text
File: sample/file.wtemp
Line: 12
Message: Unknown schema type 'something'.
----------------
```

This makes debugging a WTemp file much easier.

---

# 28. Invalid Values

The parser attempts to determine the type of every normal value.

For example:

```wtemp
age = 32
```

is recognized as an integer.

```wtemp
height = 1.75
```

is recognized as a float.

```wtemp
active = true
```

is recognized as a boolean.

```wtemp
name = "Dozie"
```

is recognized as a string.

If the value cannot be recognized:

```wtemp
something = unknownValue
```

the parser reports:

```text
Unknown value 'unknownValue'.
```

---

# 29. Incomplete Strings

Strings must have matching quotation marks.

Valid:

```wtemp
name = "Dozie"
```

Invalid:

```wtemp
name = "Dozie
```

The parser checks whether the quotation marks are balanced.

If a string is incomplete, it reports:

```text
Incomplete string. Missing closing quotation mark.
```

---

# 30. File Structure Example

A complete example can look like:

```wtemp
## usersData.wtemp

[
userName = (
type = string
default = "Dozie"
enum(
"Dozie"
"james"
"chris"
)
)

role = (
type = string
default = "user"
enum(
"admin"
"user"
"guest"
)
)

fullname = string
balance = integer
verified = boolean
married = boolean

brave = (
type = boolean
default = true
enum(
"true"
"false"
)
)
]
```

The schema describes what the data should look like.

The actual data can then be represented by normal WTemp variables when the file is being used in a mode that permits values.

---

# 31. Current Schema Limitation

At the current stage of development, a file that starts with `[` enters schema mode.

Once the schema closes with:

```text
]
```

the current implementation considers the file to still be in schema context and rejects later normal values in that same file.

For example:

```wtemp
[
name = string
]

name = "Dozie"
```

currently produces an error for the value after the schema block.

This is an intentional consequence of the current parser state model and is an area that can be expanded later if WTemp introduces a separate data section or a different file structure.

---

# 32. Current Parser Flow

The current `load()` process is approximately:

```text
RESET STATE
    |
    v
CHECK .wtemp EXTENSION
    |
    v
OPEN FILE
    |
    v
READ LINE
    |
    v
PROCESS COMMENTS
    |
    v
FIND FIRST MEANINGFUL CONTENT
    |
    +---- '[' ----> SCHEMA MODE
    |
    +---- other --> NORMAL MODE
    |
    v
PROCESS CURRENT MODE
    |
    +---- Schema configuration
    |
    +---- Enum
    |
    +---- Schema declaration
    |
    +---- Normal variable
    |
    v
STORE DATA / REPORT ERROR
    |
    v
NEXT LINE
```

---

# 33. Internal Data Containers

The WTemp class currently maintains separate structures for different kinds of information.

Conceptually:

```cpp
data
```

stores parsed runtime values.

```cpp
schema
```

stores schema variable types.

```cpp
declarations
```

stores explicit type declarations.

Other state variables track parser context.

This separation makes it possible to distinguish between:

```text
actual data
```

and:

```text
rules describing data
```

---

# 34. Project Architecture

The project has been divided into multiple files rather than placing the entire system inside `main.cpp`.

The main components include:

```text
main.cpp
WTemp_definition.hpp
WTemp_modification.cpp
WTemp_behaviour.cpp
```

---

# 35. WTemp_definition.hpp

This file contains the main WTemp definitions.

It is responsible for declarations such as:

- `WTemp`
- WTemp modes
- WTemp types
- WTemp value aliases
- function declarations
- internal data structures

The header defines what the WTemp system looks like.

---

# 36. WTemp_modification.cpp

This file contains implementation related to modifying or loading the WTemp system.

The `load()` function is implemented here.

The loader is responsible for:

- opening files
- checking extensions
- resetting state
- reading input
- controlling parser flow

---

# 37. WTemp_behaviour.cpp

This file contains parser behavior and helper logic.

Examples include:

- comment processing
- type handling
- parsing behavior
- error reporting
- syntax-related behavior

Separating behavior from the main definitions keeps the project easier to maintain.

---

# 38. main.cpp

`main.cpp` is the application entry point.

It can use WTemp without needing to know all the internal parsing details.

Example:

```cpp
#include "WTemp_definition.hpp"

int main()
{
    WTemp wtemp;

    wtemp.load("sample/file.wtemp");

    const int* age =
        wtemp.get<int>("age");

    const std::string* name =
        wtemp.get<std::string>("name");

    return 0;
}
```

The application uses the WTemp engine as a library-like component.

---

# 39. Building the Project

With the current MSYS2 MinGW64 environment, the project can be compiled using:

```powershell
g++ main.cpp WTemp_modification.cpp WTemp_behaviour.cpp -o wtemp.exe
```

Then run:

```powershell
./wtemp.exe
```

---

# 40. Development Environment

The project is currently developed using:

```text
Windows
PowerShell
MSYS2 MinGW64
g++
```

The compiler is:

```text
g++.exe
```

The WTemp project itself is written in C++.

---

# 41. Design Philosophy

WTemp follows several important principles.

## Human-readable

A WTemp file should be understandable by a human without needing special software.

Example:

```wtemp
name = "Dozie"
age = 32
active = true
```

---

## Explicit

The syntax should clearly communicate what the data means.

Schema:

```wtemp
age = integer
```

Configuration:

```wtemp
age = (
type = integer
default = 18
)
```

Data:

```wtemp
age = 32
```

Each has a different purpose.

---

## Strict

Invalid syntax should not silently become valid data.

The parser should report errors rather than guessing what the author intended.

---

## Extensible

The parser is being designed so additional features can be added later.

Potential future features include:

- arrays
- objects
- nested structures
- richer enum validation
- default-value application
- schema-to-data validation
- required fields
- nullable values
- constraints
- file editing
- variable deletion
- saving changes back to `.wtemp`
- better error codes
- improved parser diagnostics

---

# 42. WTemp Is More Than a File Format

WTemp should be understood as a small data language.

It has:

```text
syntax
types
values
schemas
configuration
enums
comments
parser states
validation
errors
runtime access
```

That means the project is closer to a small domain-specific language (DSL) than a simple text-file format.

The `.wtemp` extension is the file representation of that language.

The C++ `WTemp` class is the engine that understands the language.

---

# 43. Current Language Concepts

The current WTemp language can be viewed as having these major concepts:

```text
COMMENT
VARIABLE
VALUE
TYPE
SCHEMA
SCHEMA VARIABLE
SCHEMA CONFIGURATION
CONFIGURATION PROPERTY
ENUM
DEFAULT
PARSER STATE
ERROR
```

Each concept has a specific responsibility.

---

# 44. Example of the Three Main Layers

A useful way to understand WTemp is to separate it into three layers.

## Layer 1: Data

```wtemp
name = "Dozie"
age = 32
active = true
```

This is actual application data.

## Layer 2: Schema

```wtemp
[
name = string
age = integer
active = boolean
]
```

This describes what the data should look like.

## Layer 3: Configuration

```wtemp
[
name = (
type = string
default = "Dozie"
)

age = (
type = integer
default = 18
)
]
```

This describes additional rules for a schema variable.

---

# 45. Parser State Model

The parser should always know what context it is currently in.

For example:

```text
Normal
Schema
Schema Configuration
Enum
```

The parser does not interpret every line independently.

It interprets the line according to the current state.

For example:

```wtemp
)
```

means different things depending on state.

This is one of the most important architectural decisions in WTemp.

---

# 46. Why State Must Be Reset

When a configuration closes:

```wtemp
userName = (
type = string
)
```

the parser must reset:

```text
schemaConfigurationStarted = false
activeSchemaVariable = ""
enumStarted = false
```

when appropriate.

Otherwise the next configuration:

```wtemp
role = (
...
)
```

could incorrectly inherit the previous configuration's state.

The parser's current implementation explicitly handles configuration closing so multiple configurations can exist independently.

---

# 47. Example With Multiple Configurations

This is a valid example of the intended configuration structure:

```wtemp
[
userName = (
type = string
default = "Dozie"
enum(
"Dozie"
"james"
"chris"
)
)

role = (
type = string
default = "user"
enum(
"admin"
"user"
"guest"
)
)

brave = (
type = boolean
default = true
)
]
```

The parser should process this as three separate configurations:

```text
userName
role
brave
```

not as one giant configuration.

---

# 48. Current Project Status

WTemp currently has a working foundation for:

- `.wtemp` file loading
- file extension validation
- line-by-line parsing
- comment processing
- normal values
- strings
- integers
- floating-point values
- booleans
- `yes` / `no` booleans
- runtime data retrieval
- schema mode
- schema declarations
- schema configurations
- configuration properties
- default properties
- enum state
- multiline enums
- single-line enums
- duplicate detection
- incomplete-string detection
- error reporting
- parser state management

The project is still under active development.

---

# 49. Long-Term Vision

The long-term goal of WTemp is to become a complete custom data-definition and data-management system.

The intended progression is:

```text
Basic parser
      |
      v
Typed data
      |
      v
Schema
      |
      v
Schema configuration
      |
      v
Enums and defaults
      |
      v
Validation
      |
      v
Runtime data management
      |
      v
Editing
      |
      v
Saving
      |
      v
Complete WTemp data engine
```

The end goal is a system where developers can define, load, validate, access, modify, and save structured application data using WTemp.

---

# 50. Summary

WTemp is a custom C++ data language and file format built around `.wtemp` files.

It provides:

```text
Human-readable syntax
Custom data types
Runtime values
Schemas
Schema configurations
Defaults
Enums
Comments
Validation
Duplicate detection
Error reporting
Runtime access
State-driven parsing
```

The fundamental idea is simple:

```text
.wtemp file
     |
     v
 WTemp parser
     |
     +---- syntax
     +---- comments
     +---- schema
     +---- configuration
     +---- enum
     +---- validation
     |
     v
 Internal C++ data
     |
     v
 Application
```

WTemp is therefore not just a replacement for JSON.

It is a custom, extensible data language and C++ engine whose syntax and behavior are defined by the WTemp project itself.

---

# 51. Example Complete WTemp File

The following example demonstrates the major concepts currently supported by the project:

```wtemp
##usersData.wtemp
# sample for checking
if our file actually works #

[
userName = (
type = string
default = "Dozie"
enum(
"Dozie"
"james"
"chris"
)
)

role = (
type = string
default = "user"
enum(
"admin"
"user"
"guest"
)
)

fullname = string
balance = integer
verified = boolean
married = boolean

brave = (
type = boolean
default = true
enum(
"Dozie"
"james"
"chris"
)
)

real = (
default = true
)
]
```

This file demonstrates:

- comments
- schema mode
- simple schema declarations
- schema configurations
- configuration properties
- default values
- enums
- multiline enums
- multiple independent configurations
- boolean configuration
- numeric schema types
- string schema types

---

# WTemp Project Definition

**WTemp is a custom, human-readable data language and C++ runtime engine for defining, storing, parsing, validating, and accessing structured application data through `.wtemp` files.**

It combines a custom file syntax with a state-driven parser, a type system, schemas, configurable schema variables, enums, defaults, error handling, and runtime data access.

The project is designed to grow from a simple file parser into a complete custom data-management system.
