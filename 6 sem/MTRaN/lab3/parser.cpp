#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <cctype>
#include <memory>
#include <algorithm>
#include "../lab2/lexer.cpp"

using namespace std;

struct TreeNode
{
    string value;
    string type;
    int line;
    vector<shared_ptr<TreeNode>> children;

    TreeNode(string val, string typ, int lin) : value(val), type(typ), line(lin) {}
};

class ErlangParser
{
private:
    vector<Token> tokens;
    size_t current = 0;

    bool isAtEnd() { return current >= tokens.size(); }
    Token peek() { return isAtEnd() ? Token{ERROR, "", 0, 0, "EOF"} : tokens[current]; }
    Token previous() { return tokens[current - 1]; }
    bool check(TokenType type) { return !isAtEnd() && tokens[current].type == type; }
    bool checkValue(const string &value) { return tokens[current].value == value; }

    Token advance()
    {
        if (!isAtEnd())
            current++;
        return previous();
    }

    bool match(TokenType type)
    {
        if (check(type))
        {
            advance();
            return true;
        }
        return false;
    }

    bool matchValue(const string &value)
    {
        if (checkValue(value))
        {
            advance();
            return true;
        }
        return false;
    }

    void consume(TokenType type, const string &message)
    {
        if (check(type))
        {
            advance();
            return;
        }
        error(message);
    }

    void consumeValue(const string &value, const string &message)
    {
        if (checkValue(value))
        {
            advance();
            return;
        }
        error(message);
    }

    void error(const string &message)
    {
        cerr << "Error at line " << peek().line << ": " << message << endl;
        throw std::runtime_error("");
    }

    shared_ptr<TreeNode> parseModule()
    {
        auto node = make_shared<TreeNode>("module", "MODULE", peek().line);
        consumeValue("-module", "Expected module declaration");
        consumeValue("(", "Expected '(' after -module");
        if (match(IDENTIFIER))
        {
            node->children.push_back(make_shared<TreeNode>(previous().value, "MODULE_NAME", peek().line));
        }
        consumeValue(")", "Expected ')' after module name");
        consumeValue(".", "Expected '.' after module declaration");
        return node;
    }

    shared_ptr<TreeNode> parseExport()
    {
        auto node = make_shared<TreeNode>("export", "EXPORT", peek().line);
        consumeValue("-export", "Expected export declaration");
        consumeValue("(", "Expected '(' after -export");
        consumeValue("[", "Expected '[' after -export");

        while (!checkValue("]"))
        {
            node->children.push_back(parseFunctionSignature());

            if (!checkValue("]"))
            {
                consumeValue(",", "Expected ',' between exports");
            }
        }

        consumeValue("]", "Expected ']' after exports");
        consumeValue(")", "Expected ')' after ']' in export");
        consumeValue(".", "Expected '.' after export declaration");
        return node;
    }

    shared_ptr<TreeNode> parseFunctionSignature()
    {
        auto node = make_shared<TreeNode>("signature", "FUNCTION_SIGNATURE", peek().line);

        if (match(IDENTIFIER))
        {
            node->children.push_back(make_shared<TreeNode>(previous().value, "FUNCTION_NAME", peek().line));
        }
        else
        {
            error("Expected function name in export");
        }

        consumeValue("/", "Expected '/' in function signature");

        if (match(CONSTANT))
        {
            node->children.push_back(make_shared<TreeNode>(previous().value, "ARITY", peek().line));
        }
        else
        {
            error("Expected arity in function signature");
        }

        return node;
    }

    shared_ptr<TreeNode> parseRecord()
    {
        auto node = make_shared<TreeNode>("record", "RECORD", peek().line);
        consumeValue("-record", "Expected record declaration");
        consumeValue("(", "Expected '(' after -record");

        if (match(IDENTIFIER))
        {
            node->children.push_back(make_shared<TreeNode>(previous().value, "RECORD_NAME", peek().line));
        }
        else
        {
            error("Expected record name");
        }

        consumeValue(",", "Expected ',' after record name");
        consumeValue("{", "Expected '{' in record definition");

        while (!checkValue("}"))
        {
            if (match(IDENTIFIER))
            {
                node->children.push_back(make_shared<TreeNode>(previous().value, "FIELD_NAME", peek().line));
            }
            else
            {
                error("Expected field name in record");
            }

            if (!checkValue("}"))
            {
                consumeValue(",", "Expected ',' between record fields");
            }
        }

        consumeValue("}", "Expected '}' in record definition");
        consumeValue(")", "Expected ')' after record definition");
        consumeValue(".", "Expected '.' after record declaration");
        return node;
    }

