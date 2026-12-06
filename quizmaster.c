/*
 * Project : QuizMaster - Interactive Quiz Application
 * File    : quizmaster.c
 * Uses stdio.h (printf, scanf, getchar)
 *      stdlib.h (system - to clear the screen)
 */

#include <stdio.h>
#include <stdlib.h>          /* needed for system() */

#define QUESTIONS 5          /* questions per category */

/* ---------- Question bank (15 questions in total) ----------
   Category 0 = C Programming     -> questions 0 to 4
   Category 1 = General Knowledge -> questions 5 to 9
   Category 2 = Science           -> questions 10 to 14
   questions[q] is the question text.
-------------------------------------------------------------- */
char questions[15][100] = {
    /* C Programming */
    "Which symbol is used to end a statement in C?",
    "Which function is used to print output in C?",
    "Which data type is used to store decimal numbers?",
    "Which header file contains printf() and scanf()?",
    "What is the index of the first element of an array in C?",
    /* General Knowledge */
    "What is the capital city of India?",
    "Which is the national animal of India?",
    "How many continents are there in the world?",
    "Who wrote the Indian national anthem?",
    "Which is the largest ocean on Earth?",
    /* Science */
    "What is the chemical formula of water?",
    "Which planet is known as the Red Planet?",
    "Which gas do humans need to breathe in to survive?",
    "Which force pulls objects towards the Earth?",
    "At sea level, water boils at how many degrees Celsius?"
};

/* options[question number][0 to 3]  ->  0 = A, 1 = B, 2 = C, 3 = D */
char options[15][4][40] = {
    {".", ";", ":", ","},
    {"scanf()", "printf()", "input()", "cout"},
    {"int", "char", "float", "void"},
    {"stdlib.h", "string.h", "math.h", "stdio.h"},
    {"0", "1", "-1", "2"},

    {"Mumbai", "New Delhi", "Kolkata", "Chennai"},
    {"Lion", "Elephant", "Tiger", "Leopard"},
    {"5", "6", "7", "8"},
    {"Rabindranath Tagore", "Bankim Chandra", "Mahatma Gandhi", "Jawaharlal Nehru"},
    {"Atlantic Ocean", "Indian Ocean", "Arctic Ocean", "Pacific Ocean"},

    {"CO2", "H2O", "O2", "NaCl"},
    {"Venus", "Jupiter", "Mars", "Saturn"},
    {"Nitrogen", "Carbon dioxide", "Hydrogen", "Oxygen"},
    {"Magnetism", "Gravity", "Friction", "Sound"},
    {"50", "90", "100", "120"}
};

/* Correct answer letter for each of the 15 questions */
char correctAnswers[15] = {
    'B', 'B', 'C', 'D', 'A',
    'B', 'C', 'C', 'A', 'D',
    'B', 'C', 'D', 'B', 'C'
};

/* ---------- Variables that remember the previous score ---------- */
int  played = 0;
char lastName[50];
int  lastCategory = 0;
int  lastScore = 0;

/* ---------- Function prototypes ---------- */
int  clearBuffer(void);
void clearScreen(void);
void printLine(char ch, int count);
int  getMenuChoice(int min, int max);
char getAnswer(void);
void showWelcome(void);
void showMenu(void);
void showInstructions(void);
void showPreviousScore(void);
void printCategoryName(int category);
void getPlayerName(char name[]);
int  chooseCategory(void);
int  runQuiz(int category, char name[]);
void showResult(char name[], int category, int score);
void printRemark(int score);
void startQuiz(void);

/* ============================================================
 *  main(): shows the main menu again and again until Exit
 * ============================================================ */
int main(void)
{
    int choice;

    do {
        clearScreen();
        showWelcome();
        showMenu();
        choice = getMenuChoice(1, 4);

        switch (choice) {
            case 1:
                startQuiz();
                break;
            case 2:
                showInstructions();
                break;
            case 3:
                showPreviousScore();
                break;
            case 4:
                printf("\n  Thank you for using QuizMaster. Goodbye!\n\n");
                break;
        }
    } while (choice != 4);

    return 0;
}

/*
 * After scanf, the Enter key (and any extra typing) is still waiting
 * in the input. This function reads and throws it away.
 * It returns how many extra characters were thrown away.
 */
