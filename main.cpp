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

// ===== MARKER 1: PASTE PART B1 HERE (Person B) =====
// ===== MARKER 2: PASTE PART A1 HERE (Person A) =====
// ===== MARKER 3: PASTE PART B2 HERE (Person B) =====
// ===== MARKER 4: PASTE PART A2 HERE (Person A) =====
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