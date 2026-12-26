# Quiz Application using Arrays, Strings and File Handling

## Project description
A menu-driven C mini project that conducts a five-question multiple-choice quiz, calculates the score and percentage, saves each result in `quiz_results.txt`, and displays previously saved results.

## Features
1. Take a quiz using four options (A-D).
2. Validate answer input.
3. Calculate score and percentage.
4. Save student name, score and total questions to a text file.
5. View previous results.

## Syllabus concepts
- Module 1: arrays, strings, operators, decision making and loops.
- Module 2: functions, file handling (`fopen`, `fprintf`, `fgets`, `fclose`) and error checking.

## Compile and run
Using GCC:

```bash
gcc quiz_application.c -o quiz_application
./quiz_application
```

On Windows (MinGW):

```bash
gcc quiz_application.c -o quiz_application.exe
quiz_application.exe
```

The program creates `quiz_results.txt` in the current working directory after the first quiz result is saved.

## Files
- `quiz_application.c` — source code
- `quiz_results.txt` — created automatically at runtime

## Student
DIVYA K

## Register number
7376261CS187
