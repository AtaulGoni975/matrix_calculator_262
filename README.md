# 🧮 Matrix Calculator

A C programming project developed as a team project to simplify matrix-related calculations and identify different types of matrices.

The **Matrix Calculator** is a menu-driven program that allows users to perform basic matrix operations, identify various matrix properties, and maintain a record of previous operations through a built-in history system.

## ✨ Features

The program currently supports the following operations:

### 1. Matrix Addition
- Adds two matrices of the same dimensions.
- Displays the resulting matrix.
- Saves the operation to history.

### 2. Matrix Subtraction
- Subtracts one matrix from another.
- Displays the resulting matrix.
- Saves the operation to history.

### 3. Matrix Multiplication
- Multiplies two compatible matrices.
- Automatically handles the required dimensions for multiplication.
- Saves both input matrices and the resulting matrix to history.

### 4. Matrix Transpose
- Calculates the transpose of a given matrix.
- Supports both square and rectangular matrices.
- Saves the original and transposed matrices to history.

### 5. Matrix Identification

Identifies different types of matrices based on their properties, including:

- Row Matrix
- Column Matrix
- Rectangular Matrix
- Square Matrix
- Null Matrix
- Diagonal Matrix
- Inverse Diagonal Matrix
- Scalar Matrix
- Identity Matrix
- Upper Triangular Matrix
- Lower Triangular Matrix
- Symmetric Matrix
- Skew-Symmetric Matrix
- Constant Matrix
- Non-Zero Matrix
- Positive Matrix
- Negative Matrix
- Sparse Matrix
- Dense Matrix
- Strictly Upper Triangular Matrix
- Strictly Lower Triangular Matrix

The identification results are also saved to history.

### 6. Operation History

A built-in history system that keeps track of previously performed operations using C file handling.

- Automatically saves completed matrix operations.
- Records the date and time of each operation.
- Stores input matrices and their corresponding results.
- Saves matrix identification results.
- Allows users to view previously performed operations directly from the main menu.
- Preserves previous records even after the program is closed.

**History File:** `matrix_history.txt`

## ⚙️ Limitations

- Maximum matrix dimensions: **5 × 5**.
- Matrix elements are entered as integers.
- Matrix addition and subtraction require matrices of identical dimensions.
- Matrix multiplication requires compatible dimensions.
- The program runs in a console environment.

## 🛠️ Technologies Used

- **Programming Language:** C
- **Compiler:** GCC (or another compiler supporting C99)
- **Libraries:** `stdio.h`, `time.h`
- **Concepts:** Functions, loops, conditional statements, multidimensional arrays, variable-length arrays, file handling, and modular programming.

## 🚀 How to Run

1. Clone this repository:

   ```bash
   git clone https://github.com/your-username/Matrix-Calculator.git
   ```

2. Navigate to the project directory:

   ```bash
   cd Matrix-Calculator
   ```

3. Compile the source code:

   ```bash
   gcc Matrix_Calculator.c -o matrix_calculator -std=c99
   ```

4. Run the program:

   ```bash
   ./matrix_calculator
   ```

   On Windows:

   ```bash
   matrix_calculator.exe
   ```

## 👥 Team Contributions

This project was developed collaboratively by three team members.

| Team Member | Contribution |
|---|---|
| [Samin](https://github.com/SaminYeser) | Matrix Addition, Subtraction, and Transpose |
| [Saqib](https://github.com/SaQ1B-a) | Matrix Multiplication |
| [Your Name](https://github.com/AtaulGoni975) | Matrix Identification and Operation History |

Each member worked on a different part of the project, and the individual implementations were combined into a single menu-driven Matrix Calculator.

## 🎯 Project Objective

The main objective of this project is to apply fundamental C programming concepts to solve practical problems from Linear Algebra.

Rather than creating a calculator limited to basic arithmetic, we wanted to build a dedicated tool that could perform matrix operations, recognize a wide variety of matrix types, and maintain a history of previous calculations.

---

**Developed with C ❤️**
