# A-Star-Craft Bot (C)

---
## Overview
This bot solves the **CodinGame A-Star-Craft** puzzle using a **Monte Carlo Hill Climbing** strategy.  
It achieved **7144 points**, placing **302nd** at the time of submission.

---
## How It Works

### **Turn 0 — Preparation**
- Scan the grid and collect all `.` cells as **arrow-placement candidates**.

### **Monte Carlo Hill Climbing**
- Initialize two candidate solutions:
    - an empty solution,
    - a random solution.
- Repeatedly:
    1. Mutate a few arrow placements,
    2. Simulate robot behavior,
    3. Keep the new solution if its score improves.
- After the time budget expires, output the **best solution** found.

### **Simulation**
- Robots move on a **19×10 toroidal grid**.
- A robot dies if:
    - it enters a `#` (void cell), or
    - it repeats the same `(x, y, dir)` state (cycle detection).
- Score = total number of alive robots accumulated over time.
- A **generation-stamped visited array** efficiently detects repeated states without clearing memory each turn.

### **Later Turns**
- From turn 1 onward, the bot always prints `WAIT` —  
  all decisions are made during **turn 0**.

