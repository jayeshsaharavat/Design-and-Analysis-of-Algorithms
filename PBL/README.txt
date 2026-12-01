SMART PARKING ALLOCATION & RESERVATION PLATFORM
C11, no external libraries.

Compile (macOS/Linux):
  cc -std=c11 -Wall -Wextra -O2 main.c -o smartparking
  ./smartparking

Compile (Windows, MinGW):
  gcc -std=c11 -Wall -Wextra -O2 main.c -o smartparking.exe
  smartparking.exe

Run from this folder so parking_slots.csv is found. On first run, the program creates
550 deterministic sample slots. It saves booking changes back to parking_slots.csv.
To reset the sample data, delete parking_slots.csv and run again.

Algorithm -> application:
Merge Sort -> sort slots by distance or price, O(n log n).
Binary Search -> lookup slot IDs in ascending order, O(log n).
Greedy -> select lowest-cost or nearest compatible available slot, O(n).
Dijkstra -> entrance to parking-zone shortest paths, O(V^2) matrix.
KMP -> substring search on vehicle registrations, O(text + pattern).
0/1 Knapsack -> illustrative capacity/value optimization, O(n*budget).
Bipartite Matching -> compatible multi-vehicle assignment demo.

The project is a teaching simulator. Knapsack and matching demos do not alter
reservations. Route graph weights are illustrative. For a full Project 46 syllabus
submission, additional modules (Prim/Kruskal, Ford-Fulkerson, CRT, TSP,
Strassen, etc.) and comparisons are still required.
