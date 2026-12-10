// Campus Snack Advisor
// A nutrition-based vending recommender for university students.

#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>
#include <cstring>
#include <cctype>
#include <cstdlib>
using namespace std;

// ---------- Constants ----------
const int MAX_SNACKS = 16;
const int MAX_HISTORY = 10;
const int DAYS = 7;
const char* const REPORT_FILE = "weekly_report.txt";
const char* const DAY_NAMES[DAYS] = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};

// ---------- Structure ----------
struct Snack {
    char name[40];
    char category[12];   // fruit, dairy, nuts, protein, other
    int calories;
    int sugar;           // grams
    int protein;         // grams
    int price;           // PKR
};

// ---------- Array of snacks ----------
Snack snacks[MAX_SNACKS] = {
    {"Apple",             "fruit",    95, 19,  0,  80},
    {"Banana",            "fruit",   105, 14,  1,  60},
    {"Orange",            "fruit",    62, 12,  1,  70},
    {"Grapes (100g)",     "fruit",    69, 16,  1,  90},
    {"Greek Yogurt",      "dairy",   100,  6, 10, 150},
    {"Cheese Stick",      "dairy",    80,  0,  7, 120},
    {"Milk Cup (250ml)",  "dairy",   150, 12,  8, 110},
    {"Flavored Yogurt",   "dairy",   160, 20,  6, 130},
    {"Almonds (30g)",     "nuts",    170,  1,  6, 200},
    {"Peanuts (30g)",     "nuts",    165,  1,  7, 100},
    {"Walnuts (30g)",     "nuts",    185,  1,  4, 220},
    {"Trail Mix (40g)",   "nuts",    200, 12,  6, 180},
    {"Protein Bar",       "protein", 210,  8, 20, 250},
    {"Boiled Eggs (2)",   "protein", 150,  1, 13, 130},
    {"Chickpea Snack",    "protein", 180,  2,  7, 140},
    {"Chocolate Bar",     "other",   250, 26,  4, 120}
};

// ===== MARKER 4: PASTE PART A2 HERE (Person A) =====
>>>>>>> e2cdad3043a6e8d48c67b7caf460b03359bb6299
// ---------- Input helpers ----------
int readInt(const char* prompt, int low, int high) {
    string line;
    int value;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) exit(0);
        stringstream ss(line);
        if ((ss >> value) && value >= low && value <= high) return value;
        cout << "Please enter a number from " << low << " to " << high << ".\n";
    }
}

void readText(const char* prompt, char* buffer, int size) {
    string line;
    cout << prompt;
    if (!getline(cin, line)) exit(0);
    strncpy(buffer, line.c_str(), size - 1);
    buffer[size - 1] = '\0';
}

void toLower(char* text) {
    for (int i = 0; text[i] != '\0'; i++)
        text[i] = tolower((unsigned char)text[i]);
}

// ---------- Display functions ----------
void printHeader() {
    cout << left << setw(4) << "#" << setw(22) << "Snack" << setw(10) << "Category"
         << setw(8) << "Cal" << setw(12) << "Sugar (g)" << setw(14) << "Protein (g)"
         << "Price\n";
    cout << string(70, '-') << "\n";
}

void printSnack(const Snack* s, int number) {
    cout << left << setw(4) << number << setw(22) << s->name << setw(10) << s->category
         << setw(8) << s->calories << setw(12) << s->sugar << setw(14) << s->protein
         << "PKR " << s->price << "\n";
}

void showAllSnacks(const Snack* list, int count) {
    printHeader();
    for (int i = 0; i < count; i++)
        printSnack(list + i, i + 1);
}

void showByCategory(const Snack* list, int count) {
    char category[12];
    readText("Enter category (fruit, dairy, nuts, protein): ", category, 12);
    toLower(category);

    bool found = false;
    printHeader();
    for (const Snack* p = list; p < list + count; p++) {
        if (strcmp(p->category, category) == 0) {
            printSnack(p, (int)(p - list) + 1);
            found = true;
        }
    }
    if (!found) cout << "No snacks in that category.\n";
}
<<<<<<< HEAD
=======
// ---------- Search (pointer-based) ----------
Snack* findSnackByName(Snack* list, int count, const char* query) {
    char q[40];
    strncpy(q, query, 39);
    q[39] = '\0';
    toLower(q);

    for (Snack* p = list; p < list + count; p++) {
        char name[40];
        strcpy(name, p->name);
        toLower(name);
        if (strstr(name, q) != nullptr)
            return p;
    }
    return nullptr;
}

