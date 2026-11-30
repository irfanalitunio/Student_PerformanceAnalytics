# IEEE Project Paper — Draft Content

> Transfer this draft into the official IEEE conference template. Replace bracketed author details. The paper must be 4–6 pages including references. Include screenshots from your own execution and actual measured test results; do not invent evidence.


## Student Performance Analytics System
**[Student Name]**, Department of Computer Systems Engineering, Sukkur IBA University, CSE-122 Computer Programming, [Semester]

### Abstract
The Student Performance Analytics System is a menu-driven C++ console application designed to maintain student records and provide basic academic analysis. It stores student IDs, names, departments, and marks in three subjects: Programming, Math, and English. The system provides record entry, listing, search, marks updating, deletion, class-level summaries, ranking, and text-file persistence. The implementation demonstrates fundamental programming concepts including variables and data types, conditional statements, switch-case selection, loops, relational operators, strings, user-defined functions, recursion, pointers, arrays, structures, enumeration, file handling, and exception handling. Input checks help prevent duplicate IDs and out-of-range marks. Records can be saved to and loaded from a text file to support persistence between sessions. The design intentionally avoids classes and other object-oriented features to remain within the course's procedural programming scope. Testing will be performed using normal, boundary, invalid, feature-specific, and file-related scenarios.

**Index Terms—** Student records, performance analytics, C++, arrays, structures, file handling, recursion.

## I. Introduction
Tracking student marks manually can make it difficult to find individual records, calculate averages, compare performance, and identify students who may need support. This project provides a simple console-based tool to organize a small set of student records and calculate basic summaries. Its objective is to apply introductory C++ concepts to a practical academic-record scenario.

## II. Problem Analysis and Requirements
The intended operator is a user managing a small class list. Inputs include student ID, name, department, and marks for three subjects. Marks are constrained to 0–100 and IDs must be unique. The application stores up to 100 records in memory. Outputs include student averages, letter grades, class average, highest/lowest performers, and ranking. The application is limited to a console interface and text-file storage.

## III. Proposed Design and Methodology
The program uses a `Student` structure and a fixed array of records. A menu is repeated using a loop; `switch` dispatches choices to individual functions. A recursive helper calculates the total of subject marks, and the average function divides the total by the number of subjects. Letter grades are represented by an enumeration. Ranking is computed using selection sort on a copy of the record array. The flowchart is provided in `docs/flowchart.md`.

## IV. Implementation
The implementation is divided into small functions for adding, displaying, searching, updating, deleting, analyzing, ranking, saving, and loading records. Input is read as text and parsed inside exception-handling blocks to reject invalid numeric values. Pointer-based record display is demonstrated by passing a record address to `printStudent`. File handling uses standard input/output file streams. Include brief code excerpts only when they support a design explanation.

## V. Testing and Results
Run the tests listed in `tests/test-cases.md`. Insert the actual inputs, observed outputs, pass/fail status, and screenshots after executing the final version. The proposed cases include normal record entry, boundary marks, invalid input, search/update/ranking, missing file and duplicate ID handling, and save/load persistence.

## VI. Limitations and Future Improvements
The program currently supports a maximum of 100 students and three fixed subjects. It has no graphical interface or database. Possible future improvements include configurable subjects, weighted grades, additional report formats, and a more flexible data-storage design, subject to course approval.

## VII. Conclusion
The project applies procedural C++ techniques to student record management and academic analysis. Its modular functions and input checks make the menu flow easier to follow, while the array/structure design, recursion, pointers, enumeration, and text-file handling demonstrate course concepts. Final conclusions should be updated after tests are run and results are verified.

## References
Add only sources actually consulted, formatted using IEEE numbered references. If no external sources are used, do not fabricate references.