int clearBuffer(void)
{
    int ch;
    int count = 0;

    ch = getchar();
    while (ch != '\n' && ch != EOF) {
        count++;
        ch = getchar();
    }
    return count;
}

/*
 * Clears the terminal screen using system().
 * "cls" works on Windows, "clear" works on Linux/Mac.
 */
void clearScreen(void)
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/* Prints a character 'count' times (used for borders) */
void printLine(char ch, int count)
{
    int i;

    printf("  ");
    for (i = 0; i < count; i++) {
        printf("%c", ch);
    }
    printf("\n");
}

/*
 * Reads a menu choice between min and max.
 * Keeps asking until the user types a valid single digit.
 * The space in " %c" skips any leftover Enter keys.
 */
int getMenuChoice(int min, int max)
{
    char c;
    int extra;

    while (1) {
        printf("\n  Enter your choice: ");
        if (scanf(" %c", &c) != 1) {   /* input ended (Ctrl+Z) */
            return max;                /* max is always Exit / Back */
        }
        extra = clearBuffer();

        if (extra == 0 && c >= '0' + min && c <= '0' + max) {
            return c - '0';        /* converts character '3' into number 3 */
        }
        printf("  [!] Invalid choice. Enter a number from %d to %d.\n", min, max);
    }
}

/*
 * Reads an answer A, B, C or D. Small letters are converted to
 * capital letters (ASCII difference between 'a' and 'A' is 32).
 */
char getAnswer(void)
{
    char ans;
    int extra;

    while (1) {
        printf("\n  Your answer (A/B/C/D): ");
        if (scanf(" %c", &ans) != 1) { /* input ended (Ctrl+Z) */
            return 'A';
        }
        extra = clearBuffer();

        if (ans >= 'a' && ans <= 'd') {
            ans = ans - 32;
        }

        if (extra == 0 && ans >= 'A' && ans <= 'D') {
            return ans;
        }
        printf("  [!] Invalid answer. Please type only A, B, C or D.\n");
    }
}

/* Welcome banner with the project name */
void showWelcome(void)
{
    printf("\n\n\n");
    printLine('=', 50);
    printf("  |                                                |\n");
    printf("  |            Q U I Z   M A S T E R               |\n");
    printf("  |      Interactive Quiz Application in C         |\n");
    printf("  |                                                |\n");
    printLine('=', 50);
}

/* Prints the four main menu options */
void showMenu(void)
{
    printf("\n");
    printLine('-', 50);
    printf("                    MAIN MENU\n");
    printLine('-', 50);
    printf("    1. Start Quiz\n");
    printf("    2. Instructions\n");
    printf("    3. Previous Score\n");
    printf("    4. Exit\n");
    printLine('-', 50);
}

/* Shows the rules of the quiz */
void showInstructions(void)
{
    clearScreen();
    printf("\n");
    printLine('=', 50);
    printf("                   INSTRUCTIONS\n");
    printLine('=', 50);
    printf("  1. Enter your name (first name only, no spaces).\n");
    printf("  2. Choose a category.\n");
    printf("  3. Each quiz has 5 multiple-choice questions.\n");
    printf("  4. Every question has four options: A, B, C, D.\n");
    printf("  5. Type the letter of your answer and press Enter.\n");
    printf("  6. Each correct answer gives you 1 mark.\n");
    printf("  7. There is no negative marking.\n");
    printLine('=', 50);

    printf("\n  Press Enter to go back...");
    getchar();
}

/* Shows the last quiz result (kept in global variables while the program runs) */
void showPreviousScore(void)
{
    float percentage;

    clearScreen();
    printf("\n");
    printLine('=', 50);
    printf("                  PREVIOUS SCORE\n");
    printLine('=', 50);

    if (played == 0) {
        printf("  No quiz has been played yet.\n");
    } else {
        percentage = (float)lastScore / QUESTIONS * 100;
        printf("  Player   : %s\n", lastName);
        printf("  Category : ");
        printCategoryName(lastCategory);
        printf("\n");
        printf("  Score    : %d / %d\n", lastScore, QUESTIONS);
        printf("  Percent  : %.1f%%\n", percentage);
    }
    printLine('=', 50);

    printf("\n  Press Enter to go back...");
    getchar();
}

/* Prints the name of a category using a switch */
void printCategoryName(int category)
{
    switch (category) {
        case 0:
            printf("C Programming");
            break;
        case 1:
            printf("General Knowledge");
            break;
        case 2:
            printf("Science");
            break;
    }
}

