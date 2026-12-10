#include <stdio.h>
#include <time.h>

/*
    MATRIX CALCULATOR
    -----------------
    This program combines the work from the three supplied files:
      1. Addition, subtraction and transpose
      2. Matrix multiplication
      3. Matrix identification

    Matrix input is taken row by row, like the third file's input style:
    enter all elements in order, without being asked for each cell.

    The original variable names and identification logic have been kept
    wherever practical. The menu repeats until the user chooses Exit.
*/

/* ---------- Common input/output functions ---------- */

void readMatrix(int row, int col, int mat[row][col], const char name[])
{
    printf("Enter the elements of Matrix %s row by row:\n", name);

    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            scanf("%d", &mat[i][j]);
        }
    }
}

void printMatrix(int row, int col, int mat[row][col])
{
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            printf("%d\t", mat[i][j]);
        }
        printf("\n");
    }
}

/* Pause after an operation so the result remains visible until ENTER is pressed. */
void pauseForMenu(void)
{
    int ch;

    /* Clear the newline left in the input buffer by scanf. */
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* Discard remaining characters on the line. */
    }

    printf("\nPress ENTER to return to the main menu...");
    getchar();
}


/* Read dimensions for operations that use one matrix or two same-sized matrices.
   Entering 0 0 lets the user return to the main menu without leaving the program. */
int getMatrixDimensions(int *row, int *col)
{
    while (1) {
        printf("Enter rows and columns (1-5), or enter 0 0 to return to the main menu: ");

        if (scanf("%d %d", row, col) != 2) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
                /* Clear invalid input before asking again. */
            }
            printf("Invalid input. Please enter two integers.\n");
            continue;
        }

        if (*row == 0 && *col == 0) {
            return 0;
        }

        if (*row >= 1 && *row <= 5 && *col >= 1 && *col <= 5) {
            return 1;
        }

        printf("Invalid dimensions. Rows and columns must both be between 1 and 5. Try again.\n");
    }
}

/* Matrix multiplication needs three dimensions:
   rows of A, columns of A (also rows of B), and columns of B.
   Entering 0 0 0 returns to the main menu. */
int getMultiplicationDimensions(int *harry, int *potter, int *weasely)
{
    while (1) {
        printf("Enter rows and columns for Matrix A, then columns for Matrix B\n");
        printf("(all dimensions 1-5; enter 0 0 0 to return to the main menu): ");

        if (scanf("%d %d %d", harry, potter, weasely) != 3) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
                /* Clear invalid input before asking again. */
            }
            printf("Invalid input. Please enter three integers.\n");
            continue;
        }

        if (*harry == 0 && *potter == 0 && *weasely == 0) {
            return 0;
        }

        if (*harry >= 1 && *harry <= 5 &&
            *potter >= 1 && *potter <= 5 &&
            *weasely >= 1 && *weasely <= 5) {
            return 1;
        }

        printf("Invalid dimensions. Every dimension must be between 1 and 5. Try again.\n");
    }
}

/* ---------- Matrix arithmetic operations ---------- */

void addition(int row, int column,
              int A[row][column], int B[row][column],
              int C[row][column])
{
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < column; j++) {
            C[i][j] = A[i][j] + B[i][j];
        }
    }

    printf("\nResult of A + B:\n");
    printMatrix(row, column, C);
}

void subtraction(int row, int column,
                 int A[row][column], int B[row][column],
                 int C[row][column])
{
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < column; j++) {
            C[i][j] = A[i][j] - B[i][j];
        }
    }

    printf("\nResult of A - B:\n");
    printMatrix(row, column, C);
}

void transpose(int row, int column,
               int A[row][column], int C[column][row])
{
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < column; j++) {
            C[j][i] = A[i][j];
        }
    }

    printf("\nTranspose of the matrix:\n");
    printMatrix(column, row, C);
}

/* Matrix multiplication from the second file's algorithm:
   A is harry x potter, B is potter x weasely,
   and the result is harry x weasely. */
