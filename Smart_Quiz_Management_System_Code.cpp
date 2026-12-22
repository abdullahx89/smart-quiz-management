
/*
=========================================================
       SMART QUIZ MANAGEMENT SYSTEM USING C
=========================================================

Group Members:

1. Saad Khan
   Work: Main Menu, Program Structure, Integration
   and Program Testing.

2. Abdul Haseeb
   Work: Quiz Questions, Categories, Admin Login,
   Add and Delete Questions.

3. Adan Alem
   Work: Quiz Timer, Answer Checking, Score,
   Percentage and Pass/Fail Calculation.

4. Abdullah Bin Shahbaz
   Work: File Handling, Saving Results, Viewing
   Previous Results and Student Record Management.

=========================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <conio.h>
#include <windows.h>
#include <ctype.h>

#define MAX_QUESTIONS 100
#define MAX_NAME 50
#define TIME_LIMIT 15

/*
=========================================================
 STRUCTURES AND GLOBAL VARIABLES
 Developed by: Abdul Haseeb and Abdullah Bin Shahbaz
=========================================================
*/

// Structure to store quiz questions and options
struct Question {
    int category;
    char question[200];
    char options[4][100];
    char correctAnswer;
};

// Structure to store student quiz results
struct Student {
    char name[MAX_NAME];
    char category[30];
    int score;
    float percentage;
    char status[10];
};

// Global array to store questions
struct Question questions[MAX_QUESTIONS];

int totalQuestions = 0;

// Categories of the quiz
char *categories[] = {
    "Computer",
    "Science",
    "General Knowledge"
};

// Function declarations
void initializeQuestions();
void saveQuestions();
void loadQuestions();
void mainMenu();
void startQuiz();
void adminLogin();
void adminMenu();
void addQuestion();
void deleteQuestion();
void viewResults();
void saveResult(struct Student s);
void displayQuestions();
int timedAnswer();
void clearInput();


/*
=========================================================
 FUNCTION: clearInput()
 Developed by: Saad Khan
 Purpose: Clear extra input characters.
=========================================================
*/

void clearInput() {
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF);
}


/*
=========================================================
 FUNCTION: initializeQuestions()
 Developed by: Abdul Haseeb
 Purpose: Prepare default quiz questions for all categories.
=========================================================
*/

void initializeQuestions() {

    struct Question defaults[] = {

        // Computer Category
        {0, "What does CPU stand for?",
        {"Central Processing Unit", "Computer Personal Unit",
         "Central Program Unit", "Control Processing Unit"}, 'A'},

        {0, "Which language is used for web development?",
        {"HTML", "CSS", "Both HTML and CSS", "None"}, 'C'},

        {0, "Which device is used to input data?",
        {"Monitor", "Keyboard", "Printer", "Speaker"}, 'B'},

        {0, "What is the brain of a computer?",
        {"RAM", "Hard Disk", "CPU", "Mouse"}, 'C'},

        {0, "Which one is an operating system?",
        {"Windows", "Google", "Intel", "HTML"}, 'A'},


        // Science Category
        {1, "What is the chemical formula of water?",
        {"CO2", "H2O", "O2", "NaCl"}, 'B'},

        {1, "Which planet is known as the Red Planet?",
        {"Earth", "Venus", "Mars", "Jupiter"}, 'C'},

        {1, "What gas do humans need to breathe?",
        {"Oxygen", "Nitrogen", "Carbon Dioxide", "Hydrogen"}, 'A'},

        {1, "How many bones are in an adult human body?",
        {"100", "150", "206", "300"}, 'C'},

        {1, "What is the center of an atom called?",
        {"Electron", "Nucleus", "Proton", "Neutron"}, 'B'},


        // General Knowledge Category
        {2, "What is the capital of Pakistan?",
        {"Lahore", "Karachi", "Islamabad", "Quetta"}, 'C'},

        {2, "How many days are in a week?",
        {"5", "6", "7", "8"}, 'C'},

        {2, "Which is the largest ocean?",
        {"Atlantic", "Indian", "Arctic", "Pacific"}, 'D'},

        {2, "Which country is famous for the Eiffel Tower?",
        {"Italy", "France", "Germany", "Spain"}, 'B'},

        {2, "What is the national language of Pakistan?",
        {"English", "Punjabi", "Urdu", "Sindhi"}, 'C'}
    };

    // Calculate total default questions
    totalQuestions = sizeof(defaults) / sizeof(defaults[0]);

    // Copy default questions into global array
    for (int i = 0; i < totalQuestions; i++) {
        questions[i] = defaults[i];
    }
}


