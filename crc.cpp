#include <bits/stdc++.h>
using namespace std;

string findXor(string a, string b) {
    int n = b.length();
    string res = "";
    for (int i = 1; i < n; i++) {
        if (a[i] == b[i])
            res += "0";
        else
            res += "1";
    }
    return res;
}

string mod2div(string dividend, string divisor) {
    int pick = divisor.length();
    string tmp = dividend.substr(0, pick);
    int n = dividend.length();

    while (pick < n) {
        if (tmp[0] == '1')
            tmp = findXor(divisor, tmp) + dividend[pick];
        else
            tmp = findXor(string(pick, '0'), tmp) + dividend[pick];
        pick++;
    }

    if (tmp[0] == '1')
        tmp = findXor(divisor, tmp);
    else
        tmp = findXor(string(pick, '0'), tmp);

    return tmp;
}

string encodeData(string data, string key) {
    int keylen = key.length();
    string appended_data = data + string(keylen - 1, '0');
    string remainder = mod2div(appended_data, key);
    string codeword = data + remainder;
    return codeword;
}

bool receiver(string code, string key) {
    string rem = mod2div(code, key);
    return (rem.find('1') == string::npos) ? 1 : 0;
}

int main() {
    string data, key;

    cout << "Sender side:\n";
    cout << "Enter data & key: ";
    cin >> data >> key;

    string code = encodeData(data, key);
    cout << "Encoded data: " << code << endl;

    cout << "\nReceiver side:\n";
    if (receiver(code, key))
        cout << "Data is correct (No errors detected)" << endl;
    else
        cout << "Data is incorrect (Error detected)" << endl;

    return 0;
}