void multiplication(int harry, int potter, int weasely,
                    int sirius[harry][potter],
                    int ron[potter][weasely],
                    int hermione[harry][weasely])
{
    for (int le = 0; le < harry; le++) {
        for (int vi = 0; vi < weasely; vi++) {
            hermione[le][vi] = 0;

            for (int oso = 0; oso < potter; oso++) {
                hermione[le][vi] += sirius[le][oso] * ron[oso][vi];
            }
        }
    }

    printf("\nMatrix A:\n");
    printMatrix(harry, potter, sirius);

    printf("\nMatrix B:\n");
    printMatrix(potter, weasely, ron);

    printf("\nMatrix (A x B):\n");
    printMatrix(harry, weasely, hermione);
}

/* ---------- Matrix identification functions ---------- */
/* These functions retain the logic from matrix_Identification(10).c. */

int isNullMatrix(int row, int col, int mat[row][col])
{
    int cell = 0;

    for (int a = 0; a < row; a++) {
        for (int b = 0; b < col; b++) {
            if (mat[a][b] == 0) {
                cell++;
            }
        }
    }

    if (cell == row * col) return 1;
    else return 0;
}

int isDiagonalMatrix(int row, int col, int mat[row][col])
{
    if (row != col) return 0;

    int cell = 0;

    for (int a = 0; a < row; a++) {
        for (int b = 0; b < col; b++) {
            if (a != b && mat[a][b] == 0) {
                cell++;
            }
        }
    }

    if (row * col - cell == row) return 1;
    else return 0;
}

int isInverseDiagonalMatrix(int row, int col, int mat[row][col])
{
    if (row != col) return 0;

    int cell = 0;
    int d = 0;

    for (int a = 0; a < row; a++) {
        for (int b = 0; b < col; b++) {
            if (mat[a][b] == 0) {
                cell++;
            }

            if (b == row - 1 - a && mat[a][b] != 0) {
                d++;
            }
        }
    }

    if (row * col - cell == d) return 1;
    else return 0;
}

int isUpperTriangularMatrix(int row, int col, int mat[row][col])
{
    if (row != col) return 0;

    int cell = 0;

    for (int a = 0; a < row; a++) {
        for (int b = 0; b < a; b++) {
            if (mat[a][b] == 0) {
                cell++;
            }
        }
    }

    int total = 0;
    for (int i = 1; i <= row - 1; i++) {
        total += i;
    }

    if (cell == total) return 1;
    else return 0;
}

int isLowerTriangularMatrix(int row, int col, int mat[row][col])
{
    if (row != col) return 0;

    int cell = 0;

    for (int a = 0; a < row; a++) {
        for (int b = col - 1; b > a; b--) {
            if (mat[a][b] == 0) {
                cell++;
            }
        }
    }

    int total = 0;
    for (int i = 1; i <= row - 1; i++) {
        total += i;
    }

    if (cell == total) return 1;
    else return 0;
}

int isSymmetricMatrix(int row, int col, int mat[row][col])
{
    if (row != col) return 0;

    int cell = 0;
    int trans_mat[row][col];

    for (int a = 0; a < row; a++) {
        for (int b = 0; b < col; b++) {
            trans_mat[b][a] = mat[a][b];
        }
    }

    for (int a = 0; a < row; a++) {
        for (int b = 0; b < col; b++) {
            if (trans_mat[a][b] == mat[a][b]) {
                cell++;
            }
        }
    }

    if (cell == row * col) return 1;
    else return 0;
}

int isSkewSymmetricMatrix(int row, int col, int mat[row][col])
{
    if (row != col) return 0;

    int cell = 0;
    int trans_mat[row][col];

    for (int a = 0; a < row; a++) {
        for (int b = 0; b < col; b++) {
            trans_mat[b][a] = mat[a][b];
        }
    }

    for (int a = 0; a < row; a++) {
        for (int b = 0; b < col; b++) {
            if (trans_mat[a][b] == -mat[a][b]) {
                cell++;
            }
        }
    }

    if (cell == row * col) return 1;
    else return 0;
}

int isScalarMatrix(int row, int col, int mat[row][col])
{
    if (row != col) return 0;

    int cell = 0;
    int element = mat[0][0];
    int diagonal = isDiagonalMatrix(row, col, mat);

    if (diagonal != 0) {
        for (int a = 0; a < row; a++) {
            for (int b = 0; b < col; b++) {
                if (a == b && mat[a][b] == element) {
                    cell++;
                }
            }
        }
    }

    if (cell == row) return 1;
    else return 0;
}

