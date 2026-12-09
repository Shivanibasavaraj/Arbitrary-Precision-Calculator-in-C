# Arbitrary Precision Calculator (APC) in C

## Project Overview

The Arbitrary Precision Calculator (APC) is a command-line calculator developed using the C programming language. It performs arithmetic operations on very large integers that cannot be handled by standard integer data types such as `int` and `long`.

The project uses linked lists to store and process individual digits, enabling arithmetic operations on numbers of arbitrary length.

## Features

- Performs arithmetic operations on large integers.
- Supports addition.
- Supports subtraction.
- Supports multiplication.
- Supports division (if implemented).
- Handles numbers beyond standard integer limits.
- Uses linked lists for digit representation.
- Supports command-line input and output.

## Technologies Used

- Programming Language: C
- Data Structures: Linked Lists
- Dynamic Memory Allocation
- Pointers
- File Handling (if applicable)

## Concepts Implemented

- Singly linked lists.
- Dynamic memory allocation.
- Pointer manipulation.
- Arithmetic algorithms.
- Carry and borrow handling.
- Digit-by-digit computation.
- Command-line argument processing.

## How It Works

1. Reads large integer operands.
2. Converts the numbers into linked-list representations.
3. Performs the selected arithmetic operation.
4. Handles carry and borrow conditions where required.
5. Displays the final result.

## Compilation

Compile the source files using GCC:

```bash
gcc *.c -o apc
```

## Execution

```bash
./apc
```

Provide the operands and arithmetic operation according to the program's input format.

## Applications

- Large integer arithmetic.
- Cryptographic computations.
- Mathematical computation systems.
- Applications requiring precision beyond built-in integer limits.

## Learning Outcomes

- Understanding linked-list implementation.
- Performing arithmetic using data structures.
- Handling large numbers without integer overflow.
- Improving pointer manipulation skills.
- Understanding dynamic memory allocation.
- Developing modular C applications.

## Author

Shivani B.
