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