int isIdentityMatrix(int row, int col, int mat[row][col])
{
    int cell = 0;
    int scalar = isScalarMatrix(row, col, mat);

    if (scalar != 0) {
        for (int a = 0; a < row; a++) {
            for (int b = 0; b < col; b++) {
                if (a == b && mat[a][b] == 1) {
                    cell++;
                }
            }
        }
    }

    if (cell == row) return 1;
    else return 0;
}

int isConstantMatrix(int row, int col, int mat[row][col])
{
    int cell = 0;
    int element = mat[0][0];

    for (int a = 0; a < row; a++) {
        for (int b = 0; b < col; b++) {
            if (mat[a][b] == element) {
                cell++;
            }
        }
    }

    if (cell == row * col) return 1;
    else return 0;
}

int isNonZeroMatrix(int row, int col, int mat[row][col])
{
    int cell = 0;

    for (int a = 0; a < row; a++) {
        for (int b = 0; b < col; b++) {
            if (mat[a][b] != 0) {
                cell++;
            }
        }
    }

    if (cell > 0) return 1;
    else return 0;
}

int isPositiveMatrix(int row, int col, int mat[row][col])
{
    int cell = 0;

    for (int a = 0; a < row; a++) {
        for (int b = 0; b < col; b++) {
            if (mat[a][b] <= 0) {
                cell++;
            }
        }
    }

    if (cell == 0) return 1;
    else return 0;
}

int isNegativeMatrix(int row, int col, int mat[row][col])
{
    int cell = 0;

    for (int a = 0; a < row; a++) {
        for (int b = 0; b < col; b++) {
            if (mat[a][b] < 0) {
                cell++;
            }
        }
    }

    if (cell == row * col) return 1;
    else return 0;
}

int isSparseMatrix(int row, int col, int mat[row][col])
{
    int cell = 0;

    for (int a = 0; a < row; a++) {
        for (int b = 0; b < col; b++) {
            if (mat[a][b] == 0) {
                cell++;
            }
        }
    }

    if (cell > (row * col) / 2) return 1;
    else return 0;
}

int isDenseMatrix(int row, int col, int mat[row][col])
{
    int cell = 0;

    for (int a = 0; a < row; a++) {
        for (int b = 0; b < col; b++) {
            if (mat[a][b] == 0) {
                cell++;
            }
        }
    }

    if (cell <= (row * col) / 2) return 1;
    else return 0;
}

int isStrictlyUpperTriangularMatrix(int row, int col, int mat[row][col])
{
    int cell = 0;
    int utriangle = isUpperTriangularMatrix(row, col, mat);

    if (utriangle != 0) {
        for (int a = 0; a < row; a++) {
            for (int b = 0; b < col; b++) {
                if (a == b && mat[a][b] == 0) {
                    cell++;
                }
            }
        }
    }

    if (cell == row) return 1;
    else return 0;
}

int isStrictlyLowerTriangularMatrix(int row, int col, int mat[row][col])
{
    int cell = 0;
    int ltriangle = isLowerTriangularMatrix(row, col, mat);

    if (ltriangle != 0) {
        for (int a = 0; a < row; a++) {
            for (int b = 0; b < col; b++) {
                if (a == b && mat[a][b] == 0) {
                    cell++;
                }
            }
        }
    }

    if (cell == row) return 1;
    else return 0;
}

