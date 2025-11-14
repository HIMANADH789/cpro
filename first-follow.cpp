// first_follow.cpp
// Compile: g++ -std=c++17 first_follow.cpp -o first_follow
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "Enter number of productions: ";
    int n;
    if (!(cin >> n)) return 0;
    string dummy; getline(cin, dummy); // consume newline

    vector<string> prod(n);
    cout << "Enter productions (like E=TX or X=+TX or X=#):\n";
    for (int i = 0; i < n; ++i) {
        getline(cin, prod[i]);
        // remove spaces
        
    }

    // collect nonterminals (LHS uppercase letters)
    set<char> nonterminals;
    for (auto &p : prod) {
        if (!p.empty() && isupper((unsigned char)p[0])) nonterminals.insert(p[0]);
    }

    // helper: determine if symbol is non-terminal (uppercase)
    auto isNonTerm = [](char c){ return isupper((unsigned char)c); };

    // FIRST: map char -> set<char> (char '#' means epsilon)
    unordered_map<char, set<char>> FIRST;
    // initialize FIRST for terminals implicitly empty

    // iterative fixpoint algorithm for FIRST
    bool changed = true;
    while (changed) {
        changed = false;
        for (auto &p : prod) {
            if (p.size() < 3) continue; // must be A=...
            char A = p[0];
            string rhs = p.substr(2);
            // if rhs is epsilon '#'
            if (!rhs.empty() && rhs[0] == '#') {
                if (FIRST[A].insert('#').second) changed = true;
                continue;
            }

            bool allNullable = true;
            for (int i = 0; i < rhs.size(); ++i) {
                char X = rhs[i];
                if (!isNonTerm(X)) {
                    // terminal -> add to FIRST(A)
                    if (FIRST[A].insert(X).second) changed = true;
                    allNullable = false;
                    break;
                } else {
                    // non-terminal -> add FIRST(X) \ {#} to FIRST(A)
                    for (char t : FIRST[X]) {
                        if (t != '#') {
                            if (FIRST[A].insert(t).second) changed = true;
                        }
                    }
                    // if X doesn't derive epsilon then stop
                    if (FIRST[X].count('#') == 0) {
                        allNullable = false;
                        break;
                    }
                    // else continue to next symbol
                }
            }
            if (allNullable) {
                if (FIRST[A].insert('#').second) changed = true;
            }
        }
    }

    // FOLLOW: map char -> set<char>, $ represented by '$'
    unordered_map<char, set<char>> FOLLOW;
    // start symbol is LHS of first production
    if (!prod.empty() && !prod[0].empty()) {
        char start = prod[0][0];
        FOLLOW[start].insert('$');
    }

    // iterative fixpoint algorithm for FOLLOW
    changed = true;
    while (changed) {
        changed = false;
        for (auto &p : prod) {
            if (p.size() < 3) continue;
            char A = p[0];
            string rhs = p.substr(2);
            for (int i = 0; i < (int)rhs.size(); ++i) {
                char B = rhs[i];
                if (!isNonTerm(B)) continue;
                // compute FIRST of beta = rhs[i+1 ...]
                bool betaAllNullable = true;
                set<char> firstBeta;
                for (int j = i+1; j < (int)rhs.size(); ++j) {
                    char Y = rhs[j];
                    if (!isNonTerm(Y)) {
                        firstBeta.insert(Y);
                        betaAllNullable = false;
                        break;
                    } else {
                        for (char t : FIRST[Y]) {
                            if (t != '#') firstBeta.insert(t);
                        }
                        if (FIRST[Y].count('#') == 0) { betaAllNullable = false; break; }
                    }
                }
                // if beta is empty, then betaAllNullable stays true
                // add FIRST(beta)\{#} to FOLLOW(B)
                for (char t : firstBeta) {
                    if (FOLLOW[B].insert(t).second) changed = true;
                }
                // if beta is nullable (or empty), add FOLLOW(A) to FOLLOW(B)
                if (betaAllNullable) {
                    for (char t : FOLLOW[A]) {
                        if (FOLLOW[B].insert(t).second) changed = true;
                    }
                }
            }
        }
    }

    // Print FIRST sets
    cout << "\n--- FIRST sets ---\n";
    for (char A : nonterminals) {
        cout << "FIRST(" << A << ") = { ";
        if (FIRST.count(A)) {
            bool first = true;
            for (char t : FIRST[A]) {
                if (!first) cout << ", ";
                cout << t;
                first = false;
            }
        }
        cout << " }\n";
    }

    // Print FOLLOW sets
    cout << "\n--- FOLLOW sets ---\n";
    for (char A : nonterminals) {
        cout << "FOLLOW(" << A << ") = { ";
        if (FOLLOW.count(A)) {
            bool first = true;
            for (char t : FOLLOW[A]) {
                if (!first) cout << ", ";
                cout << t;
                first = false;
            }
        }
        cout << " }\n";
    }

    return 0;
}