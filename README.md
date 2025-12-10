## Overview
- CLI data analysis tool for CSV-like files: load data, compute stats (min/max/median/mean/variance/stdv), correlations/regression, histograms, row/column edits, and manual/help via `manual.txt`.
- Main program: `Asg1_TL7L_MuhdAkif_SimJiaZheng_RafiulAlam.cpp` (merged implementation). Legacy reference: `Part2_TL7L_MuhdAkif_RafiulAlam_SimJiaZheng.cpp`.

## Build
- `g++ -std=c++17 -O2 -Wall -Wextra -o merged.exe Asg1_TL7L_MuhdAkif_SimJiaZheng_RafiulAlam.cpp`

## Run
- Interactive: `.\merged.exe`
- Exit: type `exit`

## Data format (for `load`)
1. Line 1: number of columns  
2. Line 2: number of rows  
3. Line 3: comma-separated column names  
4. Line 4: comma-separated column types  
5. Remaining lines: comma-separated row values

## Common commands
- `load <file>` / `store <file>` / `clone <src> <dst>`
- Stats: `min`, `max`, `median`, `mean`, `variance`, `stdv` (optional column)
- Math: `add <c1> <c2>`, `sub <c1> <c2>`, `corr <c1> <c2>`, `regression <cx> <cy>`
- Display: `show`, `show <col>`, `titles`, `report`, `vhisto <col>`, `hhisto <col>`
- Edit: `delete occurrence <col> <val>`, `delete row <n>`, `delete column <col>`, `insert row <v1> <v2> ...`, `replace <old> <new>` or `replace <col> <old> <new>`
- Other: `oddrows`, `evenrows`, `primes <col>`, `sort <col>`, `html <in> <out>`, `help`, `man <cmd>`
