/*
 * Quiz Application using Arrays, Strings and File Handling
 * Course : 26GE005 - Problem Solving Using C
 * Compile: gcc -Wall -Wextra quiz.c -o quiz
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define QUESTION_FILE "questions.dat"
#define RESULT_FILE   "results.dat"
#define MAX_QUESTIONS 100
#define OPTION_COUNT  4
#define QUESTION_LEN  200
#define OPTION_LEN    80
#define NAME_LEN      50
#define LINE_LEN      256

/* One multiple-choice question */
typedef struct {
    char text[QUESTION_LEN];
    char options[OPTION_COUNT][OPTION_LEN];
    char answer;                        /* 'A', 'B', 'C' or 'D' */
} Question;

/* One quiz attempt */
typedef struct {
    char  name[NAME_LEN];
    int   score;
    int   total;
    float percentage;
} Result;

/* ---------- function prototypes ---------- */
int  readLine(char *buffer, int size);
void readText(const char *prompt, char *buffer, int size);
char readOption(const char *prompt);
int  createDefaultQuestions(void);
int  readRecordLine(FILE *fp, char *buffer, int size);
void loadQuestions(Question list[], int *count);
int  writeQuestion(FILE *fp, const Question *q);
int  endsWithNewline(const char *fileName);
void addQuestion(Question list[], int *count);
void startQuiz(const Question list[], int count);
void saveResult(const Result *r);
void viewResults(void);
void showMenu(void);

/*
 * Reads one line from the keyboard.
 * Returns 1 on success, 0 if the line was too long for the buffer.
 * Ends the program cleanly if there is no more input.
 */
int readLine(char *buffer, int size)
{
    size_t length;
    int ch;

    if (fgets(buffer, size, stdin) == NULL) {
        printf("\nInput closed. Exiting.\n");
        exit(0);
    }
    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
        return 1;
    }
    /* line did not fit: throw away the rest of it */
    ch = getchar();
    if (ch == '\n' || ch == EOF)
        return 1;
    while ((ch = getchar()) != '\n' && ch != EOF)
        ;
    return 0;
}

/* Asks until the user types non-blank text without the '|' symbol */
void readText(const char *prompt, char *buffer, int size)
{
    int i, blank;

    while (1) {
        printf("%s", prompt);
        if (!readLine(buffer, size)) {
            printf("Too long. Use at most %d characters.\n", size - 1);
            continue;
        }
        blank = 1;
        for (i = 0; buffer[i] != '\0'; i++) {
            if (!isspace((unsigned char)buffer[i]))
                blank = 0;
        }
        if (blank)
            printf("This field cannot be empty.\n");
        else if (strchr(buffer, '|') != NULL)
            printf("The symbol | is not allowed.\n");
        else
            return;
    }
}

/* Asks until the user types exactly one letter from A to D */
char readOption(const char *prompt)
{
    char line[LINE_LEN];
    char option;

    while (1) {
        printf("%s", prompt);
        if (readLine(line, LINE_LEN) && strlen(line) == 1) {
            option = (char)toupper((unsigned char)line[0]);
            if (option >= 'A' && option <= 'D')
                return option;
        }
        printf("Invalid option. Enter A, B, C or D.\n");
    }
}

/* Writes one question as six lines. Returns 1 on success. */
int writeQuestion(FILE *fp, const Question *q)
{
    int i;

    fprintf(fp, "%s\n", q->text);
    for (i = 0; i < OPTION_COUNT; i++)
        fprintf(fp, "%s\n", q->options[i]);
    fprintf(fp, "%c\n", q->answer);
    return ferror(fp) == 0;
}

