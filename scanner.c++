#include <iostream>
#include <sstream>
#include <unordered_set>
#include <cctype>

using namespace std;

// Reserved keywords
unordered_set<string> keywords = {
    "auto", "break", "case", "char", "const", "continue", "default", "do", "double",
    "else", "enum", "extern", "float", "for", "goto", "if", "inline", "int", "long",
    "register", "restrict", "return", "short", "signed", "sizeof", "static", "struct",
    "switch", "typedef", "union", "unsigned", "void", "volatile", "while", "alignas",
    "alignof", "bool", "catch", "class", "const_cast", "delete", "dynamic_cast",
    "explicit", "export", "false", "friend", "mutable", "namespace", "new", "nullptr",
    "operator", "private", "protected", "public", "reinterpret_cast",
    "static_assert", "static_cast", "template", "this", "thread_local", "throw",
    "true", "try", "typeid", "typename", "using", "virtual", "wchar_t"};

// ✅ Single-character Operators
unordered_set<char> singleOps = {
    '+', '-', '*', '/', '%', '=', '<', '>', '!'};

// ✅ Special characters (NOT operators!)
unordered_set<char> specialChars = {
    '(', ')', '{', '}', '[', ']', ';', ',', ':'};

// Double-Character Operators
unordered_set<string> doubleOps = {
    "==", "<=", ">=", "!=", "&&", "||"};

bool isNumber(const string &s)
{
    for (char c : s)
        if (!isdigit(c))
            return false;
    return !s.empty();
}

bool isIdentifier(const string &s)
{
    if (s.empty() || (!isalpha(s[0]) && s[0] != '_'))
        return false;
    for (char c : s)
        if (!isalnum(c) && c != '_')
            return false;
    return true;
}

int main()
{
    string input;
    cout << "Enter code: ";
    getline(cin, input);

    stringstream ss;
    bool inBlockComment = false;
    string blockComment;

    for (size_t i = 0; i < input.length(); ++i)
    {

        // ✅ Multi-line comment start
        if (!inBlockComment && i + 1 < input.length() &&
            input[i] == '/' && input[i + 1] == '*')
        {
            inBlockComment = true;
            i++;
            continue;
        }

        // ✅ Inside multi-line comment
        if (inBlockComment)
        {
            if (i + 1 < input.length() &&
                input[i] == '*' && input[i + 1] == '/')
            {
                inBlockComment = false;
                cout << "COMMENT (Multi-line): " << blockComment << endl;
                blockComment = "";
                i++;
            }
            else
            {
                blockComment += input[i];
            }
            continue;
        }

        // ✅ Single-line comment detection
        if (i + 1 < input.length() &&
            input[i] == '/' && input[i + 1] == '/')
        {
            cout << "COMMENT: " << input.substr(i + 2) << endl;
            break;
        }

        char c = input[i];

        // ✅ Check for 2-char operators
        if (i + 1 < input.length())
        {
            string op2;
            op2 += c;
            op2 += input[i + 1];

            if (doubleOps.count(op2))
            {
                if (!ss.str().empty())
                {
                    string token = ss.str();
                    if (keywords.count(token))
                        cout << "KEYWORD: " << token << endl;
                    else if (isNumber(token))
                        cout << "NUMBER: " << token << endl;
                    else if (isIdentifier(token))
                        cout << "IDENTIFIER: " << token << endl;
                    else
                        cout << "UNKNOWN: " << token << endl;
                    ss.str("");
                    ss.clear();
                }

                cout << "OPERATOR: " << op2 << endl;
                i++;
                continue;
            }
        }

        if (isspace(c))
        {
            if (!ss.str().empty())
            {
                string token = ss.str();
                if (keywords.count(token))
                    cout << "KEYWORD: " << token << endl;
                else if (isNumber(token))
                    cout << "NUMBER: " << token << endl;
                else if (isIdentifier(token))
                    cout << "IDENTIFIER: " << token << endl;
                else
                    cout << "UNKNOWN: " << token << endl;
                ss.str("");
                ss.clear();
            }
        }
        else if (singleOps.count(c))
        {
            if (!ss.str().empty())
            {
                string token = ss.str();
                if (keywords.count(token))
                    cout << "KEYWORD: " << token << endl;
                else if (isNumber(token))
                    cout << "NUMBER: " << token << endl;
                else if (isIdentifier(token))
                    cout << "IDENTIFIER: " << token << endl;
                else
                    cout << "UNKNOWN: " << token << endl;
                ss.str("");
                ss.clear();
            }
            cout << "OPERATOR: " << c << endl;
        }
        else if (specialChars.count(c))
        {
            if (!ss.str().empty())
            {
                string token = ss.str();
                if (keywords.count(token))
                    cout << "KEYWORD: " << token << endl;
                else if (isNumber(token))
                    cout << "NUMBER: " << token << endl;
                else if (isIdentifier(token))
                    cout << "IDENTIFIER: " << token << endl;
                else
                    cout << "UNKNOWN: " << token << endl;
                ss.str("");
                ss.clear();
            }
            cout << "SPECIAL CHAR: " << c << endl;
        }
        
        else
        {
            ss << c;
        }
    }

    if (!ss.str().empty())
    {
        string token = ss.str();
        if (keywords.count(token))
            cout << "KEYWORD: " << token << endl;
        else if (isNumber(token))
            cout << "NUMBER: " << token << endl;
        else if (isIdentifier(token))
            cout << "IDENTIFIER: " << token << endl;
        else
            cout << "UNKNOWN: " << token << endl;
    }

    return 0;
}
