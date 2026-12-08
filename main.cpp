// ============================================================================
//  TERMTRAINER  -  a console flashcard trainer for university terms
//  Programming I  -  Course Project
//  Computers and Information Technology, Innovation University
//  ---------------------------------------------------------------------------
//  The problem: exams are in English, and a student has to be able to write a
//  definition from memory. Reading a sheet again does not prove anything.
//
//  What this program does:
//    - it loads terms and definitions from terms.txt (term | definition)
//    - it asks a term and the student types the definition
//    - the answer is compared with the stored one, ignoring capitals,
//      punctuation and extra spaces
//    - every answer is counted, so the terms the student keeps missing are
//      asked FIRST in the next session, and they come back once more at the
//      end of the same session (a second chance)
//    - progress is saved to progress.txt, so it survives between runs
//
//  Concepts used: welcome message, numbered menu, switch with case/break/default,
//  do-while, for loops, nested for loops, if/else if/else, a nested if with &&,
//  logical operators (&&, ||, !), named constants, functions, arrays, structs,
//  string handling, two calculations (accuracy %, weakness score), input
//  validation with a retry, file input and output.
// ============================================================================

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cctype>
#include <cstdlib>
#include <limits>

using namespace std;

// ---------------------------------------------------------------------------
// 1) CONSTANTS  -  every limit and file name in one place
// ---------------------------------------------------------------------------
const int    MAX_TERMS     = 60;    // how many terms the bank can hold
const int    MAX_LEN       = 200;   // longest term or definition we accept
const int    MIN_ANSWER    = 2;     // shortest answer we accept (1 letter is a typo)
const int    SESSION_TERMS = 10;    // questions in one practice session
const int    PASS_MARK     = 60;    // score (%) needed to pass a session
const int    WEAKEST_SHOWN = 3;     // how many weak terms we list
const string TERMS_FILE    = "terms.txt";
const string PROGRESS_FILE = "progress.txt";

// ---------------------------------------------------------------------------
// 2) DATA
// ---------------------------------------------------------------------------
struct Term {
    string term;         // the word to ask, for example "Protocol"
    string definition;   // the answer the student should type
    int    asked;        // how many times it was asked
    int    right;        // how many times the answer was right
    int    wrong;        // how many times it was missed
};

Term terms[MAX_TERMS];
int  termCount = 0;

// ---------------------------------------------------------------------------
// 3) SMALL TEXT HELPERS
// ---------------------------------------------------------------------------
string trim(const string& text) {
    int start = 0;
    int end = (int)text.size() - 1;
    while (start <= end && isspace((unsigned char)text[start])) start++;
    while (end >= start && isspace((unsigned char)text[end])) end--;
    string result = "";
    for (int i = start; i <= end; i++) result += text[i];
    return result;
}

// lowercase, punctuation becomes a space, extra spaces removed.
// "Volatile  memory!" and "volatile memory" become the same text.
string normalise(const string& text) {
    string lower = "";
    for (int i = 0; i < (int)text.size(); i++) {
        char c = (char)tolower((unsigned char)text[i]);
        if (isalnum((unsigned char)c)) lower += c;
        else lower += ' ';
    }
    string result = "";
    bool lastWasSpace = true;          // true at the start, so leading spaces go
    for (int i = 0; i < (int)lower.size(); i++) {
        if (lower[i] == ' ') {
            if (!lastWasSpace) {
                result += ' ';
                lastWasSpace = true;
            }
        } else {
            result += lower[i];
            lastWasSpace = false;
        }
    }
    if (!result.empty() && result[result.size() - 1] == ' ') result.erase(result.size() - 1);
    return result;
}

bool sameAnswer(const string& given, const string& stored) {
    return normalise(given) == normalise(stored);
}