/* Creates the question file with five starter questions */
int createDefaultQuestions(void)
{
    static const Question starter[] = {
        {"Which header file declares printf()?",
         {"stdlib.h", "stdio.h", "string.h", "math.h"}, 'B'},
        {"What is the index of the first element of a C array?",
         {"0", "1", "-1", "It depends on the size"}, 'A'},
        {"Which character marks the end of a string in C?",
         {"\\n", "\\t", "\\0", "EOF"}, 'C'},
        {"Which keyword is used to define a structure?",
         {"class", "record", "union", "struct"}, 'D'},
        {"Which function is used to open a file?",
         {"open_file()", "fopen()", "fileopen()", "fstart()"}, 'B'}
    };
    int total = (int)(sizeof(starter) / sizeof(starter[0]));
    int i, ok = 1;
    FILE *fp = fopen(QUESTION_FILE, "w");

    if (fp == NULL) {
        printf("Error: cannot create %s.\n", QUESTION_FILE);
        return 0;
    }
    for (i = 0; i < total; i++) {
        if (!writeQuestion(fp, &starter[i]))
            ok = 0;
    }
    if (fclose(fp) != 0)
        ok = 0;
    if (ok)
        printf("%s was not found. Created it with %d sample questions.\n",
               QUESTION_FILE, total);
    else
        printf("Error: could not write %s.\n", QUESTION_FILE);
    return ok;
}

/*
 * Reads one line of a question record.
 * Returns 1 = good line, 0 = end of file, -1 = empty or too long line.
 */
int readRecordLine(FILE *fp, char *buffer, int size)
{
    char line[LINE_LEN];

    if (fgets(line, LINE_LEN, fp) == NULL)
        return 0;
    line[strcspn(line, "\r\n")] = '\0';   /* remove newline characters */
    if (line[0] == '\0' || (int)strlen(line) >= size)
        return -1;
    strcpy(buffer, line);
    return 1;
}

/* Loads all saved questions into the array */
void loadQuestions(Question list[], int *count)
{
    Question q;
    char answer[2];
    int i, status, damaged = 0;
    FILE *fp;

    *count = 0;
    fp = fopen(QUESTION_FILE, "r");
    if (fp == NULL) {
        if (!createDefaultQuestions())
            return;
        fp = fopen(QUESTION_FILE, "r");
        if (fp == NULL) {
            printf("Error: cannot open %s.\n", QUESTION_FILE);
            return;
        }
    }

    while (*count < MAX_QUESTIONS) {
        status = readRecordLine(fp, q.text, QUESTION_LEN);
        if (status == 0)
            break;                        /* normal end of file */
        for (i = 0; i < OPTION_COUNT && status == 1; i++)
            status = readRecordLine(fp, q.options[i], OPTION_LEN);
        if (status == 1)
            status = readRecordLine(fp, answer, 2);
        if (status == 1) {
            q.answer = (char)toupper((unsigned char)answer[0]);
            if (q.answer < 'A' || q.answer > 'D')
                status = -1;
        }
        if (status != 1) {
            damaged = 1;
            break;
        }
        list[*count] = q;
        (*count)++;
    }

    if (ferror(fp))
        printf("Error: could not read %s.\n", QUESTION_FILE);
    if (damaged)
        printf("Warning: damaged record in %s. Loading stopped there.\n",
               QUESTION_FILE);
    fclose(fp);
}

/* Returns 1 if the file is missing, empty or ends with a newline */
int endsWithNewline(const char *fileName)
{
    int last = '\n';
    FILE *fp = fopen(fileName, "rb");

    if (fp == NULL)
        return 1;
    if (fseek(fp, -1L, SEEK_END) == 0)
        last = fgetc(fp);
    fclose(fp);
    return last == '\n';
}

/* Admin: reads a new question, saves it and adds it to the array */
void addQuestion(Question list[], int *count)
{
    Question q;
    char prompt[20];
    int i, needNewline, ok;
    FILE *fp;

    if (*count >= MAX_QUESTIONS) {
        printf("Question bank is full (%d questions).\n", MAX_QUESTIONS);
        return;
    }
    printf("\n--- Add a Question ---\n");
    readText("Question: ", q.text, QUESTION_LEN);
    for (i = 0; i < OPTION_COUNT; i++) {
        sprintf(prompt, "Option %c: ", 'A' + i);
        readText(prompt, q.options[i], OPTION_LEN);
    }
    q.answer = readOption("Correct option (A-D): ");

    needNewline = !endsWithNewline(QUESTION_FILE);
    fp = fopen(QUESTION_FILE, "a");
    if (fp == NULL) {
        printf("Error: cannot open %s. Question not saved.\n", QUESTION_FILE);
        return;
    }
    if (needNewline)
        fputc('\n', fp);
    ok = writeQuestion(fp, &q);
    if (fclose(fp) != 0 || !ok) {
        printf("Error: question could not be saved.\n");
        return;
    }
    list[*count] = q;
    (*count)++;
    printf("Question saved. Total questions: %d\n", *count);
}

