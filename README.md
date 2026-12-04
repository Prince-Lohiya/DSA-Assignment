<p align="center"><img width="585" height="142" alt="image" src="https://github.com/user-attachments/assets/e3450978-1c4b-43b8-86d1-c8eaf5bca0d8" /></p>


A console-based emergency room queue written in C using a binary min-heap.
It prioritizes patients by triage level and, for patients with the same priority,
uses arrival order as the tie-breaker.

## Features

- Admit a patient with an ID, name, age, and priority
- Automatically maintain treatment priority with a binary min-heap
- Treat the highest-priority patient next
- View the next patient without removing them
- Search for a patient by ID
- Change a patient's priority
- Discharge or remove a waiting patient
- Display all patients in treatment order in a boxed table
- Inspect the internal heap as a binary tree (up to 15 patients) or array
- Batch-admit randomized patients with realistic demographics and triage weights for testing
- Live queue occupancy, priority counts, and next-patient status bar above the menu
- Cancelable input prompts (`0`/`q`/Enter) to return cleanly to the menu

<img width="497" height="317" alt="image" src="https://github.com/user-attachments/assets/f47c4e0a-1706-4427-a2cf-976614607e1e" />


## Priority Levels

| Level | Priority | Meaning |
| ---: | :---: | :--- |
| 1 | Highest | Critical - immediate treatment |
| 2 | High | Emergency |
| 3 | Medium | Urgent |
| 4 | Low | Less urgent |
| 5 | Lowest | Non-urgent |

If multiple patients have the same priority, the patient who arrived first is
treated first.

## Repository Structure

```text
DSA-Assignment/
├── include/
│   ├── config.h        # Constants and ANSI colors
│   ├── heap.h          # Patient/Heap struct definition and Heap API
│   ├── randgen.h       # Randomized patient generator API
│   └── ui.h            # UI API
├── src/
│   ├── heap.c          # Min-heap implementation
│   ├── main.c          # Menu loop and action handlers
│   ├── randgen.c       # Randomized patient generator
│   └── ui.c            # Input helper, Visuals
├── build/              # Build intermediates (.o, .d) - generated
├── Makefile
├── .gitignore
└── README.md
```

## Requirements

- A C compiler such as GCC or MinGW
- A terminal that supports standard console input and output

On Windows, ANSI output is enabled automatically where supported. On Linux and
macOS, the source uses standard ANSI terminal colors.

## Build and Run
 
### With make (any platform with `make`)
 
```bash
make        # build ./triage (triage.exe on Windows)
make run    # build and launch
make clean  # remove build output
```
 
On MinGW without `make` on your PATH, use `mingw32-make` instead.
 
### Without make
 
#### Windows (MinGW or GCC)
 
```powershell
gcc -Iinclude src/main.c src/heap.c src/ui.c src/randgen.c -o triage.exe
.\triage.exe
```
 
#### Linux or macOS
 
```bash
gcc -Iinclude src/main.c src/heap.c src/ui.c src/randgen.c -o triage
./triage
```
 
For stricter compiler checks:
 
```bash
gcc -Iinclude -Wall -Wextra -Wpedantic src/main.c src/heap.c src/ui.c src/randgen.c -o triage
```
 
If the spinner or checkmark renders as garbage in your terminal, set
`USE_UNICODE` to `0` in `include/config.h` to fall back to plain ASCII.

## Menu Options

```text
1. Admit new patient
2. Treat next patient
3. View next patient
4. Search patient by ID
5. Change patient priority
6. Remove patient from queue
7. Display all waiting patients
8. Display heap tree / array
9. Add randomized patients (batch testing)
10. Exit
```

### Randomized Patient Distributions

Option `9` (`src/randgen.c`) generates realistic test patients with unique IDs (`1-99999`),
diverse `"First Last"` names, weighted age bands (`0-17`: 10%, `18-39`: 20%, `40-70`: 45%,
`71-95`: 22%, `96-110`: 3%), and weighted triage priorities (`1`: 5%, `2`: 15%, `3`: 35%,
`4`: 30%, `5`: 15%), with a ~30% chance of shifting one level more urgent for ages `<= 5` or `>= 75`.

## Example Flow

1. Choose `1` to admit a patient.
2. Enter a unique ID, name, age, and a priority from `1` to `5`.
3. Choose `3` to preview who will be treated next.
4. Choose `2` to remove the highest-priority patient from the queue.
5. Choose `7` to view every waiting patient in treatment order.

## Data Structures and Complexity

- Queue storage: array-based binary heap
- Maximum queue size: 100 patients
- Insert: `O(log n)`
- Remove or treat next: `O(log n)`
- Update or search: `O(n)`
- View next patient: `O(1)`
- Display the entire treatment order: `O(n log n)`

The heap array stores patients in partial priority order. Displaying the queue
creates a copy and repeatedly removes the minimum patient, so it does not alter
the original queue.