// ---------------------------------------------------------------------------
// 4) INPUT  -  every function here keeps asking until the input is usable
// ---------------------------------------------------------------------------
int readInt(const string& prompt, int low, int high) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (value >= low && value <= high) return value;   // nested if with &&
            cout << "   [!] " << value << " is out of range. Enter a number from "
                 << low << " to " << high << ".\n";
        } else {
            cout << "   [!] That is not a number. Try again.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// allowSkip = true lets the student type ? to skip a question
string readLine(const string& prompt, int minLen, int maxLen, bool allowSkip) {
    string value;
    while (true) {
        cout << prompt;
        getline(cin, value);
        value = trim(value);
        if (allowSkip && value == "?") return "";
        if ((int)value.size() < minLen) {
            cout << "   [!] Too short. Write at least " << minLen << " characters";
            if (allowSkip) cout << ", or ? to skip";
            cout << ".\n";
            continue;
        }
        if ((int)value.size() > maxLen) {
            cout << "   [!] Too long. Keep it under " << maxLen << " characters.\n";
            continue;
        }
        return value;
    }
}

bool readYesNo(const string& prompt) {
    string answer;
    while (true) {
        cout << prompt;
        getline(cin, answer);
        answer = trim(answer);
        if (answer.size() == 1) {
            char c = (char)tolower((unsigned char)answer[0]);
            if (c == 'y') return true;
            if (c == 'n') return false;
        }
        cout << "   [!] Please answer y (yes) or n (no).\n";
    }
}

void pauseScreen() {
    cout << "\n   Press ENTER to go back to the menu...";
    string dummy;
    getline(cin, dummy);
}

// ---------------------------------------------------------------------------
// 5) FILES  -  terms.txt and progress.txt
// ---------------------------------------------------------------------------
bool loadTerms() {
    ifstream in(TERMS_FILE.c_str());
    if (!in) {
        cout << "  [!] Could not open " << TERMS_FILE
             << ". Keep it in the same folder as the program.\n";
        return false;
    }
    termCount = 0;
    string line;
    while (getline(in, line) && termCount < MAX_TERMS) {
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;      // comment or blank line
        int bar = (int)line.find('|');
        if (bar == (int)string::npos) continue;            // a line with no | is skipped
        string term = trim(line.substr(0, bar));
        string definition = trim(line.substr(bar + 1));
        if (term.empty() || definition.empty()) continue;
        terms[termCount].term = term;
        terms[termCount].definition = definition;
        terms[termCount].asked = 0;
        terms[termCount].right = 0;
        terms[termCount].wrong = 0;
        termCount++;
    }
    in.close();
    return termCount > 0;
}

int findTerm(const string& name) {
    for (int i = 0; i < termCount; i++) {
        if (normalise(terms[i].term) == normalise(name)) return i;
    }
    return -1;
}

void loadProgress() {
    ifstream in(PROGRESS_FILE.c_str());
    if (!in) return;                        // no file yet: everybody starts at zero
    string line;
    while (getline(in, line)) {
        int bar1 = (int)line.find('|');
        if (bar1 == (int)string::npos) continue;
        int bar2 = (int)line.find('|', bar1 + 1);
        if (bar2 == (int)string::npos) continue;
        int bar3 = (int)line.find('|', bar2 + 1);
        if (bar3 == (int)string::npos) continue;
        string name = trim(line.substr(0, bar1));
        int index = findTerm(name);
        if (index == -1) continue;          // a term that was removed from terms.txt
        terms[index].asked = atoi(line.substr(bar1 + 1, bar2 - bar1 - 1).c_str());
        terms[index].right = atoi(line.substr(bar2 + 1, bar3 - bar2 - 1).c_str());
        terms[index].wrong = atoi(line.substr(bar3 + 1).c_str());
    }
    in.close();
}

void saveProgress() {
    ofstream out(PROGRESS_FILE.c_str());
    if (!out) {
        cout << "  [!] Could not save progress to " << PROGRESS_FILE << ".\n";
        return;
    }
    for (int i = 0; i < termCount; i++) {
        out << terms[i].term << "|" << terms[i].asked << "|"
            << terms[i].right << "|" << terms[i].wrong << "\n";
    }
    out.close();
}

// ---------------------------------------------------------------------------
// 6) CALCULATIONS
// ---------------------------------------------------------------------------
// A term missed three times is weaker than a term answered right once.
int weakness(const Term& t) {
    return t.wrong * 3 - t.right;
}

double accuracy(int right, int asked) {
    if (asked == 0) return 0.0;
    return 100.0 * right / asked;
}

// weakest terms first, so the ones he keeps missing come back sooner
int buildOrder(int order[]) {
    for (int i = 0; i < termCount; i++) order[i] = i;
    for (int i = 0; i < termCount - 1; i++) {
        int best = i;
        for (int j = i + 1; j < termCount; j++) {
            if (weakness(terms[order[j]]) > weakness(terms[order[best]])) best = j;
        }
        if (best != i) {
            int temp = order[i];
            order[i] = order[best];
            order[best] = temp;
        }
    }
    return termCount;
}

// ---------------------------------------------------------------------------
// 7) ONE QUESTION
// ---------------------------------------------------------------------------
bool askOne(Term& t, int number, int total) {
    cout << "\n  QUESTION " << number << " / " << total << "\n";
    cout << "  Term: " << t.term << "\n";
    string answer = readLine("  Your definition: ", MIN_ANSWER, MAX_LEN, true);
    t.asked = t.asked + 1;
    if (answer.empty()) {
        t.wrong = t.wrong + 1;
        cout << "  [SKIPPED] The correct definition: " << t.definition << "\n";
        return false;
    }
    if (sameAnswer(answer, t.definition)) {
        t.right = t.right + 1;
        cout << "  [RIGHT] " << t.definition << "\n";
        return true;
    }
    t.wrong = t.wrong + 1;
    cout << "  [WRONG] The correct definition: " << t.definition << "\n";
    return false;
}

// ---------------------------------------------------------------------------
// 8) OPTION 1  -  PRACTISE
// ---------------------------------------------------------------------------
void practise() {
    cout << "\n  --- PRACTISE ---\n";
    if (termCount == 0) {
        cout << "  The term bank is empty. Add a term first (option 2).\n";
        return;
    }
    int order[MAX_TERMS];
    int orderCount = buildOrder(order);

    int asked = 0;
    int right = 0;
    int missed[SESSION_TERMS];
    int missedCount = 0;

    cout << "  Type the definition of each term. Type ? to skip a question.\n";
    cout << "  The weakest terms come first.\n";

    for (int i = 0; i < orderCount && asked < SESSION_TERMS; i++) {
        bool ok = askOne(terms[order[i]], asked + 1, SESSION_TERMS);
        asked++;
        if (ok) right++;
        else if (missedCount < SESSION_TERMS) {
            missed[missedCount] = order[i];
            missedCount++;
        }
    }

    // second chance: the terms missed in this session come back once more
    if (missedCount > 0) {
        cout << "\n  --- SECOND CHANCE: the terms you missed ---\n";
        for (int i = 0; i < missedCount; i++) {
            askOne(terms[missed[i]], i + 1, missedCount);
        }
    }

    double score = accuracy(right, asked);
    cout << "\n  ==============================================================\n";
    cout << "   SESSION RESULT\n";
    cout << "  ==============================================================\n";
    cout << fixed << setprecision(1);
    cout << "  Right answers      : " << right << " of " << asked << "\n";
    cout << "  Score              : " << score << "%\n";
    if (score >= PASS_MARK) {
        cout << "  Status             : PASS - keep these terms warm.\n";
    } else if (score >= PASS_MARK / 2) {
        cout << "  Status             : NOT YET - repeat this session tomorrow.\n";
    } else {
        cout << "  Status             : WEAK - read the definitions again, then practise.\n";
    }

    cout << "\n  Weakest terms in the bank:\n";
    bool listed[MAX_TERMS];
    for (int i = 0; i < termCount; i++) listed[i] = false;
    int shown = 0;
    while (shown < WEAKEST_SHOWN) {
        int pick = -1;
        for (int i = 0; i < termCount; i++) {
            if (listed[i]) continue;
            if (pick == -1 || terms[i].wrong > terms[pick].wrong) pick = i;
        }
        if (pick == -1 || terms[pick].wrong == 0) break;
        cout << "    - " << terms[pick].term << "   (missed "
             << terms[pick].wrong << " time";
        if (terms[pick].wrong != 1) cout << "s";
        cout << ")\n";
        listed[pick] = true;
        shown++;
    }
    if (shown == 0) cout << "    Nothing missed yet. Good start.\n";

    saveProgress();
}

// ---------------------------------------------------------------------------
// 9) OPTION 2  -  ADD A TERM
// ---------------------------------------------------------------------------
void addTerm() {
    cout << "\n  --- ADD A TERM ---\n";
    if (termCount >= MAX_TERMS) {
        cout << "  The bank is full (" << MAX_TERMS << " terms).\n";
        return;
    }
    string term;
    while (true) {
        term = readLine("  New term: ", 2, MAX_LEN, false);
        if ((int)term.find('|') != (int)string::npos) {
            cout << "   [!] The term cannot contain the | character.\n";
            continue;
        }
        if (findTerm(term) != -1) {
            cout << "   [!] That term is already in the bank.\n";
            continue;
        }
        break;
    }

    string definition;
    while (true) {
        definition = readLine("  Its definition: ", 5, MAX_LEN, false);
        if ((int)definition.find('|') != (int)string::npos) {
            cout << "   [!] The definition cannot contain the | character.\n";
            continue;
        }
        break;
    }

    terms[termCount].term = term;
    terms[termCount].definition = definition;
    terms[termCount].asked = 0;
    terms[termCount].right = 0;
    terms[termCount].wrong = 0;
    termCount++;

    ofstream out(TERMS_FILE.c_str(), ios::app);      // add it to the file too
    if (out) {
        out << term << " | " << definition << "\n";
        out.close();
        cout << "  [OK] \"" << term << "\" was added and saved in " << TERMS_FILE << ".\n";
    } else {
        cout << "  [!] The term is in memory but could not be written to "
             << TERMS_FILE << ".\n";
    }
    saveProgress();
}

// ---------------------------------------------------------------------------
// 10) OPTION 3  -  SHOW PROGRESS
// ---------------------------------------------------------------------------
void showProgress() {
    cout << "\n  --- PROGRESS ---\n";
    if (termCount == 0) {
        cout << "  The term bank is empty.\n";
        return;
    }
    cout << "  " << left << setw(34) << "Term" << right
         << setw(7) << "Asked" << setw(7) << "Right" << setw(7) << "Wrong"
         << setw(10) << "Accuracy" << "\n";
    cout << "  " << string(65, '-') << "\n";

    int totalAsked = 0;
    int totalRight = 0;
    for (int i = 0; i < termCount; i++) {
        totalAsked = totalAsked + terms[i].asked;
        totalRight = totalRight + terms[i].right;
        double acc = accuracy(terms[i].right, terms[i].asked);
        string name = terms[i].term;
        if ((int)name.size() > 33) name = name.substr(0, 33);
        cout << "  " << left << setw(34) << name << right
             << setw(7) << terms[i].asked << setw(7) << terms[i].right
             << setw(7) << terms[i].wrong << setw(9) << fixed << setprecision(1)
             << acc << "%\n";
    }
    cout << "  " << string(65, '-') << "\n";
    cout << fixed << setprecision(1);
    cout << "  Overall accuracy : " << accuracy(totalRight, totalAsked) << "%  ("
         << totalRight << " right of " << totalAsked << " answers)\n";

    if (totalAsked == 0) {
        cout << "  Nothing practised yet. Start with option 1.\n";
        return;
    }
    cout << "\n  Terms to practise next (weakest first):\n";
    int order[MAX_TERMS];
    buildOrder(order);
    int shown = 0;
    for (int i = 0; i < termCount && shown < WEAKEST_SHOWN; i++) {
        if (weakness(terms[order[i]]) <= 0) break;
        cout << "    - " << terms[order[i]].term << "   (weakness score "
             << weakness(terms[order[i]]) << ")\n";
        shown++;
    }
    if (shown == 0) cout << "    None. Every term is at zero or better.\n";
}

// ---------------------------------------------------------------------------
// 11) OPTION 4  -  RESET PROGRESS
// ---------------------------------------------------------------------------
void resetProgress() {
    cout << "\n  --- RESET PROGRESS ---\n";
    cout << "  This sets every counter back to zero. The terms themselves stay.\n";
    if (!readYesNo("  Reset all progress? (y/n) : ")) {
        cout << "  Nothing was reset.\n";
        return;
    }
    for (int i = 0; i < termCount; i++) {
        terms[i].asked = 0;
        terms[i].right = 0;
        terms[i].wrong = 0;
    }
    saveProgress();
    cout << "  [OK] All counters are zero again.\n";
}

// ---------------------------------------------------------------------------
// 12) SCREENS
// ---------------------------------------------------------------------------
void printBanner() {
    cout << "\n";
    cout << "  ==============================================================\n";
    cout << "   TERMTRAINER   -   practise your university terms\n";
    cout << "   Programming I Project  |  C++ Console Edition\n";
    cout << "   Your answers stay on this computer\n";
    cout << "  ==============================================================\n";
}

void printMenu() {
    cout << "\n  +----------------------------------------------------------+\n";
    cout << "  |                        MAIN MENU                         |\n";
    cout << "  +----------------------------------------------------------+\n";
    cout << "  |  1 | Practise (10 questions)                             |\n";
    cout << "  |  2 | Add a term                                           |\n";
    cout << "  |  3 | Show progress                                        |\n";
    cout << "  |  4 | Reset progress                                       |\n";
    cout << "  |  0 | Save and exit                                        |\n";
    cout << "  +----------------------------------------------------------+\n";
    cout << "  " << termCount << " terms in the bank  |  pass mark "
         << PASS_MARK << "%\n";
}

// ---------------------------------------------------------------------------
// 13) MAIN  -  do-while keeps the menu running, switch handles the choice
// ---------------------------------------------------------------------------
int main() {
    printBanner();
    if (!loadTerms()) {
        cout << "\n  The program needs " << TERMS_FILE << " next to it. Stopping.\n";
        return 1;
    }
    loadProgress();
    cout << "\n  Welcome. " << termCount << " terms are loaded from "
         << TERMS_FILE << ".\n";

    int choice;
    do {
        printMenu();
        choice = readInt("\n  Enter your choice: ", 0, 4);

        switch (choice) {
            case 1:
                practise();
                pauseScreen();
                break;
            case 2:
                addTerm();
                pauseScreen();
                break;
            case 3:
                showProgress();
                pauseScreen();
                break;
            case 4:
                resetProgress();
                pauseScreen();
                break;
            case 0:
                saveProgress();
                cout << "\n  Progress saved in " << PROGRESS_FILE << ". Goodbye!\n\n";
                break;
            default:
                cout << "  [!] Invalid choice.\n";
                break;
        }
    } while (choice != 0);

    return 0;
}
