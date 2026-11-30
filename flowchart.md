# Program Flow / Pseudocode

```text
START
  Print welcome
  REPEAT
    Display menu
    Read and validate menu choice (exception handling)
    SWITCH choice
      1: Add student (validate ID, unique ID, name, marks)
      2: Display all students
      3: Search by ID
      4: Update marks
      5: Delete record
      6: Calculate class average and identify highest/lowest
      7: Sort copy by average and display ranking
      8: Save records to text file
      9: Load records from text file
      0: Print goodbye
    END SWITCH
  UNTIL choice is 0
END
```

## Main logic notes
- Student data is stored in a fixed array of `Student` structures.
- The average is computed by `averageOf()` using the recursive helper `recursiveTotal()`.
- Grade is assigned through `gradeFromAverage()` and `Grade` enumeration.
- Ranking uses selection sort on a temporary copy, so the original student list order is unchanged.
- File records use pipe separators: `ID|Name|Department|Programming|Math|English`.
