# RhombixTechnologies_Tasks

## Task 2: Write Test Cases for a Calculator Application
**Domain:** QA & Software Testing

This repository contains test cases for a basic calculator app (addition, subtraction, multiplication and division), covering valid and invalid inputs.

## Files
- `Calculator_Test_Cases_Rhombix.xlsx`: 32 test cases (8 per operation) in the format Test Case ID, Test Description, Input, Expected Result, Actual Result and Status. It also has a second sheet listing valid and invalid inputs.
- `calculator.c`: a C program that runs the same 32 test cases automatically and prints Pass or Fail for each.

## How the testing was done
1. **Manual testing:** every test case was run by hand on the default Calculator app of a Samsung A04s phone, and the results were recorded in the Excel file.
2. **Automated testing:** the same 32 cases were run against a calculator written in C (`calculator.c`). Note that this is a separate program from the phone calculator.

## Results
- Manual testing (Samsung A04s): 32 Pass, 0 Fail
- Automated testing (C program): 32 Pass, 0 Fail

## How to run the C program
Compile and run with any C compiler, for example: `gcc calculator.c -o calculator` and then `./calculator`
