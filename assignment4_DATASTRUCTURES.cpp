#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <chrono>
#include <algorithm>
#include <iomanip>
#include <sstream>

using namespace std;
using namespace chrono;

string textData;

struct Result {
    string algo;
    string pattern;
    vector<int> positions;
    int comparisons;
    double timeTaken;
};

void line() {
    cout << "--------------------------------------------------\n";
}

string markText(string text, vector<int> pos, int len) {

    vector<bool> marked(text.size(), false);

    for (int p : pos) {
        for (int i = p; i < p + len && i < text.size(); i++) {
            marked[i] = true;
        }
    }

    string result;
    bool inside = false;

    for (int i = 0; i < text.size(); i++) {

        if (marked[i] && !inside) {
            result += "[";
            inside = true;
        }

        if (!marked[i] && inside) {
            result += "]";
            inside = false;
        }

        result += text[i];
    }

    if (inside)
        result += "]";

    return result;
}
void printResult(Result r) {
    line();
    cout << "Algorithm: " << r.algo << "\n";
    cout << "Pattern: " << r.pattern << "\n";
    cout << "Matches: " << r.positions.size() << "\n";
    cout << "Comparisons: " << r.comparisons << "\n";
    cout << fixed << setprecision(4);
    cout << "Time: " << r.timeTaken << " ms\n";

    if (!r.positions.empty()) {
        cout << "Positions: ";
        for (int x : r.positions)
            cout << x << " ";
        cout << "\n";

        cout << "Highlighted Text:\n";
        cout << markText(textData, r.positions, r.pattern.size()) << "\n";
    }
    else {
        cout << "No match found\n";
    }

    line();
}

Result boyerMoore(string text, string pat) {
    Result r;
    r.algo = "Boyer Moore";
    r.pattern = pat;
    r.comparisons = 0;

    int n = text.size();
    int m = pat.size();

    auto start = high_resolution_clock::now();

    unordered_map<char, int> bad;

    for (int i = 0; i < m; i++)
        bad[pat[i]] = i;

    int shift = 0;

    while (shift <= n - m) {
        int j = m - 1;

        while (j >= 0 && pat[j] == text[shift + j]) {
            r.comparisons++;
            j--;
        }

        if (j < 0) {
            r.positions.push_back(shift);
            shift++;
        }
        else {
            r.comparisons++;
            if (bad.find(text[shift + j]) != bad.end())
                shift += max(1, j - bad[text[shift + j]]);
            else
                shift += j + 1;
        }
    }

    auto end = high_resolution_clock::now();

    r.timeTaken = duration<double, milli>(end - start).count();

    return r;
}

Result rabinKarp(string text, string pat) {
    Result r;
    r.algo = "Rabin Karp";
    r.pattern = pat;
    r.comparisons = 0;

    int n = text.size();
    int m = pat.size();

    const int d = 256;
    const int q = 101;

    int h = 1;

    for (int i = 0; i < m - 1; i++)
        h = (h * d) % q;

    int p = 0;
    int t = 0;

    auto start = high_resolution_clock::now();

    for (int i = 0; i < m; i++) {
        p = (d * p + pat[i]) % q;
        t = (d * t + text[i]) % q;
    }

    for (int i = 0; i <= n - m; i++) {

        if (p == t) {
            bool ok = true;

            for (int j = 0; j < m; j++) {
                r.comparisons++;

                if (text[i + j] != pat[j]) {
                    ok = false;
                    break;
                }
            }

            if (ok)
                r.positions.push_back(i);
        }

        if (i < n - m) {
            t = (d * (t - text[i] * h) + text[i + m]) % q;

            if (t < 0)
                t += q;
        }
    }

    auto end = high_resolution_clock::now();

    r.timeTaken = duration<double, milli>(end - start).count();

    return r;
}

void loadFile() {
    string name;

    cout << "Enter file name: ";
    cin.ignore();
    getline(cin, name);

    ifstream file(name);

    if (!file) {
        cout << "Cannot open file\n";
        return;
    }

    stringstream buffer;
    buffer << file.rdbuf();

    textData = buffer.str();

    cout << "File loaded successfully\n";
}

void enterText() {
    cout << "Enter text:\n";

    cin.ignore();
    getline(cin, textData);

    cout << "Text saved\n";
}

void searchAlgo(bool bm) {

    if (textData.empty()) {
        cout << "No text loaded\n";
        return;
    }

    int ch;

    cout << "1. Single Pattern\n";
    cout << "2. Multiple Patterns\n";
    cout << "Choice: ";
    cin >> ch;

    cin.ignore();

    vector<string> patterns;

    if (ch == 1) {
        string p;
        cout << "Enter pattern: ";
        getline(cin, p);
        patterns.push_back(p);
    }
    else {
        cout << "Enter patterns (empty line to stop):\n";

        while (true) {
            string p;
            getline(cin, p);

            if (p.empty())
                break;

            patterns.push_back(p);
        }
    }

    for (string p : patterns) {

        Result r;

        if (bm)
            r = boyerMoore(textData, p);
        else
            r = rabinKarp(textData, p);

        printResult(r);
    }
}

void compare() {

    if (textData.empty()) {
        cout << "No text loaded\n";
        return;
    }

    string pat;

    cout << "Enter pattern: ";
    cin.ignore();
    getline(cin, pat);

    Result bm = boyerMoore(textData, pat);
    Result rk = rabinKarp(textData, pat);

    line();

    cout << left;
    cout << setw(20) << "Metric"
         << setw(15) << "Boyer Moore"
         << setw(15) << "Rabin Karp" << "\n";

    line();

    cout << setw(20) << "Matches"
         << setw(15) << bm.positions.size()
         << setw(15) << rk.positions.size() << "\n";

    cout << setw(20) << "Comparisons"
         << setw(15) << bm.comparisons
         << setw(15) << rk.comparisons << "\n";

    cout << setw(20) << "Time"
         << setw(15) << bm.timeTaken
         << setw(15) << rk.timeTaken << "\n";

    line();
}

void menu() {
    cout << "\n";
    cout << "1. Load File\n";
    cout << "2. Enter Text\n";
    cout << "3. Boyer Moore Search\n";
    cout << "4. Rabin Karp Search\n";
    cout << "5. Compare Algorithms\n";
    cout << "6. Exit\n";
    cout << "Choice: ";
}

int main() {

    int choice;

    do {

        menu();

        cin >> choice;

        cout << "\n";

        switch (choice) {

        case 1:
            loadFile();
            break;

        case 2:
            enterText();
            break;

        case 3:
            searchAlgo(true);
            break;

        case 4:
            searchAlgo(false);
            break;

        case 5:
            compare();
            break;

        case 6:
            cout << "Program Ended\n";
            break;

        default:
            cout << "Invalid choice\n";
        }

    } while (choice != 6);

    return 0;
}