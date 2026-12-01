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

- Source slot 0: 77
- Target slot 0: 9
- Do the two live, non-empty `data()` pointers differ? yes

Actual output:

```text
Deep assignment
Source: 77
Target: 9
Independent storage: true
```

Complete the four stages of your assignment implementation:

1. **Check:** Compare this with &t_other, if they are the same object, return straight away without changing something
2. **Prepare:** Allocate a new array and sore in a loccal pointer.
3. **Copy:** Copy each of the sources value into the new local array
4. **Commit:** now delete the old m_slots array and point m_slots at the new array, then update m_slotCount;

Why is the old destination allocation kept alive during preparation? So if the new allocation fails, the object is left in its origina state which is valid rather than being half destroyed.

## 05 · Self-assignment

In `target = *alias;`, the pointer `alias` already refers to `target`.

- Predicted target slot 0: 9
- Actual target slot 0: 9

What are the expressions used to identify self-assignment? this compared with &t_other

## 06 · Copy construction

In `LootBag copied = source;`, is the destination being **created** or **assigned to**? copied is being created

Predict, then record the two second-slot values after changing only the copy:

- Original: 20
- Copy: 5
- Independent storage check: true

Actual output:

```text
Copy constructor
Source middle: 20
Copy middle: 5
Independent storage: true
```

Why does the copy constructor not release an old destination array? there is no old destination, the object is new so there nothing to free

## 07 · Chaining and a copied function parameter

For `a = b = c;`, which assignment is evaluated first? b = c

After c's first slot has been set to 88:

- a slot 0: 88
- b slot 0: 88
- c slot 0: 88
- All three independent: true

For `previewFirst(LootBag t_bag)`:

- The returned preview value is: 99
- The caller's unchanged original value is: 7
- Why do the values differ? because the parameter is passed by value so the copy constructor gives the function its own independent storage

## 08 · Final console output

Paste the program's final output below. You may omit the earlier duplicate run outputs and include only the final run.

```text
Loot bag copy lab
Basic Bag
Count: 3
First: 10
Last: 30
Middle changed: true
Middle: 45
Deep assignment
Source: 77
Target: 9
Independent storage: true
Self Assignment
Target still: 9
Copy constructor
Source middle: 20
Copy middle: 5
Independent storage: true
Chained assignment
A first: 88
B first: 88
C first: 88
All independent: true
By-value preview
Preview: 99
Original: 7
Empty bag
Count: 0
No allocation: true
```

Does your output match the published lab transcript? yes

If no, record what still differs: not applicable

## Short understanding check

Answer each in one or two sentences.

**1.** Why does copying an owning raw pointer's address not count as a deep copy?

Copying an owning pointers address only copies where it points and not the data that is there

**2.** What distinguishes a copy constructor from a copy assignment operator?

A copy constructor builds a new object. copy assignment replaces an objects state

**3.** What does `return *this;` return in the assignment function?

returns a reference to the object that was assigned into it

**4.** Why might a `std::vector<int>` remove the need for a handwritten destructor and copy operations in a new class?

manages its own allocation including deep copying and automatic

## One problem I fixed (only if applicable)

What went wrong? I changed the wrong function to const& other and then modified the wrong function

What did you change? changed the function I altered incorrectly and made the change to the right one

What happened after rebuilding? It compiled and didn't return any issues

Do not invent an error if you did not encounter one.

## Optional stretch — `resize()`

Only if attempted: not attempted as time was short

If attempted, record the state after growing from 2 to 4 slots, then shrinking to 1 slot, and after rejecting a length of 6:

not attempted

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

One ownership rule I can now explain without copying the brief: When assigning data to an object that owns a resource already you shpuld prepare the replacement fully before touching the state of the object currently existing. You should also only release it once the replacement is ready. Then the object is never left in a half state and wont return errors.