/* Asks for the player's name (one word). %49s cannot overflow name[50] */
void getPlayerName(char name[])
{
    printf("\n  Enter your name: ");
    if (scanf("%49s", name) != 1) {
        name[0] = '\0';           /* input ended: use empty name */
    }
    clearBuffer();
}

/* Shows the categories. Returns 0, 1, 2 or -1 (back to main menu) */
int chooseCategory(void)
{
    int choice;

    clearScreen();
    printf("\n");
    printLine('-', 50);
    printf("                 SELECT CATEGORY\n");
    printLine('-', 50);
    printf("    1. C Programming\n");
    printf("    2. General Knowledge\n");
    printf("    3. Science\n");
    printf("    4. Back to Main Menu\n");
    printLine('-', 50);

    choice = getMenuChoice(1, 4);

    if (choice == 4) {
        return -1;
    }
    return choice - 1;             /* 1,2,3 become 0,1,2 */
}

/* Asks the 5 questions of a category and returns the score */
int runQuiz(int category, char name[])
{
    int i, q;
    int score = 0;
    int start = category * QUESTIONS;   /* first question number of this category */
    char answer;

    clearScreen();
    printf("\n");
    printLine('=', 50);
    printf("  Player   : %s\n", name);
    printf("  Category : ");
    printCategoryName(category);
    printf("\n");
    printLine('=', 50);

    for (i = 0; i < QUESTIONS; i++) {
        q = start + i;             /* question number in the big arrays */

        printf("\n  Question %d of %d\n", i + 1, QUESTIONS);
        printLine('-', 50);
        printf("  %s\n\n", questions[q]);
        printf("    A) %s\n", options[q][0]);
        printf("    B) %s\n", options[q][1]);
        printf("    C) %s\n", options[q][2]);
        printf("    D) %s\n", options[q][3]);

        answer = getAnswer();

        if (answer == correctAnswers[q]) {
            printf("\n  >> Correct! +1 mark\n");
            score++;
        } else {
            printf("\n  >> Incorrect. The correct answer is %c) %s\n",
                   correctAnswers[q], options[q][correctAnswers[q] - 'A']);
        }
        printf("  Current score: %d\n", score);
    }
    return score;
}

/* Prints a performance message based on the score (if-else ladder) */
void printRemark(int score)
{
    if (score == 5) {
        printf("Outstanding! Perfect score. You are a QuizMaster!");
    } else if (score == 4) {
        printf("Excellent work! Just one away from perfect.");
    } else if (score == 3) {
        printf("Good job! A little more practice will help.");
    } else if (score == 2) {
        printf("Fair attempt. Keep practising.");
    } else {
        printf("Needs improvement. Don't give up, try again!");
    }
}

/* Shows score and percentage, then saves them as the "previous score" */
void showResult(char name[], int category, int score)
{
    int i;
    float percentage = (float)score / QUESTIONS * 100;

    printf("\n");
    printLine('=', 50);
    printf("                    FINAL RESULT\n");
    printLine('=', 50);
    printf("  Player     : %s\n", name);
    printf("  Category   : ");
    printCategoryName(category);
    printf("\n");
    printf("  Score      : %d / %d\n", score, QUESTIONS);
    printf("  Percentage : %.1f%%\n", percentage);
    printf("  Remark     : ");
    printRemark(score);
    printf("\n");
    printLine('=', 50);

    /* Copy the name letter by letter (no string.h needed) */
    for (i = 0; name[i] != '\0'; i++) {
        lastName[i] = name[i];
    }
    lastName[i] = '\0';
    lastCategory = category;
    lastScore = score;
    played = 1;
}

/* Controls one complete quiz: name -> category -> quiz -> result -> replay */
void startQuiz(void)
{
    char name[50];
    int category, score, choice;

    clearScreen();
    printf("\n");
    printLine('=', 50);
    printf("                    START QUIZ\n");
    printLine('=', 50);

    getPlayerName(name);

    do {
        category = chooseCategory();

        if (category == -1) {      /* user chose Back to Main Menu */
            return;
        }

        score = runQuiz(category, name);
        showResult(name, category, score);

        printf("\n    1. Play Again\n");
        printf("    2. Return to Main Menu\n");
        choice = getMenuChoice(1, 2);

    } while (choice == 1);
}