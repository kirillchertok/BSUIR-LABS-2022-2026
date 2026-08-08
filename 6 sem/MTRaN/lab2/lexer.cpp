#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <cctype>
#include <iomanip>
#include <algorithm>

using namespace std;

enum TokenType
{
    IDENTIFIER,
    CONSTANT,
    KEYWORD,
    OPERATOR,
    DELIMITER,
    STRING_LITERAL,
    MODULE_DECL,
    EXPORT_DECL,
    RECORD_DECL,
    MACRO_DEF,
    ERROR
};

struct Token
{
    TokenType type;
    std::string value;
    int line;
    int number;
    std::string description;
};

class ErlangLexer
{
private:
    const unordered_map<string, string> keyword_descriptions = {
        {"fun", "function definition"},
        {"end", "end of block"},
        {"case", "case statement"},
        {"of", "case branch"},
        {"if", "conditional statement"},
        {"true", "boolean true"},
        {"false", "boolean false"},
        {"receive", "message handling"},
        {"after", "timeout handling"},
        {"spawn", "process creation"},
        {"send", "message sending"},
        {"self", "current process"},
        {"module", "module definition"},
        {"export", "function export"},
        {"and", "logical and"},
        {"or", "logical or"},
        {"not", "logical not"},
        {"when", "guard clause"},
        {"record", "record definition"},
        {"define", "macro definition"}};

    const unordered_map<string, string> operator_descriptions = {
        {"+", "addition"},
        {"-", "subtraction"},
        {"*", "multiplication"},
        {"/", "division"},
        {"=", "assignment"},
        {"==", "equality"},
        {"/=", "inequality"},
        {"<", "less than"},
        {">", "greater than"},
        {"<=", "less than or equal"},
        {">=", "greater than or equal"},
        {"->", "arrow"},
        {"::", "type specification"},
        {":", "function calling"},
        {"++", "list concatenation"},
        {"--", "list subtraction"},
        {"=:=", "exact equality"},
        {"=/=", "exact inequality"},
        {"andalso", "logical and"},
        {"orelse", "logical or"},
        {"#", "record access"}};

    const unordered_map<string, string> delimiter_descriptions = {
        {"(", "left parenthesis"},
        {")", "right parenthesis"},
        {"{", "left brace"},
        {"}", "right brace"},
        {"[", "left bracket"},
        {"]", "right bracket"},
        {",", "comma"},
        {";", "semicolon"},
        {".", "dot"},
        {"|", "pipe"},
        {"#", "record operator"}};

    int token_counter = 1;

    bool isAlpha(char ch)
    {
        return isalpha(ch) || ch == '_';
    }

    bool isDigit(char ch)
    {
        return isdigit(ch);
    }

    bool isValidIdentifier(const string &value)
    {
        if (value.empty() || !isAlpha(value[0]))
            return false;
        for (char ch : value)
        {
            if (!isAlpha(ch) && !isDigit(ch))
                return false;
        }
        return true;
    }

    bool isValidStringLiteral(const string &value)
    {
        for (size_t i = 0; i < value.size(); i++)
        {
            if ((value[i] == '\'' || value[i] == '\\') && (i == 0 || value[i - 1] != '\\'))
            {
                return false;
            }
        }
        return true;
    }

    bool isValidNumberLiteral(const string &value)
    {
        bool has_dot = false;
        for (char ch : value)
        {
            if (!isDigit(ch) && ch != '.')
                return false;
            if (ch == '.')
            {
                if (has_dot)
                    return false;
                has_dot = true;
            }
        }
        return true;
    }