/*
=========================================================
 FUNCTION: saveQuestions()
 Developed by: Abdullah Bin Shahbaz
 Purpose: Save all quiz questions in a text file.
=========================================================
*/

void saveQuestions() {

    FILE *fp = fopen("questions.txt", "w");

    if (fp == NULL) {
        printf("Error saving questions!\n");
        return;
    }

    // Write each question and its options into file
    for (int i = 0; i < totalQuestions; i++) {

        fprintf(fp, "%d|%s|%s|%s|%s|%s|%c\n",
            questions[i].category,
            questions[i].question,
            questions[i].options[0],
            questions[i].options[1],
            questions[i].options[2],
            questions[i].options[3],
            questions[i].correctAnswer);
    }

    fclose(fp);
}


/*
=========================================================
 FUNCTION: loadQuestions()
 Developed by: Abdullah Bin Shahbaz
 Purpose: Read saved questions from a text file.
=========================================================
*/

void loadQuestions() {

    FILE *fp = fopen("questions.txt", "r");

    // If file does not exist, initialize default questions
    if (fp == NULL) {
        initializeQuestions();
        saveQuestions();
        return;
    }

    totalQuestions = 0;

    char line[1000];

    // Read questions from file
    while (fgets(line, sizeof(line), fp) != NULL &&
           totalQuestions < MAX_QUESTIONS) {

        struct Question q;

        if (sscanf(line,
            "%d|%199[^|]|%99[^|]|%99[^|]|%99[^|]|%99[^|]|%c",
            &q.category,
            q.question,
            q.options[0],
            q.options[1],
            q.options[2],
            q.options[3],
            &q.correctAnswer) == 7) {

            questions[totalQuestions++] = q;
        }
    }

    fclose(fp);

    // Restore default questions if file is empty
    if (totalQuestions == 0) {
        initializeQuestions();
        saveQuestions();
    }
}


/*
=========================================================
 FUNCTION: displayQuestions()
 Developed by: Abdul Haseeb
 Purpose: Display all available quiz questions.
=========================================================
*/

void displayQuestions() {

    printf("\n========== QUESTION BANK ==========\n");

    for (int i = 0; i < totalQuestions; i++) {

        printf("\n%d. [%s]\n",
            i + 1, categories[questions[i].category]);

        printf("%s\n", questions[i].question);
    }
}


/*
=========================================================
 FUNCTION: timedAnswer()
 Developed by: Adan Alem
 Purpose: Give students limited time to answer questions.
=========================================================
*/

int timedAnswer() {

    time_t start = time(NULL);

    int remaining;

    printf("\nYou have %d seconds!\n", TIME_LIMIT);

    while (1) {

        // Calculate remaining time
        remaining = TIME_LIMIT -
            (int)difftime(time(NULL), start);

        // Automatically submit when time expires
        if (remaining <= 0) {
            printf("\nTime is up! Answer submitted as incorrect.\n");
            return 'X';
        }

        printf("\rTime remaining: %2d seconds ", remaining);
        fflush(stdout);

        // Check whether student presses a key
        if (_kbhit()) {

            char answer = _getch();

            // Convert answer into uppercase
            answer = (char)toupper((unsigned char)answer);

            // Accept only A, B, C or D
            if (answer >= 'A' && answer <= 'D') {
                printf("\n");
                return answer;
            }
        }

        Sleep(100);
    }
}


/*
=========================================================
 FUNCTION: startQuiz()
 Developed by: Adan Alem
 Purpose:
 1. Start the quiz.
 2. Check student answers.
 3. Calculate score and percentage.
 4. Display pass or fail status.
=========================================================
*/

