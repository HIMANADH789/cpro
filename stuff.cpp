#include <bits/stdc++.h>
using namespace std;

// ---------- Bit stuffing ----------
string bitStuff(const string &bits) {
    // Validate input contains only '0' and '1'
    for (char c : bits) if (c != '0' && c != '1') return "ERROR: input must be a bit string (0/1 only)";

    string out;
    int countOnes = 0;
    for (char b : bits) {
        out.push_back(b);
        if (b == '1') {
            countOnes++;
            if (countOnes == 5) {
                // insert a '0' after five consecutive '1's
                out.push_back('0');
                countOnes = 0; // reset (some protocols reset after stuffing)
            }
        } else {
            countOnes = 0;
        }
    }
    return out;
}

string bitDestuff(const string &stuffed) {
    // Validate
    for (char c : stuffed) if (c != '0' && c != '1') return "ERROR: input must be a bit string (0/1 only)";

    string out;
    int countOnes = 0;
    for (size_t i = 0; i < stuffed.size(); ++i) {
        char b = stuffed[i];
        if (b == '1') {
            out.push_back('1');
            countOnes++;
            if (countOnes == 5) {
                // next bit MUST be stuffed '0' (if present) — skip it
                if (i + 1 < stuffed.size() && stuffed[i+1] == '0') {
                    i++; // skip stuffed zero
                }
                countOnes = 0;
            }
        } else { // b == '0'
            out.push_back('0');
            countOnes = 0;
        }
    }
    return out;
}

// ---------- Character (byte) stuffing ----------
string charStuff(const string &payload, char FLAG, char ESC) {
    string out;
    out.push_back(FLAG); // frame start
    for (char c : payload) {
        if (c == FLAG || c == ESC) {
            out.push_back(ESC); // insert escape before the byte
        }
        out.push_back(c);
    }
    out.push_back(FLAG); // frame end
    return out;
}

string charDestuff(const string &frame, char FLAG, char ESC) {
    // minimal validation: frame must start and end with FLAG
    if (frame.size() < 2 || frame.front() != FLAG || frame.back() != FLAG) {
        return "ERROR: frame must start and end with FLAG character";
    }
    string out;
    // iterate between the two flags
    for (size_t i = 1; i + 1 < frame.size(); ++i) {
        char c = frame[i];
        if (c == ESC) {
            // ESC should prefix one char — copy the next char literally if present
            if (i + 1 < frame.size() - 1) { // ensure next char is not closing FLAG
                out.push_back(frame[i+1]);
                i++; // skip the next char as we've consumed it
            } else {
                return "ERROR: escape at end of frame or before closing FLAG";
            }
        } else {
            out.push_back(c);
        }
    }
    return out;
}

// ---------- User interface ----------
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        cout << "\nChoose operation:\n";
        cout << "1) Bit stuffing\n";
        cout << "2) Character (byte) stuffing\n";
        cout << "3) Exit\n";
        cout << "Enter choice: ";
        int choice;
        if (!(cin >> choice)) return 0;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 1) {
            cout << "\n-- BIT STUFFING --\n";
            cout << "Enter bit string (only 0 and 1):\n";
            string bits;
            getline(cin, bits);

            // Stamp example frame delimiting (optional) — many protocols use flags like 01111110
            cout << "1) Stuff\n2) Destuff\nChoose: ";
            int op; cin >> op; cin.ignore();
            if (op == 1) {
                string stuffed = bitStuff(bits);
                cout << "\nStuffed bit string:\n" << stuffed << "\n";
            } else {
                string dest = bitDestuff(bits);
                cout << "\nDestuffed bit string:\n" << dest << "\n";
            }

        } else if (choice == 2) {
            cout << "\n-- CHARACTER (BYTE) STUFFING --\n";
            cout << "Enter payload string (can contain any characters):\n";
            string payload;
            getline(cin, payload);

            cout << "Enter FLAG character (frame delimiter). Example: ~ or #\n";
            char FLAG;
            cin >> FLAG;
            cin.ignore();

            cout << "Enter ESC character (escape). Example: '\\' or @\n";
            char ESC;
            cin >> ESC;
            cin.ignore();

            cout << "1) Stuff (create frame)\n2) Destuff (extract payload from frame)\nChoose: ";
            int op; cin >> op; cin.ignore();

            if (op == 1) {
                string frame = charStuff(payload, FLAG, ESC);
                // For visibility, show non-printables escaped as hex
                cout << "\nStuffed frame (as-is):\n" << frame << "\n";
                // Also print hex codes for clarity
                cout << "Stuffed frame (hex codes): ";
                for (unsigned char c : frame) {
                    cout << hex << setw(2) << setfill('0') << (int)c << " ";
                }
                cout << dec << setfill(' ') << "\n";
            } else {
                cout << "Enter the framed string (including FLAG at ends):\n";
                string frame;
                getline(cin, frame);
                string extracted = charDestuff(frame, FLAG, ESC);
                cout << "\nExtracted payload:\n" << extracted << "\n";
            }

        } else {
            cout << "Goodbye.\n";
            break;
        }
    }
    return 0;
}