    shared_ptr<TreeNode> parseMacro()
    {
        auto node = make_shared<TreeNode>("macro", "MACRO", peek().line);
        consumeValue("-define", "Expected macro definition");
        consumeValue("(", "Expected '(' after -define");

        if (match(IDENTIFIER))
        {
            node->children.push_back(make_shared<TreeNode>(previous().value, "MACRO_NAME", peek().line));
        }
        else
        {
            error("Expected macro name");
        }

        consumeValue(",", "Expected ',' after macro name");
        node->children.push_back(parseExpression());
        consumeValue(")", "Expected ')' after macro definition");
        consumeValue(".", "Expected '.' after macro definition");
        return node;
    }

    shared_ptr<TreeNode> parseFunction()
    {
        auto node = make_shared<TreeNode>("function", "FUNCTION", peek().line);

        if (match(IDENTIFIER))
        {
            node->children.push_back(make_shared<TreeNode>(previous().value, "FUNCTION_NAME", peek().line));
        }
        else
        {
            error("Expected function name");
        }
        consumeValue("(", "Expected '(' after function name");
        node->children.push_back(parseArguments());
        consumeValue(")", "Expected ')' after arguments");

        consumeValue("->", "Expected '->' after function arguments or guard");

        while (!isAtEnd() && !checkValue("."))
        {
            if (checkValue(";") || checkValue(","))
            {
                advance();
                continue;
            }

            auto expr = parseExpression();
            if (expr)
                node->children.push_back(expr);
        }

        consumeValue(".", "Expected '.' after function body");
        return node;
    }

    shared_ptr<TreeNode> parseArguments()
    {
        auto node = make_shared<TreeNode>("args", "ARGUMENTS", peek().line);
        while (!checkValue(")"))
        {
            node->children.push_back(parseExpression());
            if (!checkValue(")"))
            {
                consumeValue(",", "Expected ',' between arguments");
            }
        }
        return node;
    }

    shared_ptr<TreeNode> parseExpression()
    {
        if (checkValue(";"))
        {
            advance();
            return nullptr;
        }

        if (checkValue("if"))
            return parseIf();
        if (checkValue("case"))
            return parseCase();
        if (checkValue("{"))
            return parseTuple();
        if (checkValue("["))
            return parseList();
        if (checkValue("#"))
            return parseRecordAccess();

        auto expr = parseAssignment();

        // Обработка доступа к полям записи: Person#person.age
        while (true)
        {
            if (matchValue("#"))
            {
                auto recordAccess = make_shared<TreeNode>("#", "RECORD_ACCESS", peek().line);
                auto recordPart = parseRecordAccess(true);
                recordAccess->children.push_back(recordPart);
                recordAccess->children.push_back(expr);

                // Обработка точки и имени поля
                if (matchValue("."))
                {
                    if (match(IDENTIFIER))
                    {
                        auto fieldAccess = make_shared<TreeNode>(".", "FIELD_ACCESS", peek().line);
                        fieldAccess->children.push_back(recordAccess);
                        fieldAccess->children.push_back(make_shared<TreeNode>(previous().value, "FIELD_NAME", peek().line));
                        expr = fieldAccess;
                    }
                    else
                    {
                        error("Expected field name after '.'");
                    }
                }
                else
                {
                    expr = recordAccess;
                }
            }
            else
            {
                break;
            }
        }

        return expr;
    }

    shared_ptr<TreeNode> parseRecordAccess(bool crutch)
    {
        if (match(IDENTIFIER))
        {
            return make_shared<TreeNode>(previous().value, "RECORD_NAME", peek().line);
        }
        else
        {
            error("Expected record name after '#'");
        }

        return nullptr;
    }

    shared_ptr<TreeNode> parseRecordAccess()
    {
        auto node = make_shared<TreeNode>("#", "RECORD_ACCESS", peek().line);
        consumeValue("#", "Expected '#' for record access");

        if (match(IDENTIFIER))
        {
            node->children.push_back(make_shared<TreeNode>(previous().value, "RECORD_NAME", peek().line));
            if (checkValue("{"))
            {
                auto tuple = parseTuple();
                node->children.push_back(tuple);
            }
        }
        else
        {
            error("Expected record name after '#'");
        }

        return node;
    }

