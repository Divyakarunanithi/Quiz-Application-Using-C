/*
 * Quiz Application using Arrays, Strings and File Handling
 * Course: 26GE005 - Problem Solving Using C
 *
 * Concepts: arrays, strings, functions, loops, decision making,
 *           character handling and text-file operations.
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define QUESTION_COUNT 5
#define OPTION_COUNT 4
#define NAME_SIZE 80
#define LINE_SIZE 200
#define RESULT_FILE "quiz_results.txt"

void displayMenu(void);
void conductQuiz(void);
void viewResults(void);
int readAnswer(void);
void saveResult(const char name[], int score);
void clearInputBuffer(void);

int main(void)
{
    int choice;

    do {
        displayMenu();
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1:
                conductQuiz();
                break;
            case 2:
                viewResults();
                break;
            case 3:
                printf("Thank you for using the Quiz Application.\n");
                break;
            default:
                printf("Invalid choice. Please choose 1, 2 or 3.\n");
        }
    } while (choice != 3);

    return 0;
}

void displayMenu(void)
{
    printf("\n========== QUIZ APPLICATION ==========\n");
    printf("1. Take Quiz\n");
    printf("2. View Previous Results\n");
    printf("3. Exit\n");
    printf("======================================\n");
}

void clearInputBuffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard remaining characters */
    }
}

/* Reads A-D and repeats until a valid option is entered. */
int readAnswer(void)
{
    char line[LINE_SIZE];
    char answer;

    while (1) {
        printf("Your answer (A-D): ");

        if (fgets(line, sizeof(line), stdin) == NULL) {
            return 'X';
        }

        answer = (char)toupper((unsigned char)line[0]);

        if (answer >= 'A' && answer <= 'D') {
            return answer;
        }

        printf("Invalid answer. Enter A, B, C or D.\n");
    }
}

void conductQuiz(void)
{
    const char *questions[QUESTION_COUNT] = {
        "Which symbol ends most C statements?",
        "Which function is the entry point of a C program?",
        "Which loop checks its condition before each iteration?",
        "Which header file is required for printf()?",
        "Which data type stores a single character?"
    };

    const char options[QUESTION_COUNT][OPTION_COUNT][LINE_SIZE] = {
        {"A. :", "B. ;", "C. ,", "D. ."},
        {"A. start()", "B. run()", "C. main()", "D. begin()"},
        {"A. while", "B. do-while", "C. switch", "D. goto"},
        {"A. string.h", "B. math.h", "C. stdlib.h", "D. stdio.h"},
        {"A. int", "B. float", "C. char", "D. double"}
    };

    const char correctAnswers[QUESTION_COUNT] = {'B', 'C', 'A', 'D', 'C'};
    char studentName[NAME_SIZE];
    int score = 0;
    int i;
    int answer;

    printf("\nEnter your name: ");
    if (fgets(studentName, sizeof(studentName), stdin) == NULL) {
        printf("Unable to read name.\n");
        return;
    }

    studentName[strcspn(studentName, "\n")] = '\0';

    if (studentName[0] == '\0') {
        printf("Name cannot be empty. Quiz cancelled.\n");
        return;
    }

    printf("\n----- QUIZ STARTED -----\n");

    for (i = 0; i < QUESTION_COUNT; i++) {
        printf("\nQ%d. %s\n", i + 1, questions[i]);

        for (int j = 0; j < OPTION_COUNT; j++) {
            printf("%s\n", options[i][j]);
        }

        answer = readAnswer();

        if (answer == correctAnswers[i]) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Incorrect. Correct answer: %c\n", correctAnswers[i]);
        }
    }

    printf("\n---------- QUIZ RESULT ----------\n");
    printf("Student name : %s\n", studentName);
    printf("Score        : %d / %d\n", score, QUESTION_COUNT);
    printf("Percentage   : %.2f%%\n",
           (score * 100.0) / QUESTION_COUNT);
    printf("--------------------------------\n");

    saveResult(studentName, score);
}

void saveResult(const char name[], int score)
{
    FILE *fp = fopen(RESULT_FILE, "a");

    if (fp == NULL) {
        printf("Error: unable to open the result file.\n");
        return;
    }

    if (fprintf(fp, "%s|%d|%d\n", name, score, QUESTION_COUNT) < 0) {
        printf("Error: unable to write the result.\n");
    } else {
        printf("Result saved successfully.\n");
    }

    fclose(fp);
}

void viewResults(void)
{
    FILE *fp = fopen(RESULT_FILE, "r");
    char line[LINE_SIZE];
    int found = 0;

    if (fp == NULL) {
        printf("\nNo previous results are available.\n");
        return;
    }

    printf("\n========== PREVIOUS QUIZ RESULTS ==========\n");
    printf("%-28s %-10s %-12s\n", "Student name", "Score", "Percentage");
    printf("-------------------------------------------\n");

    while (fgets(line, sizeof(line), fp) != NULL) {
        char *name = strtok(line, "|");
        char *scoreText = strtok(NULL, "|");
        char *totalText = strtok(NULL, "|\n");

        if (name != NULL && scoreText != NULL && totalText != NULL) {
            int score = 0;
            int total = 0;

            if (sscanf(scoreText, "%d", &score) == 1 &&
                sscanf(totalText, "%d", &total) == 1 && total > 0) {
                printf("%-28.28s %-10d %8.2f%%\n",
                       name, score, (score * 100.0) / total);
                found = 1;
            }
        }
    }

    if (!found) {
        printf("No valid result records found.\n");
    }

    printf("-------------------------------------------\n");
    fclose(fp);
}