/* Print every matrix category recognized by the identification functions. */
void identifyMatrix(int row, int col, int mat[row][col])
{
    printf("\nMatrix:\n");
    printMatrix(row, col, mat);

    printf("\nMatrix identification results:\n");

    if (row == 1) printf("- Row Matrix\n");
    if (col == 1) printf("- Column Matrix\n");
    if (row != col && row > 1 && col > 1) printf("- Rectangular Matrix\n");
    if (row == col && row > 1 && col > 1) printf("- Square Matrix\n");

    if (isNullMatrix(row, col, mat)) printf("- Null Matrix\n");
    if (isDiagonalMatrix(row, col, mat)) printf("- Diagonal Matrix\n");
    if (isInverseDiagonalMatrix(row, col, mat)) printf("- Inverse Diagonal Matrix\n");
    if (isScalarMatrix(row, col, mat)) printf("- Scalar Matrix\n");
    if (isIdentityMatrix(row, col, mat)) printf("- Identity Matrix\n");
    if (isLowerTriangularMatrix(row, col, mat)) printf("- Lower Triangular Matrix\n");
    if (isUpperTriangularMatrix(row, col, mat)) printf("- Upper Triangular Matrix\n");
    if (isSymmetricMatrix(row, col, mat)) printf("- Symmetric Matrix\n");
    if (isSkewSymmetricMatrix(row, col, mat)) printf("- Skew-Symmetric Matrix\n");
    if (isConstantMatrix(row, col, mat)) printf("- Constant Matrix\n");
    if (isNonZeroMatrix(row, col, mat)) printf("- NonZero Matrix\n");
    if (isPositiveMatrix(row, col, mat)) printf("- Positive Matrix\n");
    if (isNegativeMatrix(row, col, mat)) printf("- Negative Matrix\n");
    if (isSparseMatrix(row, col, mat)) printf("- Sparse Matrix\n");
    if (isDenseMatrix(row, col, mat)) printf("- Dense Matrix\n");
    if (isStrictlyLowerTriangularMatrix(row, col, mat)) printf("- Strictly Lower Triangular Matrix\n");
    if (isStrictlyUpperTriangularMatrix(row, col, mat)) printf("- Strictly Upper Triangular Matrix\n");
}

/* ---------- File handling: operation history ---------- */

/* Write a matrix to the history file in a readable row-by-row format. */
void writeMatrixToFile(FILE *file, int row, int col, int mat[row][col])
{
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) fprintf(file, "%d\t", mat[i][j]);
        fprintf(file, "\n");
    }
}

/* Add an operation name and timestamp to the history file. */
void writeHistoryHeader(FILE *file, const char operation[])
{
    time_t now = time(NULL);
    struct tm *currentTime = localtime(&now);
    fprintf(file, "\n========================================\nOperation: %s\n", operation);
    if (currentTime != NULL) {
        fprintf(file, "Date and time: %04d-%02d-%02d %02d:%02d:%02d\n",
                currentTime->tm_year + 1900, currentTime->tm_mon + 1,
                currentTime->tm_mday, currentTime->tm_hour,
                currentTime->tm_min, currentTime->tm_sec);
    }
    fprintf(file, "========================================\n");
}

/* Save addition or subtraction, including both inputs and the result. */
void saveTwoMatrixHistory(const char operation[], int row, int col,
                          int A[row][col], int B[row][col], int C[row][col])
{
    FILE *file = fopen("matrix_history.txt", "a");
    if (file == NULL) {
        printf("\nWarning: Could not open matrix_history.txt. History was not saved.\n");
        return;
    }
    writeHistoryHeader(file, operation);
    fprintf(file, "Matrix A (%d x %d):\n", row, col);
    writeMatrixToFile(file, row, col, A);
    fprintf(file, "Matrix B (%d x %d):\n", row, col);
    writeMatrixToFile(file, row, col, B);
    fprintf(file, "Result matrix (%d x %d):\n", row, col);
    writeMatrixToFile(file, row, col, C);
    fclose(file);
    printf("\nOperation saved to history.\n");
}

/* Save a transpose operation. */
void saveTransposeHistory(int row, int col, int A[row][col], int C[col][row])
{
    FILE *file = fopen("matrix_history.txt", "a");
    if (file == NULL) {
        printf("\nWarning: Could not open matrix_history.txt. History was not saved.\n");
        return;
    }
    writeHistoryHeader(file, "Matrix Transpose");
    fprintf(file, "Original matrix (%d x %d):\n", row, col);
    writeMatrixToFile(file, row, col, A);
    fprintf(file, "Transpose (%d x %d):\n", col, row);
    writeMatrixToFile(file, col, row, C);
    fclose(file);
    printf("\nOperation saved to history.\n");
}