    shared_ptr<TreeNode> parseAssignment()
    {
        auto left = parseLogicalOr();

        if (matchValue("="))
        {
            auto node = make_shared<TreeNode>("=", "ASSIGNMENT", peek().line);
            node->children.push_back(left);
            node->children.push_back(parseExpression());
            return node;
        }

        return left;
    }

    shared_ptr<TreeNode> parseLogicalOr()
    {
        auto left = parseLogicalAnd();

        while (matchValue("or") || matchValue("orelse"))
        {
            auto node = make_shared<TreeNode>(previous().value, "LOGICAL_OR", peek().line);
            node->children.push_back(left);
            node->children.push_back(parseLogicalAnd());
            left = node;
        }

        return left;
    }

    shared_ptr<TreeNode> parseLogicalAnd()
    {
        auto left = parseComparison();

        while (matchValue("and") || matchValue("andalso"))
        {
            auto node = make_shared<TreeNode>(previous().value, "LOGICAL_AND", peek().line);
            node->children.push_back(left);
            node->children.push_back(parseComparison());
            left = node;
        }

        return left;
    }

    shared_ptr<TreeNode> parseComparison()
    {
        auto left = parseTerm();

        while (check(OPERATOR) &&
               peek().value != "=" &&
               peek().value != ")" &&
               peek().value != "->" &&
               (peek().value == "==" || peek().value == "/=" ||
                peek().value == "<" || peek().value == ">" ||
                peek().value == "<=" || peek().value == ">=" ||
                peek().value == "=:=" || peek().value == "=/="))
        {
            auto op = advance();
            auto node = make_shared<TreeNode>(op.value, "COMPARISON", peek().line);
            node->children.push_back(left);
            node->children.push_back(parseTerm());
            left = node;
        }

        return left;
    }

    shared_ptr<TreeNode> parseTerm()
    {
        auto left = parseFactor();

        while (check(OPERATOR) &&
               peek().value != "=" &&
               peek().value != ")" &&
               peek().value != "->" &&
               (peek().value == "+" || peek().value == "-"))
        {
            auto op = advance();
            auto node = make_shared<TreeNode>(op.value, "TERM", peek().line);
            node->children.push_back(left);
            node->children.push_back(parseFactor());
            left = node;
        }

        return left;
    }

    shared_ptr<TreeNode> parseFactor()
    {
        auto left = parseUnary();

        while (check(OPERATOR) &&
               peek().value != "=" &&
               peek().value != ")" &&
               peek().value != "->" &&
               (peek().value == "*" || peek().value == "/"))
        {
            auto op = advance();
            auto node = make_shared<TreeNode>(op.value, "FACTOR", peek().line);
            node->children.push_back(left);
            node->children.push_back(parseUnary());
            left = node;
        }

        return left;
    }

    shared_ptr<TreeNode> parseUnary()
    {
        if (matchValue("-") || matchValue("not"))
        {
            auto node = make_shared<TreeNode>(previous().value, "UNARY", peek().line);
            node->children.push_back(parsePrimary());
            return node;
        }
        return parsePrimary();
    }

    shared_ptr<TreeNode> parsePrimary()
    {
        if (match(IDENTIFIER))
        {
            auto id = previous().value;

            if (matchValue(":") && match(IDENTIFIER))
            {
                auto module_call = make_shared<TreeNode>("call", "MODULE_FUNCTION_CALL", peek().line);
                module_call->children.push_back(make_shared<TreeNode>(id, "MODULE_NAME", peek().line));
                module_call->children.push_back(make_shared<TreeNode>(previous().value, "FUNCTION_NAME", peek().line));

                consumeValue("(", "Expected '(' after module:function");
                module_call->children.push_back(parseArguments());
                consumeValue(")", "Expected ')' after arguments");

                return module_call;
            }

            if (checkValue("("))
            {
                return parseFunctionCall(id);
            }

            return make_shared<TreeNode>(id, "IDENTIFIER", peek().line);
        }
        if (match(CONSTANT))
        {
            return make_shared<TreeNode>(previous().value, "CONSTANT", peek().line);
        }
        if (match(STRING_LITERAL))
        {
            return make_shared<TreeNode>(previous().value, "STRING_LITERAL", peek().line);
        }
        if (matchValue("("))
        {
            auto expr = parseExpression();
            consumeValue(")", "Expected ')' after expression");
            auto node = make_shared<TreeNode>("()", "GROUP", peek().line);
            node->children.push_back(expr);
            return node;
        }
        if (matchValue("true") || matchValue("false"))
        {
            return make_shared<TreeNode>(previous().value, "BOOLEAN", peek().line);
        }

        error("Unexpected token: " + peek().value);
        return nullptr;
    }