void searchSnack(Snack* list, int count) {
    char query[40];
    readText("Enter part of a snack name: ", query, 40);

    Snack* found = findSnackByName(list, count, query);
    if (found == nullptr) {
        cout << "No snack matches \"" << query << "\".\n";
        return;
    }
    printHeader();
    printSnack(found, (int)(found - list) + 1);
}

// ---------- Comparison ----------
void compareSnacks(const Snack* a, const Snack* b) {
    printHeader();
    printSnack(a, 1);
    printSnack(b, 2);
    cout << "\nComparison:\n";
    cout << "  Higher protein : " << (a->protein >= b->protein ? a->name : b->name) << "\n";
    cout << "  Lower sugar    : " << (a->sugar <= b->sugar ? a->name : b->name) << "\n";
    cout << "  Fewer calories : " << (a->calories <= b->calories ? a->name : b->name) << "\n";
    cout << "  Cheaper        : " << (a->price <= b->price ? a->name : b->name) << "\n";
}

// ---------- Recommendations ----------
int getScore(const Snack* s, int goal) {
    if (goal == 1) return s->protein * 3 - s->sugar / 2;   // Protein goal
    if (goal == 2) return s->protein - s->sugar * 2;       // Low-sugar goal
    return -s->calories;                                   // Low-calorie goal
}

void recommendSnacks(Snack* list, int count, char history[][40], int* historyCount) {
    int goal = readInt("Your goal: 1) Protein  2) Low sugar  3) Low calories: ", 1, 3);
    int budget = readInt("Your maximum budget (PKR): ", 0, 100000);

    Snack* picks[MAX_SNACKS];
    int scores[MAX_SNACKS];
    int n = 0;

    for (int i = 0; i < count; i++) {
        Snack* p = list + i;
        if (p->price <= budget) {
            picks[n] = p;
            scores[n] = getScore(p, goal);
            n++;
        }
    }

    if (n == 0) {
        cout << "No snacks fit your budget. Try a higher amount.\n";
        return;
    }

    // Bubble sort, best score first
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (scores[j] < scores[j + 1]) {
                int tempScore = scores[j];
                scores[j] = scores[j + 1];
                scores[j + 1] = tempScore;

                Snack* tempPtr = picks[j];
                picks[j] = picks[j + 1];
                picks[j + 1] = tempPtr;
            }
        }
    }

    int shown = (n < 5) ? n : 5;
    cout << "\nTop recommendations:\n";
    printHeader();
    for (int i = 0; i < shown; i++)
        printSnack(picks[i], i + 1);

    // Save the best pick to history
    if (*historyCount < MAX_HISTORY) {
        strcpy(history[*historyCount], picks[0]->name);
        (*historyCount)++;
    } else {
        for (int i = 0; i < MAX_HISTORY - 1; i++)
            strcpy(history[i], history[i + 1]);
        strcpy(history[MAX_HISTORY - 1], picks[0]->name);
    }
}

void showHistory(char history[][40], int historyCount) {
    if (historyCount == 0) {
        cout << "No recommendations yet.\n";
        return;
    }
    for (int i = 0; i < historyCount; i++)
        cout << i + 1 << ". " << history[i] << "\n";
}
// ---------- Daily log (2D array: [day][calories, sugar, protein]) ----------
void logSnack(int weekLog[][3], Snack* list, int count) {
    int day = readInt("Which day? (1=Mon ... 7=Sun): ", 1, DAYS) - 1;
    showAllSnacks(list, count);
    int choice = readInt("Enter snack number you ate: ", 1, count) - 1;

    Snack* s = list + choice;
    int* row = weekLog[day];      // pointer to one day's row
    row[0] += s->calories;
    row[1] += s->sugar;
    row[2] += s->protein;

    cout << "Logged " << s->name << " for " << DAY_NAMES[day] << ".\n";
}

