# TermTrainer

A C++ console flashcard trainer for university terms. It asks you a term, you type the definition, and it keeps score. The terms you keep missing come back first, so practice goes where it is needed instead of over the ones you already know.

Built as the Programming I course project at Innovation University.

## What it does

- Loads the terms and definitions from `terms.txt` (30 real terms from Storage, Computer Networks and Programming are included).
- Practise: asks up to 10 terms in one session, weakest first. You type the definition, and the program says RIGHT or WRONG and shows the correct definition.
- The answer is compared ignoring capitals, punctuation and extra spaces, so "Volatile memory!" and "volatile memory" count as the same answer.
- Any term you miss comes back once more at the end of the same session (second chance), and it is asked first in the next session.
- The session ends with your score, a PASS / NOT YET / WEAK status against the pass mark, and the weakest terms in the bank.
- Add a term: adds your own term and definition to `terms.txt`.
- Show progress: a table of every term with how many times it was asked, how often you were right, and the accuracy percentage, plus the terms to practise next.
- Reset progress: sets all the counters back to zero, keeping the terms.
- Progress is saved in `progress.txt`, so it survives between runs.

## Files

- `main.cpp` - the whole program.
- `terms.txt` - the term bank, one term per line, in the form `term | definition`. Lines starting with `#` are comments. Add your own terms here, or from option 2 in the menu.
- `progress.txt` - created by the program the first time you practise. Delete it to start from zero.

## Run it in Visual Studio

1. Open Visual Studio: **File > New > Project > Console App** (C++), name it `TermTrainer`, and click **Create**.
2. In Solution Explorer, right-click **Source Files > Add > New Item > C++ File (.cpp)**, name it `main.cpp`, and paste the whole contents of `main.cpp` from this repository into it.
3. Copy `terms.txt` into the project folder (the folder that contains your `.vcxproj` file), so the program can find it.
4. Press **Ctrl+F5** (Start Without Debugging).

## Build and run from a command line

```
g++ main.cpp -o termtrainer
./termtrainer
```

Keep `terms.txt` in the same folder as the program. On Windows the executable is `termtrainer.exe`.

## How the course concepts are used

- Welcome message and a numbered menu with five options, including Exit: `printBanner()`, `printMenu()`
- `cin` and `cout` for interaction: `readInt()`, `readLine()`, `readYesNo()`, and every screen
- Meaningful variable names and types (`int`, `double`, `char`, `string`, `bool`) and constants: the `Term` struct; `MAX_TERMS`, `MAX_LEN`, `PASS_MARK`, `SESSION_TERMS`, `TERMS_FILE`, `PROGRESS_FILE`
- Two calculations: the accuracy percentage in `accuracy()`, and the weakness score in `weakness()` that decides which term is asked first
- `if` / `else if` / `else` with a nested `if` and logical operators: `readInt()` (nested `if` with `&&`), `readLine()`, the status message in `practise()`
- `switch` on the main menu with `case`, `break` and `default`: `main()`
- `do-while` keeping the menu running until Exit: `main()`
- `for` loop for a repeated task, and nested `for` loops: the questions in `practise()`, the sort in `buildOrder()`, the table in `showProgress()`
- Input validation with a retry: a menu choice that is not a number or out of range, an answer that is too short or too long, a term that already exists, a definition under five characters, and a y/n question
- Readable results with a calculated value and a status message: the score percentage, the PASS / NOT YET / WEAK status, and the accuracy table

The same map is written as a comment at the top of `main.cpp`.

## Team

Programming I course project.

- ENG Mohamed Hamdy Mohamed Ahmed (26030054) - developer
- ENG Yostos Raouf Hosney (26030186)
- ENG Mohamed Sharaf Ismail Ismail (26030003)
- ENG Mohamed Reda Elsayed Mohamed (26030206)
- ENG Mohamed Salah Elsyd (26030313)

Innovation University, Faculty of Computers and Information Technology.