    shared_ptr<TreeNode> parseFunctionCall(const string &func_name)
    {
        auto node = make_shared<TreeNode>("call", "FUNCTION_CALL", peek().line);
        node->children.push_back(make_shared<TreeNode>(func_name, "FUNCTION_NAME", peek().line));

        consumeValue("(", "Expected '(' after function name");
        node->children.push_back(parseArguments());
        consumeValue(")", "Expected ')' after arguments");

        return node;
    }

    shared_ptr<TreeNode> parseIf()
    {
        auto node = make_shared<TreeNode>("if", "IF", peek().line);
        consumeValue("if", "Expected 'if'");

        while (!checkValue("end"))
        {
            auto clause = make_shared<TreeNode>("clause", "IF_CLAUSE", peek().line);

            auto condition = make_shared<TreeNode>("condition", "IF_CONDITION", peek().line);

            while (!checkValue("->"))
            {
                condition->children.push_back(parseExpression());
            }

            clause->children.push_back(condition);
            consumeValue("->", "Expected '->' after if condition");

            while (!checkValue(";") && !checkValue("end"))
            {
                if (checkValue(";") || checkValue("end"))
                    break;
                auto expr = parseExpression();
                if (expr)
                    clause->children.push_back(expr);
            }

            node->children.push_back(clause);
            if (matchValue(";"))
                continue;
        }

        consumeValue("end", "Expected 'end' after if clauses");
        return node;
    }

    shared_ptr<TreeNode> parseCase()
    {
        auto node = make_shared<TreeNode>("case", "CASE", peek().line);
        consumeValue("case", "Expected 'case'");

        node->children.push_back(parseExpression());
        consumeValue("of", "Expected 'of' after case expression");

        while (!checkValue("end"))
        {
            auto clause = make_shared<TreeNode>("clause", "CASE_CLAUSE", peek().line);

            clause->children.push_back(parseExpression());
            consumeValue("->", "Expected '->' after case pattern");

            while (!checkValue(";") && !checkValue("end"))
            {
                clause->children.push_back(parseExpression());
            }

            node->children.push_back(clause);
            if (matchValue(";"))
                continue;
        }

        consumeValue("end", "Expected 'end' after case clauses");
        return node;
    }

    shared_ptr<TreeNode> parseTuple()
    {
        auto node = make_shared<TreeNode>("{}", "TUPLE", peek().line);
        consumeValue("{", "Expected '{'");

        while (!checkValue("}"))
        {
            node->children.push_back(parseExpression());
            if (!checkValue("}"))
            {
                consumeValue(",", "Expected ',' between tuple elements");
            }
        }

        consumeValue("}", "Expected '}'");
        return node;
    }

    shared_ptr<TreeNode> parseList()
    {
        auto node = make_shared<TreeNode>("[]", "LIST", peek().line);
        consumeValue("[", "Expected '['");

        while (!checkValue("]"))
        {
            node->children.push_back(parseExpression());
            if (!checkValue("]"))
            {
                consumeValue(",", "Expected ',' between list elements");
            }
        }

        consumeValue("]", "Expected ']'");
        return node;
    }

public:
    shared_ptr<TreeNode> parse(const vector<Token> &input_tokens)
    {
        tokens = input_tokens;
        current = 0;

        auto program = make_shared<TreeNode>("program", "PROGRAM", peek().line);

        while (!isAtEnd())
        {
            try
            {
                if (checkValue("-module"))
                {
                    program->children.push_back(parseModule());
                }
                else if (checkValue("-export"))
                {
                    program->children.push_back(parseExport());
                }
                else if (checkValue("-record"))
                {
                    program->children.push_back(parseRecord());
                }
                else if (checkValue("-define"))
                {
                    program->children.push_back(parseMacro());
                }
                else if (match(IDENTIFIER) && checkValue("("))
                {
                    current--;
                    program->children.push_back(parseFunction());
                }
                else
                {
                    program->children.push_back(parseExpression());
                }

                if (matchValue("."))
                    continue;
            }
            catch (exception e)
            {
                return nullptr;
            }
        }

        return program;
    }

    void printTree(const shared_ptr<TreeNode> &node, int depth = 0)
    {
        if (!node)
            return;

        for (int i = 0; i < depth; i++)
        {
            cout << "  ";
        }

        cout << node->type << ": " << node->value << endl;

        for (const auto &child : node->children)
        {
            printTree(child, depth + 1);
        }
    }
};