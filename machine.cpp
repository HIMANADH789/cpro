#include <bits/stdc++.h>
using namespace std;

void genArithmetic(const string &expr) {
    stack<char> ops;
    int tempCounter = 1;

    for (int i = 0; i < expr.size(); ++i) {
        char c = expr[i];

        // ignore spaces
        if (isspace((unsigned char)c)) continue;

        if (isalnum((unsigned char)c)) {
            // operand -> emit LOAD
            cout << "LOAD " << c << '\n';
        }
        else if (c == '+' || c == '-' || c == '*' || c == '/') {
            // push operator
            ops.push(c);
        }
        else if (c == ')') {
            // on closing parenthesis, pop an operator and emit it
            if (ops.empty()) {
                cerr << "Warning: closing ')' with no matching operator\n";
                continue;
            }
            char op = ops.top(); ops.pop();

            if (op == '+') cout << "ADD\n";
            else if (op == '-') cout << "SUB\n";
            else if (op == '*') cout << "MUL\n";
            else if (op == '/') cout << "DIV\n";
            else cout << "UNK_OP " << op << '\n';

            cout << "STORE t" << tempCounter++ << '\n';
        }
        else if (c == '(') {
            // opening parenthesis — no direct action in this simple scheme
            continue;
        }
        else {
            cerr << "Warning: ignoring unknown character '" << c << "'\n";
        }
    }

    // Flush remaining operators (if any)
    while (!ops.empty()) {
        char op = ops.top(); ops.pop();

        if (op == '+') cout << "ADD\n";
        else if (op == '-') cout << "SUB\n";
        else if (op == '*') cout << "MUL\n";
        else if (op == '/') cout << "DIV\n";
        else cout << "UNK_OP " << op << '\n';

        cout << "STORE t" << tempCounter++ << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "Enter arithmetic expression (example: (a+b)*c ):\n";
    string expr;
    if (!getline(cin, expr)) return 0;

    cout << "\n--- GENERATED MACHINE CODE ---\n";
    genArithmetic(expr);
    return 0;
}