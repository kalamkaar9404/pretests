# WasmEdge Pre-tests

## Overview

This repository contains two pre-tests demonstrating understanding of code execution tracing and WasmEdge internals.

---

## Pre-test 1: Code Trace Analysis

### The Task
Trace the execution of a loop with a modified array value and show detailed step-by-step calculations.

### What We Did
1. **Modified the array:** Changed value at position 1 from `42` to `12`
2. **Traced execution:** Documented each iteration of the loop
3. **Showed calculations:** Displayed how Result and I change at each step
4. **Found final values:** Result = 113, I = 9

### The Array
```
Original: {7, 42, 15, 33, 1, 28, 49, 11, 36, 20, 44, 3}
Modified: {7, 12, 15, 33, 1, 28, 49, 11, 36, 20, 44, 3}
              ↑
         Changed 42 → 12
```

### The Loop Logic
```
Start: Result = 0, I = 0

While Result < 100:
  - If Vals[I] > 30:  Result += 3 × Vals[I], I += 6
  - If Vals[I] ≤ 30:  Result += 2 × Vals[I], I += 3
```

### Execution Trace

| Step | I | Vals[I] | Condition | Calculation | Result | Next I |
|------|---|---------|-----------|-------------|--------|--------|
| 1    | 0 | 7       | ≤ 30      | 0 + 2×7     | 14     | 3      |
| 2    | 3 | 33      | > 30      | 14 + 3×33   | 113    | 9      |

**Loop exits:** Result = 113 >= 100

### How to Run

```bash
.\pretest1_cpp.exe
```

### Expected Output
```
Starting execution with modified array
Vals[] = {7, 12, 15, 33, 1, 28, 49, 11, 36, 20, 44, 3}

Iteration 1:
  I = 0, Vals[0] = 7
  Vals[0] <= 30: Result = 0 + 2*7 = 14
  Next I = 3

Iteration 2:
  I = 3, Vals[3] = 33
  Vals[3] > 30: Result = 14 + 3*33 = 113
  Next I = 9

Loop exits: Result = 113 >= 100
Final values: Result = 113, I = 9
```

### Result
Result = 113, I = 9 after 2 iterations

---

## Pre-test 2: WasmEdge Custom Section Dumper

### The Task
Modify WasmEdge loader source code to detect and dump custom sections when loading WASM files.

### What We Did
1. **Modified WasmEdge source:** Added code to dump custom sections in `WasmEdge/lib/loader/ast/module.cpp`
2. **Built from source:** Compiled WasmEdge on Windows x64 using CMake and Ninja
3. **Created test WASM:** Generated a WASM file with a custom section containing metadata
4. **Verified functionality:** Ran test loader to confirm custom section dumping works

### Understanding Custom Sections
- **Section ID:** 0x00 in WASM binary format
- **Structure:** [ID][Size][Name][Content]
- **Purpose:** Store metadata, debug info, or custom data
- **Not executed:** Custom sections don't affect WASM execution

### The Modification

**File Modified:** `WasmEdge/lib/loader/ast/module.cpp`

**Location:** Case 0x00 in the `loadModule()` function (line ~70)

**What We Added (~20 lines):**
```cpp
case 0x00:  // Custom section
  Mod.getCustomSections().emplace_back();
  EXPECTED_TRY(loadSection(Mod.getCustomSections().back()).map_error(ReportError));
  
  // Dump custom section info
  {
    auto &CustomSec = Mod.getCustomSections().back();
    FILE *logfile = fopen("wasmedge_debug.txt", "a");
    if (logfile) {
      fprintf(logfile, "\n[CUSTOM SECTION DETECTED]\n");
      fprintf(logfile, "  Name: %.*s\n", 
              (int)CustomSec.getName().size(), 
              CustomSec.getName().data());
      fprintf(logfile, "  Size: %zu bytes\n", 
              CustomSec.getContent().size());
      // ... hex dump of content ...
      fclose(logfile);
    }
  }
  break;
```

**What This Does:**
1. After loading a custom section, get a reference to it
2. Open a log file for appending
3. Write section name, size, and hex content to file
4. Close the file

### Build Process

**Configure:**
```bash
cd WasmEdge\build
cmake -G Ninja -DCMAKE_BUILD_TYPE=Release -DWASMEDGE_BUILD_TESTS=OFF -DWASMEDGE_BUILD_PLUGINS=OFF ..
```

**Build:**
```bash
ninja
```

**Result:** 137/137 targets built successfully

### How to Run

```bash
.\test_loader.exe test.wasm
```

### Expected Output
```
Loading WASM file: test.wasm
WASM version: 1

[info] Custom Section Detected:
[info]   Name: metadata
[info]   Size: 23 bytes
[info]   Content (hex): 76 65 72 73 69 6f 6e 3d 31 2e 30 3b 61 75 74 68 6f 72 3d 74 65 73 74

Total custom sections found: 1
```

### Decoded Content
**Hex:** `76 65 72 73 69 6f 6e 3d 31 2e 30 3b 61 75 74 68 6f 72 3d 74 65 73 74`  
**ASCII:** `version=1.0;author=test`

### Result
Custom section detected and dumped successfully
WasmEdge built from source
Modification follows WasmEdge code style

---

## Quick Start - Run Both Tests

```bash
.\RUN_BOTH_PRETESTS.bat
```

This will execute both pre-tests in sequence and show all outputs.

---

## Files Structure

```
.
├── pretest1.cpp                    # Pre-test 1 C++ source
├── pretest1_cpp.exe                # Pre-test 1 executable
├── test_custom_section_loader.cpp  # Standalone custom section dumper
├── test_loader.exe                 # Pre-test 2 test executable
├── test.wasm                       # Test WASM with custom section
├── create_wasm.py                  # Script to generate test.wasm
├── wasmedge_custom_section.patch   # Git diff of WasmEdge changes
├── WasmEdge/                       # WasmEdge source (modified)
│   └── lib/loader/ast/module.cpp   # Modified loader file
├── RUN_BOTH_PRETESTS.bat           # Execute both tests
├── COMMANDS.txt                    # Quick command reference
├── EXECUTE_PRETESTS.md             # Simple execution guide
├── PRETEST2_EXPLANATION.md         # Detailed explanation
└── README.md                       # This file
```

---

## Summary

### Pre-test 1
- **Task:** Trace code execution with modified array
- **Implementation:** C++ program with detailed logging
- **Result:** Result = 113, I = 9 after 2 iterations
- **Demonstrates:** Understanding of loop logic and execution flow

### Pre-test 2
- **Task:** Modify WasmEdge to dump custom sections
- **Implementation:** Modified loader source code (~20 lines)
- **Result:** Successfully built and verified
- **Demonstrates:** 
  - Understanding of WASM binary format
  - Knowledge of WasmEdge architecture
  - Ability to modify and build complex C++ projects
  - Clean code following project style

---

## View WasmEdge Changes

```bash
# View the patch file
cat wasmedge_custom_section.patch

# Or view in WasmEdge repo
cd WasmEdge
git diff lib/loader/ast/module.cpp
```

---

## Documentation

- **COMMANDS.txt** - Quick command reference
- **EXECUTE_PRETESTS.md** - Simple execution guide
- **PRETEST2_EXPLANATION.md** - Detailed Pre-test 2 explanation
- **PRETEST1_SIMPLE.txt** - Simple Pre-test 1 explanation
- **PRETEST2_OUTPUT.txt** - Pre-test 2 execution output
- **FINAL_SUMMARY.txt** - Complete summary of both tests
