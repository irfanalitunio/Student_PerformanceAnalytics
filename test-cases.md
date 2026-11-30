# Test Cases and Evidence

**Important:** Expected results below are test plans. Run them yourself and fill the Actual Result and Pass/Fail columns with observed outputs before submission.


| Test | Purpose | Input / steps | Expected result | Actual result | Pass/Fail |
|---|---|---|---|---|
| 1 | Normal operation | Add ID 101, name `Ayesha Khan`, dept `CSE`, marks 90, 80, 70; display records | Record appears; average 80.00; grade B | Fill after run | Fill |
| 2 | Boundary values | Add student with marks 0, 100, 100 | Accepts marks; average 66.67; grade D | Fill after run | Fill |
| 3 | Invalid input | At marks prompt enter `abc`, then `-1`, then `101`, then enter valid marks | Rejects malformed and out-of-range marks; accepts valid input | Fill after run | Fill |
| 4 | Feature-specific | Search for existing ID 101; then update marks to 100, 100, 100; rank | Search finds record; update works; ranking shows this student at top if no higher average | Fill after run | Fill |
| 5 | Edge/error scenario | Search an ID not in list; attempt duplicate ID; load when `students.txt` is absent (in a fresh folder) | Clear not-found/duplicate messages; missing file handled without crash | Fill after run | Fill |
| 6 | Persistence (extra) | Save records; close app; restart; load file; display | Valid saved records restored | Fill after run | Fill |


## Evidence to capture
- Screenshot of main menu
- Screenshot showing 2–3 records and their calculated averages/grades
- Screenshot of class analytics
- Screenshot of ranking
- Screenshot showing validation rejecting bad marks
- Screenshot after successful save/load