void startQuiz() {

    struct Student s;

    int categoryChoice;
    int score = 0;
    int found = 0;

    // Get student name
    printf("\nEnter Student Name: ");

    fgets(s.name, MAX_NAME, stdin);

    s.name[strcspn(s.name, "\n")] = '\0';

    if (strlen(s.name) == 0) {
        printf("Name cannot be empty!\n");
        return;
    }

    // Display available quiz categories
    printf("\n========== QUIZ CATEGORIES ==========\n");

    for (int i = 0; i < 3; i++) {
        printf("%d. %s\n", i + 1, categories[i]);
    }

    printf("Select Category: ");

    if (scanf("%d", &categoryChoice) != 1) {
        clearInput();
        printf("Invalid input!\n");
        return;
    }

    clearInput();

    if (categoryChoice < 1 || categoryChoice > 3) {
        printf("Invalid category!\n");
        return;
    }

    int selectedCategory = categoryChoice - 1;

    strcpy(s.category, categories[selectedCategory]);

    printf("\n========== QUIZ STARTED ==========\n");
    printf("Student: %s\n", s.name);

    // Display questions from selected category
    for (int i = 0; i < totalQuestions; i++) {

        if (questions[i].category != selectedCategory) {
            continue;
        }

        found++;

        printf("\nQuestion %d: %s\n",
            found, questions[i].question);

        // Display four answer options
        for (int j = 0; j < 4; j++) {

            printf("%c. %s\n",
                'A' + j, questions[i].options[j]);
        }

        // Get answer using timer function
        char answer = timedAnswer();

        // Check whether answer is correct
        if (answer == questions[i].correctAnswer) {

            printf("Correct Answer!\n");

            score++;

        } else {

            printf("Wrong Answer!\n");

            printf("Correct Option: %c\n",
                questions[i].correctAnswer);
        }
    }

    if (found == 0) {
        printf("No questions available in this category!\n");
        return;
    }

    // Store total marks and percentage
    s.score = score;

    s.percentage = (float)score / found * 100;

    // Determine pass or fail status
    if (s.percentage >= 50) {
        strcpy(s.status, "PASS");
    } else {
        strcpy(s.status, "FAIL");
    }

    // Display final quiz result
    printf("\n========== QUIZ RESULT ==========\n");

    printf("Student Name: %s\n", s.name);
    printf("Category: %s\n", s.category);
    printf("Total Questions: %d\n", found);
    printf("Correct Answers: %d\n", score);
    printf("Percentage: %.2f%%\n", s.percentage);
    printf("Result: %s\n", s.status);

    // Save completed quiz result
    saveResult(s);
}


/*
=========================================================
 FUNCTION: saveResult()
 Developed by: Abdullah Bin Shahbaz
 Purpose: Save student quiz results in a text file.
=========================================================
*/

void saveResult(struct Student s) {

    FILE *fp = fopen("results.txt", "a");

    if (fp == NULL) {
        printf("Unable to save result!\n");
        return;
    }

    // Append student information and marks to file
    fprintf(fp, "%s|%s|%d|%.2f|%s\n",
        s.name,
        s.category,
        s.score,
        s.percentage,
        s.status);

    fclose(fp);

    printf("Result saved successfully!\n");
}


/*
=========================================================
 FUNCTION: viewResults()
 Developed by: Abdullah Bin Shahbaz
 Purpose: Display previously saved student results.
=========================================================
*/

void viewResults() {

    FILE *fp = fopen("results.txt", "r");

    if (fp == NULL) {
        printf("No previous results found!\n");
        return;
    }

    char line[300];

    printf("\n========== PREVIOUS QUIZ RESULTS ==========\n");

    // Read and display every saved record
    while (fgets(line, sizeof(line), fp) != NULL) {

        printf("%s", line);
    }

    fclose(fp);
}


/*
=========================================================
 FUNCTION: adminLogin()
 Developed by: Abdul Haseeb
 Purpose: Verify admin username and password.
=========================================================
*/

void adminLogin() {

    char username[30];
    char password[30];

    printf("\n========== ADMIN LOGIN ==========\n");

    printf("Enter Username: ");
    scanf("%29s", username);

    printf("Enter Password: ");
    scanf("%29s", password);

    clearInput();

    // Verify admin credentials
    if (strcmp(username, "admin") == 0 &&
        strcmp(password, "admin123") == 0) {

        printf("\nLogin Successful!\n");

        adminMenu();

    } else {

        printf("\nInvalid Username or Password!\n");
    }
}


/*
=========================================================
 FUNCTION: addQuestion()
 Developed by: Abdul Haseeb
 Purpose: Allow admin to add new quiz questions.
=========================================================
*/

