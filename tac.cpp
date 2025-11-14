// tac_simple.cpp
// Compile: g++ -std=c++17 tac_simple.cpp -o tac_simple
#include <bits/stdc++.h>
using namespace std;

int tempCounter = 1;
string newTemp() { return "t" + to_string(tempCounter++); }

// generate TAC for expr, push instructions to tac vector, return name (temp or direct)
string generate(const string &expr, vector<string> &tac) {
    string s = expr;
    // trim spaces
    s.erase(remove_if(s.begin(), s.end(), ::isspace), s.end());
    int n = (int)s.size();

    // If single token (variable or number)
    bool isSingleToken = true;
    if (n == 0) return "";
    for (char c : s) {
        if (!isalnum((unsigned char)c) && c != '_') { isSingleToken = false; break; }
    }
    if (isSingleToken) return s;

    // find lowest-precedence operator at top-level (not inside parentheses)
    // first + and - from right to left
    int bal = 0;
    for (int i = n - 1; i >= 0; --i) {
        char c = s[i];
        if (c == ')') ++bal;
        else if (c == '(') --bal;
        if (bal == 0 && (c == '+' || c == '-')) {
            string left = s.substr(0, i);
            string right = s.substr(i + 1);
            string l = generate(left, tac);
            string r = generate(right, tac);
            string temp = newTemp();
            tac.push_back(temp + " = " + l + " " + c + " " + r);
            return temp;
        }
    }
    // then * and / from right to left
    bal = 0;
    for (int i = n - 1; i >= 0; --i) {
        char c = s[i];
        if (c == ')') ++bal;
        else if (c == '(') --bal;
        if (bal == 0 && (c == '*' || c == '/')) {
            string left = s.substr(0, i);
            string right = s.substr(i + 1);
            string l = generate(left, tac);
            string r = generate(right, tac);
            string temp = newTemp();
            tac.push_back(temp + " = " + l + " " + c + " " + r);
            return temp;
        }
    }
    // remove outer parentheses if present
    if (s.front() == '(' && s.back() == ')') {
        // verify matching parentheses
        int b = 0; bool ok = true;
        for (int i = 0; i < n; ++i) {
            if (s[i] == '(') ++b;
            else if (s[i] == ')') --b;
            if (b == 0 && i < n-1) { ok = false; break; }
        }
        if (ok) return generate(s.substr(1, n-2), tac);
    }
    // fallback: return expression itself
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "Enter expression (e.g., a=b+c*d): ";
    string line;
    if (!getline(cin, line)) return 0;
    // remove spaces
    line.erase(remove_if(line.begin(), line.end(), ::isspace), line.end());
    if (line.empty()) return 0;

    // split at first '='
    auto pos = line.find('=');
    if (pos == string::npos) {
        cerr << "Invalid input: missing '='\n";
        return 1;
    }
    string lhs = line.substr(0, pos);
    string rhs = line.substr(pos + 1);

    vector<string> tac;
    string finalTemp = generate(rhs, tac);
    // final assignment
    tac.push_back(lhs + " = " + finalTemp);

    cout << "\nThree Address Code:\n";
    for (auto &t : tac) cout << t << "\n";
    return 0;
}