/* Appends one result to the result file */
void saveResult(const Result *r)
{
    FILE *fp = fopen(RESULT_FILE, "a");
    int ok;

    if (fp == NULL) {
        printf("Error: cannot open %s. Result not saved.\n", RESULT_FILE);
        return;
    }
    ok = fprintf(fp, "%s|%d|%d|%.2f\n",
                 r->name, r->score, r->total, r->percentage) > 0;
    if (fclose(fp) != 0 || !ok)
        printf("Error: result could not be saved.\n");
    else
        printf("Result saved.\n");
}

/* Conducts the quiz, shows the score and saves it */
void startQuiz(const Question list[], int count)
{
    Result r;
    char answers[MAX_QUESTIONS];          /* student's answers */
    int i, j;

    if (count == 0) {
        printf("No questions available. Ask the admin to add questions.\n");
        return;
    }
    printf("\n--- Quiz (%d questions) ---\n", count);
    readText("Enter your name: ", r.name, NAME_LEN);
    r.score = 0;
    r.total = count;

    for (i = 0; i < count; i++) {
        printf("\nQ%d. %s\n", i + 1, list[i].text);
        for (j = 0; j < OPTION_COUNT; j++)
            printf("   %c) %s\n", 'A' + j, list[i].options[j]);
        answers[i] = readOption("Your answer: ");
        if (answers[i] == list[i].answer) {
            printf("Correct!\n");
            r.score++;
        } else {
            printf("Wrong. Correct answer: %c\n", list[i].answer);
        }
    }

    r.percentage = r.score * 100.0f / r.total;

    printf("\n========== RESULT ==========\n");
    printf("Name       : %s\n", r.name);
    printf("Score      : %d / %d\n", r.score, r.total);
    printf("Percentage : %.2f%%\n", r.percentage);
    printf("Your answers: ");
    for (i = 0; i < count; i++)
        printf("%c ", answers[i]);
    printf("\n============================\n");

    saveResult(&r);
}

/* Reads the result file and prints it as a table */
void viewResults(void)
{
    Result r;
    char line[LINE_LEN];
    int shown = 0;
    FILE *fp = fopen(RESULT_FILE, "r");

    if (fp == NULL) {
        printf("No previous results found.\n");
        return;
    }
    while (fgets(line, LINE_LEN, fp) != NULL) {
        /* skip any line that is not in name|score|total|percentage form */
        if (sscanf(line, "%49[^|]|%d|%d|%f",
                   r.name, &r.score, &r.total, &r.percentage) != 4)
            continue;
        if (shown == 0) {
            printf("\n%-4s %-20s %-7s %-7s %s\n",
                   "No.", "Name", "Score", "Total", "Percentage");
            printf("--------------------------------------------------\n");
        }
        shown++;
        printf("%-4d %-20s %-7d %-7d %.2f%%\n",
               shown, r.name, r.score, r.total, r.percentage);
    }
    fclose(fp);
    if (shown == 0)
        printf("No previous results found.\n");
}

void showMenu(void)
{
    printf("\n===== QUIZ APPLICATION =====\n");
    printf("1. Start Quiz\n");
    printf("2. View Previous Results\n");
    printf("3. Admin: Add Questions\n");
    printf("4. Exit\n");
    printf("Enter your choice: ");
}

int main(void)
{
    static Question questions[MAX_QUESTIONS];
    int count = 0;
    char line[LINE_LEN];
    char choice;

    loadQuestions(questions, &count);
    printf("%d question(s) loaded.\n", count);

    do {
        showMenu();
        choice = '0';
        if (readLine(line, LINE_LEN) && strlen(line) == 1)
            choice = line[0];

        switch (choice) {
        case '1': startQuiz(questions, count);    break;
        case '2': viewResults();                  break;
        case '3': addQuestion(questions, &count); break;
        case '4': printf("Thank you.\n");         break;
        default:  printf("Invalid choice. Enter 1 to 4.\n");
        }
    } while (choice != '4');

    return 0;
}