/* Save matrix multiplication, including both inputs and the result. */
void saveMultiplicationHistory(int harry, int potter, int weasely,
                               int sirius[harry][potter], int ron[potter][weasely],
                               int hermione[harry][weasely])
{
    FILE *file = fopen("matrix_history.txt", "a");
    if (file == NULL) {
        printf("\nWarning: Could not open matrix_history.txt. History was not saved.\n");
        return;
    }
    writeHistoryHeader(file, "Matrix Multiplication");
    fprintf(file, "Matrix A (%d x %d):\n", harry, potter);
    writeMatrixToFile(file, harry, potter, sirius);
    fprintf(file, "Matrix B (%d x %d):\n", potter, weasely);
    writeMatrixToFile(file, potter, weasely, ron);
    fprintf(file, "Result matrix (%d x %d):\n", harry, weasely);
    writeMatrixToFile(file, harry, weasely, hermione);
    fclose(file);
    printf("\nOperation saved to history.\n");
}

/* Save the matrix and every identification category reported by the program. */
void saveIdentificationHistory(int row, int col, int mat[row][col])
{
    FILE *file = fopen("matrix_history.txt", "a");
    if (file == NULL) {
        printf("\nWarning: Could not open matrix_history.txt. History was not saved.\n");
        return;
    }
    writeHistoryHeader(file, "Matrix Identification");
    fprintf(file, "Input matrix (%d x %d):\n", row, col);
    writeMatrixToFile(file, row, col, mat);
    fprintf(file, "Identified as:\n");
    if (row == 1) fprintf(file, "- Row Matrix\n");
    if (col == 1) fprintf(file, "- Column Matrix\n");
    if (row != col && row > 1 && col > 1) fprintf(file, "- Rectangular Matrix\n");
    if (row == col && row > 1 && col > 1) fprintf(file, "- Square Matrix\n");
    if (isNullMatrix(row,col,mat)) fprintf(file, "- Null Matrix\n");
    if (isDiagonalMatrix(row,col,mat)) fprintf(file, "- Diagonal Matrix\n");
    if (isInverseDiagonalMatrix(row,col,mat)) fprintf(file, "- Inverse Diagonal Matrix\n");
    if (isScalarMatrix(row,col,mat)) fprintf(file, "- Scalar Matrix\n");
    if (isIdentityMatrix(row,col,mat)) fprintf(file, "- Identity Matrix\n");
    if (isLowerTriangularMatrix(row,col,mat)) fprintf(file, "- Lower Triangular Matrix\n");
    if (isUpperTriangularMatrix(row,col,mat)) fprintf(file, "- Upper Triangular Matrix\n");
    if (isSymmetricMatrix(row,col,mat)) fprintf(file, "- Symmetric Matrix\n");
    if (isSkewSymmetricMatrix(row,col,mat)) fprintf(file, "- Skew-Symmetric Matrix\n");
    if (isConstantMatrix(row,col,mat)) fprintf(file, "- Constant Matrix\n");
    if (isNonZeroMatrix(row,col,mat)) fprintf(file, "- NonZero Matrix\n");
    if (isPositiveMatrix(row,col,mat)) fprintf(file, "- Positive Matrix\n");
    if (isNegativeMatrix(row,col,mat)) fprintf(file, "- Negative Matrix\n");
    if (isSparseMatrix(row,col,mat)) fprintf(file, "- Sparse Matrix\n");
    if (isDenseMatrix(row,col,mat)) fprintf(file, "- Dense Matrix\n");
    if (isStrictlyLowerTriangularMatrix(row,col,mat)) fprintf(file, "- Strictly Lower Triangular Matrix\n");
    if (isStrictlyUpperTriangularMatrix(row,col,mat)) fprintf(file, "- Strictly Upper Triangular Matrix\n");
    fclose(file);
    printf("\nOperation saved to history.\n");
}

/* Display all saved operations. */
void showHistory(void)
{
    FILE *file = fopen("matrix_history.txt", "r");
    int ch;
    printf("\n=========================================\n");
    printf("          MATRIX CALCULATOR HISTORY\n");
    printf("=========================================\n\n");
    if (file == NULL) {
        printf("No history found yet. Complete an operation first.\n");
        return;
    }
    ch = fgetc(file);
    if (ch == EOF) {
        printf("Your history is empty.\n");
        fclose(file);
        return;
    }
    putchar(ch);
    while ((ch = fgetc(file)) != EOF) putchar(ch);
    fclose(file);
}

/* ---------- Main menu ---------- */

