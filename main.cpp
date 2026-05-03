#include <iostream>
#include <string>
#include <cctype>

enum class TokenType
{
    RETURN,
    NUMBER,
    SEMICOLON,
    TOKEN_EOF
};

struct Token
{
    TokenType type;
    std::string value;
};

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
                while (pos < source.size() && std::isalpha(source[pos]))
                {
                    word += source[pos];
                    pos++;
                }
                if (word == "return")
                    return Token{TokenType::RETURN, word};
            }
            else if (std::isdigit(currentChar))
            {
                std::string number;
                while (pos < source.size() && std::isdigit(source[pos]))
                {
                    number += source[pos];
                    pos++;
                }
                return Token{TokenType::NUMBER, number};
            }
            else if (currentChar == ';')
            {
                pos++;
                return Token{TokenType::SEMICOLON, ";"};
            }
            pos++;
        }

        return Token{TokenType::TOKEN_EOF, ""};
    }
};

int main()
{
    std::string source = "return 0;";
    Lexer lexer(source);

    Token t = lexer.getNextToken();
    while (t.type != TokenType::TOKEN_EOF)
    {
        std::cout << "Token: " << t.value << std::endl;
        t = lexer.getNextToken();
    }
    return 0;
}