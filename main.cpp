#include <iostream>
#include <algorithm>
#include <chrono>
#include <iomanip>

#include "DSList.h"
#include "DSStack.h"
#include "DSVector.h"

using namespace std;
using namespace chrono;

bool check_brackets(const string &input_file);
bool checkUsingVector(const string &input_file);

int main(int argc, char **argv)
{
    // ./check_brackets ../test_data/test.h
    cout << "__________________________STACK___________________________" << endl;
    auto start_total = high_resolution_clock::now(); // start timer for total time
    for (int i = 1; i < argc; ++i)
    {
        auto start_file = high_resolution_clock::now(); // start timer for each file
        if (check_brackets(argv[i]) == false)
        {
            cout << argv[i] << " - unable to check\n";
        }
        auto end_file = high_resolution_clock::now(); // end timer for each file
        auto duration_file = duration_cast<milliseconds>(end_file - start_file);
        cout << "Time taken for " << argv[i] << ": " << fixed << setprecision(3) << duration_file.count() << " milliseconds\n";
    }

    auto end_total = high_resolution_clock::now(); // end timer for total time
    auto duration_total = duration_cast<milliseconds>(end_total - start_total);
    cout << "Checking all files took " << fixed << setprecision(3) << duration_total.count() << " milliseconds\n";

    cout << "__________________________VECTOR___________________________" << endl;
    auto start_total1 = high_resolution_clock::now(); // start timer for total time
    for (int i = 1; i < argc; ++i)
    {
        auto start_file1 = high_resolution_clock::now(); // start timer for each file
        if (checkUsingVector(argv[i]) == false)
        {
            cout << argv[i] << " - unable to check\n";
        }
        auto end_file1 = high_resolution_clock::now(); // end timer for each file
        auto duration_file1 = duration_cast<milliseconds>(end_file1 - start_file1);
        cout << "Time taken for " << argv[i] << ": " << fixed << setprecision(3) << duration_file1.count() << " milliseconds\n";
    }

    auto end_total1 = high_resolution_clock::now(); // end timer for total time
    auto duration_total1 = duration_cast<milliseconds>(end_total1 - start_total1);
    cout << "Checking all files took " << fixed << setprecision(3) << duration_total1.count() << " milliseconds\n";

    return 0;
}

bool check_brackets(const string &input_file)
{
    ifstream file(input_file);
    if (!file)
    {
        cerr << "Unable to open file " << input_file << endl;
        return false;
    }

    int line_number = 0;
    string line;
    DSStack<char> bracket_stack;
    bool in_single_quote = false;
    bool in_double_quote = false;
    bool in_comment = false;

    while (getline(file, line))
    {
        ++line_number;
        for (size_t i = 0; i < line.size(); i++)
        {
            char ch = line[i];

            if (in_comment)
            {
                if (ch == '*' && line[i + 1] == '/')
                {
                    i++; // skip the closing sequence
                    in_comment = false;
                }
            }
            else if (in_single_quote || in_double_quote)
            {
                if (ch == '\\')
                {
                    i++; // skip the escaped character
                }
                else if ((ch == '\'' && in_single_quote) || (ch == '"' && in_double_quote))
                {
                    in_single_quote = false;
                    in_double_quote = false;
                }
            }
            else
            {
                if (ch == '/')
                {
                    if (line[i + 1] == '/')
                    {
                        break; // skip the rest of the line
                    }
                    else if (line[i + 1] == '*')
                    {
                        i++; // skip the opening sequence
                        in_comment = true;
                    }
                }
                else if (ch == '(' || ch == '[' || ch == '{')
                {
                    bracket_stack.push(ch);
                }
                else if (ch == ')' || ch == ']' || ch == '}')
                {
                    if (bracket_stack.empty())
                    {
                        cerr << input_file << ":" << line_number << ": Bracket mismatch detected" << endl;
                        cerr << "Unexpected " << ch << " encountered." << endl;
                        cerr << "Line " << line_number << ": " << line << endl;
                        return false;
                    }

                    char top = bracket_stack.top();
                    if ((ch == ')' && top == '(') || (ch == ']' && top == '[') || (ch == '}' && top == '{'))
                    {
                        bracket_stack.pop();
                    }
                    else
                    {
                        cerr << input_file << ":" << line_number << ": Bracket mismatch detected" << endl;
                        cerr << "Expected " << (top == '(' ? ')' : (top == '[' ? ']' : '}')) << " but found " << ch << "." << endl;
                        cerr << "Line " << line_number << ": " << line << endl;
                        return false;
                    }
                }
                else if (ch == '\'' && !in_double_quote)
                {
                    in_single_quote = true;
                }
                else if (ch == '"' && !in_single_quote)
                {
                    in_double_quote = true;
                }
            }
        }
    }

    if (!bracket_stack.empty())
    {
        cerr << input_file << ": Bracket mismatch detected" << endl;
        cerr << "Reached end of file, but stack is not empty." << endl;
        return false;
    }

    cout << input_file << ": OK" << endl;
    return true;
}

