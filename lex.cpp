// lexical_analyzer.cpp
#include <bits/stdc++.h>
using namespace std;

bool isNumber(const string &s) {
    if (s.empty()) return false;
    for (char c : s) if (!isdigit((unsigned char)c)) return false;
    return true;
}

bool isIdentifier(const string &s) {
    if (s.empty()) return false;
    if (!(isalpha((unsigned char)s[0]) || s[0] == '_')) return false;
    for (int i = 1; i < s.size(); ++i) {
        if (!(isalnum((unsigned char)s[i]) || s[i] == '_')) return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "Enter the input code:\n";
    string input;
    if (!getline(cin, input)) return 0;

    // keyword and operator lists (same as Java example)
    vector<string> keywords = {"int","float","if","else","while","for","do","return","break",
                               "char","double"};
    vector<string> operators = {"+","-","*","/","=","==","++","--","<",">","<=",">="};

    unordered_set<string> keywordSet(keywords.begin(), keywords.end());
    unordered_set<string> operatorSet(operators.begin(), operators.end());

    // delimiters we want to treat as separate tokens (spaces also act as token boundaries)
    string delimiters = " +-*/=;(){}<>,";
    unordered_set<char> delimSet;
    for (char d : delimiters) delimSet.insert(d);

    cout << "\n--- Lexical Analysis Output ---\n";

    int i = 0, n = input.size();
    while (i < n) {
        // skip whitespace
        if (isspace((unsigned char)input[i])) { ++i; continue; }

        // If current char is one of the delimiter chars, handle it specially
        if (delimSet.count(input[i])) {
            // Try two-char operator first (like ==, <=, >=, ++, --)
            if (i + 1 < n) {
                string two = string() + input[i] + input[i+1];
                if (operatorSet.count(two)) {
                    cout << two << " \u2192 Operator\n"; // arrow
                    i += 2;
                    continue;
                }
            }

            string one(1, input[i]);

            // single-char operator?
            if (operatorSet.count(one)) {
                cout << one << " \u2192 Operator\n";
            } else if (one == ";") {
                cout << one << " \u2192 Semicolon\n";
            } else if (one == "(") {
                cout << one << " \u2192 Left Parenthesis\n";
            } else if (one == ")") {
                cout << one << " \u2192 Right Parenthesis\n";
            } else if (one == "{") {
                cout << one << " \u2192 Left Brace\n";
            } else if (one == "}") {
                cout << one << " \u2192 Right Brace\n";
            } else if (one == ",") {
                cout << one << " \u2192 Comma\n";
            } else if (one == ".") {
                cout << one << " \u2192 Dot\n";
            } else {
                // This covers cases like a standalone '+' if not in operatorSet (rare)
                cout << one << " \u2192 Unknown Symbol\n";
            }
            ++i;
            continue;
        }

        // Otherwise consume a continuous token until next delimiter or whitespace
        int j = i;
        while (j < n && !isspace((unsigned char)input[j]) && !delimSet.count(input[j])) ++j;
        string token = input.substr(i, j - i);

        if (keywordSet.count(token)) {
            cout << token << " \u2192 Keyword\n";
        } else if (operatorSet.count(token)) {
            cout << token << " \u2192 Operator\n";
        } else if (isNumber(token)) {
            cout << token << " \u2192 Number\n";
        } else if (isIdentifier(token)) {
            cout << token << " \u2192 Identifier\n";
        } else {
            cout << token << " \u2192 Unknown Symbol\n";
        }

        i = j;
    }

    return 0;
}