    bool isAtom(const string &value)
    {
        return !value.empty() && value[0] == '\'' && value.back() == '\'';
    }

public:
    vector<Token> tokenize(const string &input)
    {
        vector<Token> tokens;
        int line = 1;
        size_t i = 0;

        while (i < input.size())
        {
            char ch = input[i];

            if (isspace(ch))
            {
                if (ch == '\n')
                    line++;
                i++;
                continue;
            }

            if (ch == '%')
            {
                while (i < input.size() && input[i] != '\n')
                {
                    i++;
                }
                continue;
            }

            if (ch == '"')
            {
                string value;
                i++;
                while (i < input.size() && input[i] != '"')
                {
                    if (input[i] == '\\' && i + 1 < input.size() && input[i + 1] == '"')
                    {
                        value += '"';
                        i += 2;
                    }
                    else
                    {
                        value += input[i];
                        i++;
                    }
                }
                if (i < input.size() && input[i] == '"')
                {
                    i++;
                    tokens.push_back({STRING_LITERAL, value, line, token_counter++, "string literal"});
                }
                else
                {
                    tokens.push_back({ERROR, "Unterminated \"", line, token_counter++, "error"});
                }
                continue;
            }

            if (ch == '\'')
            {
                string value;
                i++;
                while (i < input.size() && input[i] != '\'')
                {
                    if (input[i] == '\\' && i + 1 < input.size() && input[i + 1] == '\'')
                    {
                        value += '\'';
                        i += 2;
                    }
                    else
                    {
                        value += input[i];
                        i++;
                    }
                }
                if (i < input.size() && input[i] == '\'')
                {
                    i++;
                    tokens.push_back({CONSTANT, value, line, token_counter++, "atom"});
                }
                else
                {
                    tokens.push_back({ERROR, "Unterminated '", line, token_counter++, "error"});
                }
                continue;
            }

            if (i + 1 < input.size())
            {
                string two_char_op = string(1, ch) + input[i + 1];
                if (operator_descriptions.find(two_char_op) != operator_descriptions.end())
                {
                    tokens.push_back({OPERATOR, two_char_op, line, token_counter++, operator_descriptions.at(two_char_op)});
                    i += 2;
                    continue;
                }
            }

            if (i + 2 < input.size() && ch == '-' && input[i + 1] == 'm' && input[i + 2] == 'o')
            {
                i += 7; // Skip "-module"
                tokens.push_back({MODULE_DECL, "-module", line, token_counter++, "module declaration"});
                continue;
            }

            if (i + 2 < input.size() && ch == '-' && input[i + 1] == 'e' && input[i + 2] == 'x')
            {
                i += 7; // Skip "-export"
                tokens.push_back({EXPORT_DECL, "-export", line, token_counter++, "export declaration"});
                continue;
            }

            if (i + 2 < input.size() && ch == '-' && input[i + 1] == 'r' && input[i + 2] == 'e')
            {
                i += 7; // Skip "-record"
                tokens.push_back({RECORD_DECL, "-record", line, token_counter++, "record declaration"});
                continue;
            }

            if (i + 2 < input.size() && ch == '-' && input[i + 1] == 'd' && input[i + 2] == 'e')
            {
                i += 7; // Skip "-define"
                tokens.push_back({MACRO_DEF, "-define", line, token_counter++, "macro definition"});
                continue;
            }

            if (isAlpha(ch))
            {
                string value;
                while (i < input.size() && (isAlpha(input[i]) || isDigit(input[i])))
                {
                    value += input[i];
                    i++;
                }

                if (keyword_descriptions.find(value) != keyword_descriptions.end())
                {
                    tokens.push_back({KEYWORD, value, line, token_counter++, keyword_descriptions.at(value)});
                }
                else if (isValidIdentifier(value))
                {
                    tokens.push_back({IDENTIFIER, value, line, token_counter++, "identifier"});
                }
                else
                {
                    tokens.push_back({ERROR, value, line, token_counter++, "invalid identifier"});
                }
                continue;
            }

            if (isDigit(ch))
            {
                string value;
                while (i < input.size() && (isDigit(input[i]) || input[i] == '.'))
                {
                    value += input[i];
                    i++;
                }
                if (isValidNumberLiteral(value))
                {
                    string description = (value.find('.') != string::npos) ? "floating point number" : "integer";
                    tokens.push_back({CONSTANT, value, line, token_counter++, description});
                }
                else
                {
                    tokens.push_back({ERROR, value, line, token_counter++, "invalid number"});
                }
                continue;
            }

            string single_char(1, ch);
            if (operator_descriptions.find(single_char) != operator_descriptions.end())
            {
                tokens.push_back({OPERATOR, single_char, line, token_counter++, operator_descriptions.at(single_char)});
                i++;
                continue;
            }
            if (delimiter_descriptions.find(single_char) != delimiter_descriptions.end())
            {
                tokens.push_back({DELIMITER, single_char, line, token_counter++, delimiter_descriptions.at(single_char)});
                i++;
                continue;
            }

            tokens.push_back({ERROR, single_char, line, token_counter++, "unknown symbol"});
            i++;
        }

        return tokens;
    }

    void printTable(const std::vector<Token> &tokens, const std::string &title, TokenType type)
    {
        std::cout << "+----------------+------------------+-------------------------------+" << std::endl;
        std::cout << "| " << std::setw(14) << title << " Table" << std::endl;
        std::cout << "+----------------+------------------+-------------------------------+" << std::endl;
        std::cout << "| Token Number   | Token Value      | Description                   |" << std::endl;
        std::cout << "+----------------+------------------+-------------------------------+" << std::endl;

        for (const auto &token : tokens)
        {
            if (token.type == type || (type == CONSTANT && token.type == STRING_LITERAL))
            {
                std::cout << "| " << std::setw(14) << token.number << " | "
                          << std::setw(16) << (token.value.length() > 16 ? token.value.substr(0, 13) + "..." : token.value) << " | "
                          << std::setw(29) << (token.description.length() > 29 ? token.description.substr(0, 26) + "..." : token.description) << " |" << std::endl;
            }
        }

        std::cout << "+----------------+------------------+-------------------------------+" << std::endl;
        std::cout << std::endl;
    }
};