void addQuestion() {

    if (totalQuestions >= MAX_QUESTIONS) {
        printf("Question bank is full!\n");
        return;
    }

    struct Question q;

    // Select question category
    printf("\nSelect Category:\n");
    printf("1. Computer\n");
    printf("2. Science\n");
    printf("3. General Knowledge\n");

    printf("Enter choice: ");

    if (scanf("%d", &q.category) != 1) {
        clearInput();
        printf("Invalid input!\n");
        return;
    }

    clearInput();

    q.category--;

    if (q.category < 0 || q.category > 2) {
        printf("Invalid category!\n");
        return;
    }

    // Enter question
    printf("Enter Question: ");

    fgets(q.question, sizeof(q.question), stdin);

    q.question[strcspn(q.question, "\n")] = '\0';

    if (strlen(q.question) == 0 ||
        strchr(q.question, '|') != NULL) {
        printf("Invalid question text!\n");
        return;
    }

    // Enter four options
    for (int i = 0; i < 4; i++) {

        printf("Enter Option %c: ", 'A' + i);

        fgets(q.options[i], sizeof(q.options[i]), stdin);

        q.options[i][strcspn(q.options[i], "\n")] = '\0';

        if (strlen(q.options[i]) == 0 ||
            strchr(q.options[i], '|') != NULL) {
            printf("Invalid option!\n");
            return;
        }
    }

    // Enter correct answer
    printf("Enter Correct Answer (A/B/C/D): ");

    scanf(" %c", &q.correctAnswer);

    clearInput();

    q.correctAnswer =
        (char)toupper((unsigned char)q.correctAnswer);

    if (q.correctAnswer < 'A' || q.correctAnswer > 'D') {
        printf("Invalid correct answer!\n");
        return;
    }

    // Add question to question array
    questions[totalQuestions++] = q;

    // Save updated question bank
    saveQuestions();

    printf("Question added successfully!\n");
}


/*
=========================================================
 FUNCTION: deleteQuestion()
 Developed by: Abdul Haseeb
 Purpose: Allow admin to delete an existing question.
=========================================================
*/

void deleteQuestion() {

    displayQuestions();

    if (totalQuestions == 0) {
        return;
    }

    int number;

    printf("\nEnter question number to delete: ");

    if (scanf("%d", &number) != 1) {
        clearInput();
        printf("Invalid input!\n");
        return;
    }

    clearInput();

    // Validate question number
    if (number < 1 || number > totalQuestions) {

        printf("Invalid question number!\n");

        return;
    }

    // Shift remaining questions to remove selected question
    for (int i = number - 1; i < totalQuestions - 1; i++) {

        questions[i] = questions[i + 1];
    }

    totalQuestions--;

    // Save updated question bank
    saveQuestions();

    printf("Question deleted successfully!\n");
}


/*
=========================================================
 FUNCTION: adminMenu()
 Developed by: Abdul Haseeb
 Purpose: Display admin panel and manage quiz system.
=========================================================
*/

void adminMenu() {

    int choice;

    do {

        printf("\n========== ADMIN PANEL ==========\n");

        printf("1. View Questions\n");
        printf("2. Add New Question\n");
        printf("3. Delete Question\n");
        printf("4. View Student Results\n");
        printf("5. Logout\n");

        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {

            clearInput();

            printf("Invalid input!\n");

            continue;
        }

        clearInput();

        // Execute admin operation
        switch (choice) {

            case 1:
                displayQuestions();
                break;

            case 2:
                addQuestion();
                break;

            case 3:
                deleteQuestion();
                break;

            case 4:
                viewResults();
                break;

            case 5:
                printf("Admin logged out.\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 5);
}


/*
=========================================================
 FUNCTION: mainMenu()
 Developed by: Saad Khan
 Purpose: Display main menu and control program flow.
=========================================================
*/

void mainMenu() {

    int choice;

    do {

        printf("\n====================================\n");

        printf("       SMART QUIZ MANAGEMENT SYSTEM\n");

        printf("====================================\n");

        printf("1. Start Quiz\n");
        printf("2. Admin Login\n");
        printf("3. View Previous Results\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {

            clearInput();

            printf("Invalid input!\n");

            continue;
        }

        clearInput();

        // Perform operation according to user choice
        switch (choice) {

            case 1:
                startQuiz();
                break;

            case 2:
                adminLogin();
                break;

            case 3:
                viewResults();
                break;

            case 4:
                printf("\nThank you for using Smart Quiz System!\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 4);
}


/*
=========================================================
 MAIN FUNCTION
 Developed by: Saad Khan
 Purpose: Initialize and execute the complete program.
=========================================================
*/

int main() {

    // Load saved questions when program starts
    loadQuestions();

    // Display main menu
    mainMenu();

    return 0;
}


/*
=========================================================
             END OF PROJECT
=========================================================
*/

