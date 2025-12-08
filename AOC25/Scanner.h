#include <string>
#include <vector>
#include <fstream>
#include <sstream>

class Scanner
{
public:
    Scanner(const std::string &input);
    Scanner(const std::string &input, const bool &openFile);

    bool finished();
    char scanChar();
    int scanInt();
    uint scanUInt();

private:
    size_t idx;
    size_t len;
    std::string stream;

    void advance();
    char peek();
    char pop();

    void consumeWhitespace();
};

static bool isDigit(const char &c)
{
    return (c >= '0' && c <= '9');
}

void Scanner::advance()
{
    if (finished())
        return;
    idx++;
}
char Scanner::peek()
{
    return stream[idx];
}

char Scanner::pop()
{
    char cur = stream[idx];
    advance();
    return cur;
}

void Scanner::consumeWhitespace()
{
    while (!finished() && (peek() == ' ' || peek() == '\n'))
    {
        advance();
    }
}

char Scanner::scanChar()
{
    consumeWhitespace();
    if (finished())
        return '\0';

    return pop();
}

uint Scanner::scanUInt()
{
    consumeWhitespace();
    uint val = 0;
    while (!finished() && isDigit(peek()))
    {
        val = (val * 10) + (pop() - '0');
    }
    return val;
}

bool Scanner::finished()
{
    return idx >= len;
}

Scanner::Scanner(const std::string &input) : stream(input)
{
    idx = 0;
    len = input.size();
}

Scanner::Scanner(const std::string &input, const bool &openFile)
{
    if (!openFile)
    {
        stream = input;
        idx = 0;
        len = input.size();
        return;
    }

    std::ifstream i(input);
    std::stringstream buffer;
    buffer << i.rdbuf();
    stream = buffer.str();
    idx = 0;
    len = stream.size();
    i.close();
}