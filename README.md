# Corner Grocery Item-Tracking Program (CS-210 Project Three)

A C++ console application that analyzes a grocery store's daily purchase records.
The program reads a text file of items purchased throughout the day, counts how
many times each item appears, and lets the user explore that data through a menu.

## Features

- **Look up a single item** and see how many times it was purchased
- **Print every item** with its purchase frequency
- **Print a histogram** that represents each item's frequency with asterisks
- **Automatic backup**: on startup the program writes all item counts to
  `frequency.dat` so the aggregated data is preserved

## Project Structure

| File | Purpose |
|------|---------|
| `main.cpp` | Menu, user input, and program flow |
| `GroceryTracker.h` | Class interface (declarations) |
| `GroceryTracker.cpp` | Class implementation (file I/O and counting logic) |
| `CS210_Project_Three_Input_File.txt` | Sample input data |
| `CMakeLists.txt` | Build configuration |

## Build and Run

```bash
g++ -std=c++20 main.cpp GroceryTracker.cpp -o grocer
./grocer
```

---

## Reflection

### Summarize the project and what problem it was solving.

The Corner Grocer needed a way to understand which produce items sell most often
so they can make smarter decisions about how to arrange their store and manage
inventory. They had a text file listing every item purchased during the day, but
a raw list of words isn't useful on its own. This program solves that problem by
reading the file, tallying how often each item appears, and presenting the totals
in three ways: a targeted lookup for one item, a full list of all frequencies, and
a visual histogram. It turns an unsorted log of purchases into information the
store can actually act on.

### What did you do particularly well?

I separated the program into clear responsibilities. All of the data logic lives
in a `GroceryTracker` class, while `main.cpp` only handles the menu and user
interaction. This keeps each file focused and easy to follow. I also put real
effort into input validation: the `GetValidatedChoice` function rejects letters,
out-of-range numbers, and bad input without ever crashing or looping out of
control, which makes the program feel reliable to use. Choosing a `std::map` to
store the counts was a good fit too, because it keeps every item sorted
alphabetically automatically, so the "print all" and histogram outputs come out in
a clean, predictable order with no extra sorting code.

### Where could you enhance your code?

There are several improvements I would make. First, item lookups are currently
case-sensitive, so searching for "cranberries" would not match "Cranberries" in
the file. Normalizing both the stored keys and the search term to a single case
would make the feature more forgiving and user-friendly. Second, if performance
ever mattered for a much larger dataset, switching from `std::map` to
`std::unordered_map` would change lookups from O(log n) to average O(1), though I
would need to add my own sorting step for the ordered output. Third, the histogram
prints one asterisk per purchase, which works for small numbers but would run off
the screen for large counts; scaling each bar (for example, one asterisk per five
purchases) would keep it readable. Finally, I learned that my header and source
files were named with a lowercase letter that didn't exactly match the casing in my
`#include` statements. This compiled fine on a case-insensitive system but would
fail on Linux. Matching filenames to includes exactly makes the project portable
across every operating system, which matters for code that lives in a shared
repository.

### Which pieces of the code did you find most challenging to write, and how did you overcome this?

The most challenging part was handling invalid user input cleanly. My early
attempts would get stuck in an infinite loop when a user typed a letter instead of
a number, because the failed read left the bad characters sitting in the input
buffer. I overcame this by learning to call `std::cin.clear()` to reset the error
state and `std::cin.ignore()` to discard the leftover characters before prompting
again. Understanding how the input stream behaves when a read fails was the key
insight. The C++ reference documentation on `cin` and stream states, along with
walking through the logic step by step, were what helped me solve it. I'm adding
cppreference.com and the habit of writing small test cases for edge inputs to my
support network.

### What skills from this project will be particularly transferable?

The biggest transferable skill is separating a program into a clean interface and
implementation using a class. Almost every larger project is built this way, and
practicing it here makes that habit second nature. Reading from and writing to
files is a fundamental skill that applies far beyond this one program, as is
defensive input validation, which is essential anywhere a program accepts data
from a user. Working with a map data structure to count and group data is a pattern
that shows up constantly in real software, from analytics to text processing.

### How did you make this program maintainable, readable, and adaptable?

I kept the program maintainable by giving each function a single, clear job and by
hiding the data behind the `GroceryTracker` class, so the rest of the program never
touches the map directly. If I needed to change how data is stored, I would only
have to edit the class, not `main.cpp`. For readability, I used descriptive names
like `GetFrequency` and `PrintHistogram`, consistent formatting, and short comments
that explain intent rather than restating the obvious. I made it adaptable by
passing the input and backup filenames into the constructor instead of hard-coding
them, so the same class could track a completely different file without changing any
of its internal logic.