int main(void)
{
    int option;

    printf("=========================================\n");
    printf("          WELCOME TO MATRIX CALCULATOR\n");
    printf("=========================================\n");

    while (1) {
        printf("\n--------------- MAIN MENU ---------------\n");
        printf("1. Addition of two matrices\n");
        printf("2. Subtraction of two matrices\n");
        printf("3. Multiplication of two matrices\n");
        printf("4. Transpose of a matrix\n");
        printf("5. Matrix identification\n");
        printf("6. View operation history\n");
        printf("0. Exit\n");
        printf("-----------------------------------------\n");
        printf("Choose an option: ");

        if (scanf("%d", &option) != 1) {
            printf("Invalid input. Please enter a number.\n");
            return 1;
        }

        if (option == 0) {
            printf("\nThank you for using Matrix Calculator!\n");
            break;
        }

        switch (option) {
            case 1: {
                printf("\n=========================================\n");
                printf("       WELCOME TO MATRIX ADDITION CENTER\n");
                printf("=========================================\n\n");

                int row, column;

                if (!getMatrixDimensions(&row, &column)) {
                    break; /* User chose to return to the main menu. */
                }

                int A[row][column], B[row][column], C[row][column];

                readMatrix(row, column, A, "A");
                readMatrix(row, column, B, "B");

                printf("\nMatrix A:\n");
                printMatrix(row, column, A);
                printf("\nMatrix B:\n");
                printMatrix(row, column, B);

                addition(row, column, A, B, C);
                saveTwoMatrixHistory("Matrix Addition", row, column, A, B, C);
                pauseForMenu();
                break;
            }

            case 2: {
                printf("\n=========================================\n");
                printf("      WELCOME TO MATRIX SUBTRACTION CENTER\n");
                printf("=========================================\n\n");

                int row, column;

                if (!getMatrixDimensions(&row, &column)) {
                    break; /* User chose to return to the main menu. */
                }

                int A[row][column], B[row][column], C[row][column];

                readMatrix(row, column, A, "A");
                readMatrix(row, column, B, "B");

                printf("\nMatrix A:\n");
                printMatrix(row, column, A);
                printf("\nMatrix B:\n");
                printMatrix(row, column, B);

                subtraction(row, column, A, B, C);
                saveTwoMatrixHistory("Matrix Subtraction", row, column, A, B, C);
                pauseForMenu();
                break;
            }

            case 3: {
                printf("\n=========================================\n");
                printf("     WELCOME TO MATRIX MULTIPLICATION CENTER\n");
                printf("=========================================\n\n");

                int harry, potter, weasely;

                if (!getMultiplicationDimensions(&harry, &potter, &weasely)) {
                    break; /* User chose to return to the main menu. */
                }

                /* Matrix B must have potter rows for A x B to be possible. */
                int sirius[harry][potter];
                int ron[potter][weasely];
                int hermione[harry][weasely];

                readMatrix(harry, potter, sirius, "A");
                readMatrix(potter, weasely, ron, "B");

                multiplication(harry, potter, weasely,
                               sirius, ron, hermione);
                saveMultiplicationHistory(harry, potter, weasely,
                                           sirius, ron, hermione);
                pauseForMenu();
                break;
            }

            case 4: {
                printf("\n=========================================\n");
                printf("        WELCOME TO MATRIX TRANSPOSE CENTER\n");
                printf("=========================================\n\n");

                int row, column;

                if (!getMatrixDimensions(&row, &column)) {
                    break; /* User chose to return to the main menu. */
                }

                int A[row][column];
                int C[column][row];

                readMatrix(row, column, A, "A");

                printf("\nOriginal matrix:\n");
                printMatrix(row, column, A);

                transpose(row, column, A, C);
                saveTransposeHistory(row, column, A, C);
                pauseForMenu();
                break;
            }

            case 5: {
                printf("\n=========================================\n");
                printf("       WELCOME TO MATRIX IDENTIFICATION CENTER\n");
                printf("=========================================\n\n");

                int row, col;

                if (!getMatrixDimensions(&row, &col)) {
                    break; /* User chose to return to the main menu. */
                }

                int mat[row][col];

                readMatrix(row, col, mat, "A");
                identifyMatrix(row, col, mat);
                saveIdentificationHistory(row, col, mat);
                pauseForMenu();
                break;
            }

            case 6: {
                showHistory();
                pauseForMenu();
                break;
            }

            default:
                printf("Invalid option. Please choose from the menu.\n");
        }
    }

    return 0;
}
