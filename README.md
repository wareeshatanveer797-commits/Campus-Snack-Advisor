# Campus Snack Advisor

A nutrition-based vending recommender for university students. Students choose a health goal and a budget, and the program recommends snacks that fit, compares snacks, and tracks their weekly intake.

## Team Members

| Name | Registration No. | GitHub Username |
|------|------------------|-----------------|
| Member 1 | Wareesha Tanveer | wareeshatanveer797-commits |
| Member 2 | Fatima Zaheer Warraich | fatimawarraich2007-maker |

## How to Compile

```
g++ -std=c++11 main.cpp -o snack_advisor
```

## How to Run

Linux or macOS: `./snack_advisor`

Windows: `.\snack_advisor.exe`

## C++ Concepts Used

- **Loops:** `for` loops and a `do...while` main menu
- **Conditionals:** `if`/`else` for input checks, budget filter, comparison, and report tips
- **User-defined functions:** each task has its own function
- **Arrays:** snack list, recommendation history, scores
- **Pointers:** pointer-based search and recommendations stored as pointers
- **Structures:** `Snack` stores name, category, calories, sugar, protein, and price
- **2D array:** `weekLog[7][3]` tracks calories, sugar, and protein per day
- **File handling (bonus):** save and load the weekly report