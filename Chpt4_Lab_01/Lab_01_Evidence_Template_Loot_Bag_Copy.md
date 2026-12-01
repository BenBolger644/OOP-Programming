# Chapters 4–5 · Practical Lab 01 · Evidence
## Loot bag copy console

Student identifier: c00324085

Date (YYYY-MM-DD): 01/12/2026

Visual Studio version: v145

Repository link (if used): [complete / not used]

**Build:** v145 · C++17 · /W4 · /EHsc · Debug · x64

---

## How to use this file

Complete short answers as you work. Record output that your own program already produces; you do not need a separate test project, invented tests or screenshots at every stage. If something does not match the expected output, correct the implementation rather than changing the expected result.

Do **not** execute shallow owning copies, double deletions, use-after-delete or deliberate allocation failures. The unsafe scenario is discussed on paper only.

## 01 · Project created from scratch

- [ ] `Main.cpp` is included in the project.
- [ ] `LootBag.h` is included in the project.
- [ ] `LootBag.cpp` is included in the project.
- [ ] The project builds and prints `Loot bag copy lab`.
- [ ] I checked the required v145/C++17/Debug/x64 settings.

If the first build failed, what did you fix? [one sentence / not applicable]

## 02 · One owning bag

For `LootBag bag{3}`, predict the starting values before running:

- Slot count: 3
- Slot 0: 10
- Slot 2: 30
- Slot 1 after `setSlot(1, 45)`: 45

Observed **Basic bag** output:

```text
Basic bag
Count: 3
First: 10
Last: 30
Middle changed: true
Middle: 45
```

Why does the destructor use `delete[]` instead of `delete`? becayse the array was allocated with new int[]. Using a plain delete on an array is undefined behaviour

What does `data()` return, and who releases that storage? a read-only borrowed pointer to the internal array. The LootBag still ownsd and release in the destructor

## 03 · Shallow-copy thought experiment (do not execute)

Imagine `left` owned allocation X and `right` owned allocation Y, then compiler-generated member-wise assignment copied `right` into `left`.

- After the hypothetical assignment, what array does `left` point to? Y
- What array does `right` point to? Y
- What happened to X? it is leaked
- Why could destruction later be unsafe? Both left and right now both think they own Y. When each object destructor runs, delete[] now fires twice on the same pointer and it is undefined behaviour

Why is a borrowed pointer different from a second owner? A borrowed pointer never calls delete on what it points to. The owner should be responsible

## 04 · Deep-copy assignment

Before running, predict the result after `target = source;` followed by changing target slot 0:

- Source slot 0: [complete]
- Target slot 0: [complete]
- Do the two live, non-empty `data()` pointers differ? [yes / no]

Actual output:

```text
[paste the Deep assignment section here]
```

Complete the four stages of your assignment implementation:

1. **Check:** [complete]
2. **Prepare:** [complete]
3. **Copy:** [complete]
4. **Commit:** [complete]

Why is the old destination allocation kept alive during preparation? [one sentence]

## 05 · Self-assignment

In `target = *alias;`, the pointer `alias` already refers to `target`.

- Predicted target slot 0: [complete]
- Actual target slot 0: [complete]

What are the expressions used to identify self-assignment? [complete]

## 06 · Copy construction

In `LootBag copied = source;`, is the destination being **created** or **assigned to**? [complete]

Predict, then record the two second-slot values after changing only the copy:

- Original: [complete]
- Copy: [complete]
- Independent storage check: [true / false]

Actual output:

```text
[paste the Copy construction section here]
```

Why does the copy constructor not release an old destination array? [one sentence]

## 07 · Chaining and a copied function parameter

For `a = b = c;`, which assignment is evaluated first? [complete]

After c's first slot has been set to 88:

- a slot 0: [complete]
- b slot 0: [complete]
- c slot 0: [complete]
- All three independent: [true / false]

For `previewFirst(LootBag t_bag)`:

- The returned preview value is: [complete]
- The caller's unchanged original value is: [complete]
- Why do the values differ? [one sentence]

## 08 · Final console output

Paste the program's final output below. You may omit the earlier duplicate run outputs and include only the final run.

```text
[paste final output here]
```

Does your output match the published lab transcript? [yes / no]

If no, record what still differs: [complete / not applicable]

## Short understanding check

Answer each in one or two sentences.

**1.** Why does copying an owning raw pointer's address not count as a deep copy?

[complete]

**2.** What distinguishes a copy constructor from a copy assignment operator?

[complete]

**3.** What does `return *this;` return in the assignment function?

[complete]

**4.** Why might a `std::vector<int>` remove the need for a handwritten destructor and copy operations in a new class?

[complete]

## One problem I fixed (only if applicable)

What went wrong? [complete / no problem recorded]

What did you change? [complete / not applicable]

What happened after rebuilding? [complete / not applicable]

Do not invent an error if you did not encounter one.

## Optional stretch — `resize()`

Only if attempted: [not attempted / partly working / complete]

If attempted, record the state after growing from 2 to 4 slots, then shrinking to 1 slot, and after rejecting a length of 6:

[complete / not attempted]

## Final checklist

- [ ] The project was created from scratch with the expected three C++ files.
- [ ] I can explain the owner and the borrowed `data()` pointer.
- [ ] Copying was disabled until the safe functions were in place.
- [ ] The destructor uses `delete[]`.
- [ ] Assignment handles self-assignment and prepares before committing.
- [ ] The copy constructor allocates independent storage for a non-empty source.
- [ ] I can distinguish copy construction, assignment and a by-value parameter.
- [ ] Chained assignment works.
- [ ] The empty bag has zero slots and no allocation.
- [ ] My final console output matches the published output.
- [ ] I restored temporary edits and saved my working project.

One ownership rule I can now explain without copying the brief: [complete]
