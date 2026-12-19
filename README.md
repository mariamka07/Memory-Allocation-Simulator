# Memory Allocation Simulator
First / Best / Worst Fit using a Linked List of Memory Blocks (C++)

## Team
- Member 1: ziad ahmed nabil
- Member 2: Mohaned  Wageih
- Member 3: Abdelrahman Mohamed habib
- Member 4: Mariam Mohamed Ali


Member 1

Summary:
Add Block node and MemoryManager class design
Extended description:
- MemoryManager.h: Block class (start, size, free, processId, next, prev) for a doubly linked list
- Declares MemoryManager: the three fits, release, display, save and load
- README with the project idea, files and how to run
- .gitignore for Visual Studio build files

Member 2

Summary:
Add constructor, destructor, split and the three fits
Extended description:
- Constructor: memory starts as one free block of the total size
- Destructor: deletes every node (no memory leaks)
- splitAndAssign: cuts a free block in two when it is bigger than the request
- allocateFirstFit, allocateBestFit, allocateWorstFit
- canAllocate: rejects size <= 0, pid <= 0 and duplicate process IDs

Member 3

Summary:
Add release, merge, display, save and load
Extended description:
- deallocate: frees the process's block
- mergeFreeBlocks: joins neighbouring free blocks into one
- display: prints each block as [start-end: owner (size)]
- saveToFile / loadFromFile: one line per block; a file is rejected if blocks are not contiguous, a size is not positive, or the total size does not match

Member 4

Summary:
Add console demos and Win32 GUI
Extended description:
- main.cpp: runs the three fits on the same memory state, plus merge and save/load demos
- Source.cpp: window with Process ID and Size boxes, First/Best/Worst Fit, Release, Save and Load buttons, and a list of blocks
- Only one of main.cpp or Source.cpp is added to the Visual Studio project at a time
## Files
- MemoryManager.h / MemoryManager.cpp: the linked list and the algorithms
- main.cpp: console demos
- Source.cpp: Windows GUI (use one of main.cpp / Source.cpp at a time)