void showWeeklyReport(const int weekLog[][3]) {
    cout << "\n" << left << setw(6) << "Day" << setw(10) << "Calories"
         << setw(10) << "Sugar(g)" << setw(12) << "Protein(g)" << "\n";
    cout << string(38, '-') << "\n";

    int totals[3] = {0, 0, 0};
    for (int d = 0; d < DAYS; d++) {
        cout << left << setw(6) << DAY_NAMES[d]
             << setw(10) << weekLog[d][0] << setw(10) << weekLog[d][1]
             << setw(12) << weekLog[d][2] << "\n";
        for (int k = 0; k < 3; k++)
            totals[k] += weekLog[d][k];
    }

    cout << string(38, '-') << "\n";
    cout << left << setw(6) << "Total" << setw(10) << totals[0]
         << setw(10) << totals[1] << setw(12) << totals[2] << "\n";

    // Simple feedback using conditions
    int avgProtein = totals[2] / DAYS;
    int avgSugar = totals[1] / DAYS;
    cout << "\nAverage per day: " << avgProtein << "g protein, " << avgSugar << "g sugar.\n";
    if (avgProtein < 50)
        cout << "Tip: Try adding a protein snack like eggs or Greek yogurt.\n";
    if (avgSugar > 50)
        cout << "Tip: Your sugar is high. Swap a sweet snack for nuts or fruit.\n";
    if (avgProtein >= 50 && avgSugar <= 50)
        cout << "Great job! Your snacking is well balanced this week.\n";
}

// ---------- File handling (bonus) ----------
bool saveReport(const int weekLog[][3]) {
    ofstream out(REPORT_FILE);
    if (!out) return false;
    for (int d = 0; d < DAYS; d++)
        out << d + 1 << " " << weekLog[d][0] << " " << weekLog[d][1] << " " << weekLog[d][2] << "\n";
    return true;
}

bool loadReport(int weekLog[][3]) {
    ifstream in(REPORT_FILE);
    if (!in) return false;
    int day, cal, sugar, protein;
    while (in >> day >> cal >> sugar >> protein) {
        if (day >= 1 && day <= DAYS) {
            weekLog[day - 1][0] = cal;
            weekLog[day - 1][1] = sugar;
            weekLog[day - 1][2] = protein;
        }
    }
    return true;
}
// ---------- Menu ----------
void printMenu() {
    cout << "\n===== Campus Snack Advisor =====\n"
         << " 1. Show all snacks\n"
         << " 2. Show snacks by category\n"
         << " 3. Search for a snack\n"
         << " 4. Compare two snacks\n"
         << " 5. Get recommendations\n"
         << " 6. Log a snack I ate\n"
         << " 7. Show weekly report\n"
         << " 8. Save weekly report to file\n"
         << " 9. Load weekly report from file\n"
         << "10. View recommendation history\n"
         << " 0. Exit\n";
}

// ---------- Main ----------
int main() {
    int weekLog[DAYS][3] = {{0}};       // all zeros to start
    char history[MAX_HISTORY][40];
    int historyCount = 0;
    int choice;

    cout << "Welcome to Campus Snack Advisor!\n";

    do {
        printMenu();
        choice = readInt("Choose an option: ", 0, 10);

        switch (choice) {
            case 1:
                showAllSnacks(snacks, MAX_SNACKS);
                break;
            case 2:
                showByCategory(snacks, MAX_SNACKS);
                break;
            case 3:
                searchSnack(snacks, MAX_SNACKS);
                break;
            case 4: {
                int first = readInt("First snack number: ", 1, MAX_SNACKS) - 1;
                int second = readInt("Second snack number: ", 1, MAX_SNACKS) - 1;
                compareSnacks(snacks + first, snacks + second);
                break;
            }
            case 5:
                recommendSnacks(snacks, MAX_SNACKS, history, &historyCount);
                break;
            case 6:
                logSnack(weekLog, snacks, MAX_SNACKS);
                break;
            case 7:
                showWeeklyReport(weekLog);
                break;
            case 8:
                if (saveReport(weekLog)) cout << "Report saved to " << REPORT_FILE << ".\n";
                else cout << "Could not save the report.\n";
                break;
            case 9:
                if (loadReport(weekLog)) cout << "Report loaded from " << REPORT_FILE << ".\n";
                else cout << "No saved report found.\n";
                break;
            case 10:
                showHistory(history, historyCount);
                break;
            case 0:
                cout << "Goodbye! Stay healthy.\n";
                break;
        }
    } while (choice != 0);

    return 0;
}