// in the terminal type `cd build` and then `./check_brackets test_data/*`

bool checkUsingVector(const string &input_file)
{
    ifstream file(input_file);
    if (!file)
    {
        cerr << "Unable to open file " << input_file << endl;
        return false;
    }

    int line_number = 0;
    string line;
    DSVector<char> bracket_stack; // Change from DSStack to DSVector
    bool in_single_quote = false;
    bool in_double_quote = false;
    bool in_comment = false;

    while (getline(file, line))
    {
        ++line_number;
        for (size_t i = 0; i < line.size(); i++)
        {
            char ch = line[i];

            if (in_comment)
            {
                if (ch == '*' && line[i + 1] == '/')
                {
                    i++; // skip the closing sequence
                    in_comment = false;
                }
            }
            else if (in_single_quote || in_double_quote)
            {
                if (ch == '\\')
                {
                    i++; // skip the escaped character
                }
                else if ((ch == '\'' && in_single_quote) || (ch == '"' && in_double_quote))
                {
                    in_single_quote = false;
                    in_double_quote = false;
                }
            }
            else
            {
                if (ch == '/')
                {
                    if (line[i + 1] == '/')
                    {
                        break; // skip the rest of the line
                    }
                    else if (line[i + 1] == '*')
                    {
                        i++; // skip the opening sequence
                        in_comment = true;
                    }
                }
                else if (ch == '(' || ch == '[' || ch == '{')
                {
                    bracket_stack.push(ch);
                }
                else if (ch == ')' || ch == ']' || ch == '}')
                {
                    if (bracket_stack.empty())
                    {
                        cerr << input_file << ":" << line_number << ": Bracket mismatch detected" << endl;
                        cerr << "Unexpected " << ch << " encountered." << endl;
                        cerr << "Line " << line_number << ": " << line << endl;
                        return false;
                    }

                    char top = bracket_stack.top();
                    if ((ch == ')' && top == '(') || (ch == ']' && top == '[') || (ch == '}' && top == '{'))
                    {
                        bracket_stack.pop();
                    }
                    else
                    {
                        cerr << input_file << ":" << line_number << ": Bracket mismatch detected" << endl;
                        cerr << "Expected " << (top == '(' ? ')' : (top == '[' ? ']' : '}')) << " but found " << ch << "." << endl;
                        cerr << "Line " << line_number << ": " << line << endl;
                        return false;
                    }
                }
                else if (ch == '\'' && !in_double_quote)
                {
                    in_single_quote = true;
                }
                else if (ch == '"' && !in_single_quote)
                {
                    in_double_quote = true;
                }
            }
        }
    }

    if (!bracket_stack.empty())
    {
        cerr << input_file << ": Bracket mismatch detected" << endl;
        cerr << "Reached end of file, but stack is not empty." << endl;
        return false;
    }

    cout << input_file << ": OK" << endl;
    return true;
}