#include <iostream>
#include <string>
#include <cctype>
#include <fstream>

enum class TokenType
{
    RETURN,
    SEMICOLON,
    LPAREN,
    RPAREN,
    LBRACE,
    RBRACE,
    WHILE,
    TRUE,
    FALSE,
    IDENTIFIER,
    INTEGER,
    OPERATOR,
    TOKEN_EOF
};

struct Token
{
    TokenType type;
    std::string value;
};

std::string tokenTypeToString(TokenType type)
{
    switch (type)
    {
    case TokenType::RETURN:
        return "RETURN";
    case TokenType::SEMICOLON:
        return "SEMICOLON";
    case TokenType::LPAREN:
        return "LPAREN";
    case TokenType::RPAREN:
        return "RPAREN";
    case TokenType::WHILE:
        return "WHILE";
    case TokenType::TRUE:
        return "TRUE";
    case TokenType::FALSE:
        return "FALSE";
    case TokenType::IDENTIFIER:
        return "IDENTIFIER";
    case TokenType::INTEGER:
        return "INTEGER";
    case TokenType::OPERATOR:
        return "OPERATOR";
    case TokenType::TOKEN_EOF:
        return "TOKEN_EOF";
    case TokenType::LBRACE:
        return "LBRACE";
    case TokenType::RBRACE:
        return "RBRACE";
    default:
        return "UNKNOWN";
    }
}

class Lexer
{
    size_t pos;
    std::string source;

public:
    Lexer(const std::string &source) : source(source), pos(0) {}

    Token getNextToken()
    {
        while (pos < source.size())
        {
            char currentChar = source[pos];

            if (std::isspace(currentChar))
            {
                pos++;
                continue;
            }

            if (std::isalpha(currentChar))
            {
                std::string word;
                while (pos < source.size() && (std::isalpha(source[pos]) || std::isdigit(source[pos])))
                {
                    word += source[pos];
                    pos++;
                }

                if (word == "return")
                    return Token{TokenType::RETURN, word};
                if (word == "while")
                    return Token{TokenType::WHILE, word};
                if (word == "true")
                    return Token{TokenType::TRUE, word};
                if (word == "false")
                    return Token{TokenType::FALSE, word};

                return Token{TokenType::IDENTIFIER, word};
            }
            else if (std::isdigit(currentChar))
            {
                std::string number;
                while (pos < source.size() && std::isdigit(source[pos]))
                {
                    number += source[pos];
                    pos++;
                }
                return Token{TokenType::INTEGER, number};
            }
            else if (currentChar == ';')
            {
                pos++;
                return Token{TokenType::SEMICOLON, ";"};
            }
            else if (currentChar == '(')
            {
                pos++;
                return Token{TokenType::LPAREN, "("};
            }
            else if (currentChar == ')')
            {
                pos++;
                return Token{TokenType::RPAREN, ")"};
            }
            else if (currentChar == '{')
            {
                pos++;
                return Token{TokenType::LBRACE, "{"};
            }
            else if (currentChar == '}')
            {
                pos++;
                return Token{TokenType::RBRACE, "}"};
            }
            else if (currentChar == '+' || currentChar == '-' || currentChar == '*' || currentChar == '/')
            {
                std::string op(1, currentChar);
                pos++;
                return Token{TokenType::OPERATOR, op};
            }
            else if (currentChar == '=' || currentChar == '!' || currentChar == '<' || currentChar == '>')
            {
                std::string op(1, currentChar);
                if (pos + 1 < source.size() && source[pos + 1] == '=')
                {
                    op += '=';
                    pos++;
                }
                pos++;
                return Token{TokenType::OPERATOR, op};
            }

            pos++;
        }

        return Token{TokenType::TOKEN_EOF, ""};
    }
};

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        std::cerr << "Usage: " << argv[0] << " <source_file_path>" << std::endl;
        return 1;
    }

    std::ifstream file(argv[1]);
    if (!file.is_open())
    {
        std::cerr << "Error opening file: " << argv[1] << std::endl;
        return 1;
    }

    std::string source((std::istreambuf_iterator<char>(file)),
                       std::istreambuf_iterator<char>());
    file.close();

    Lexer lexer(source);
    Token t = lexer.getNextToken();

    while (t.type != TokenType::TOKEN_EOF)
    {
        std::cout << "Token: " << tokenTypeToString(t.type)
                  << ", Value: " << t.value << std::endl;
        t = lexer.getNextToken();
    }

    return 0;
}