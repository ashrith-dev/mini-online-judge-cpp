# Mini Online Judge (C++)
This project is a command-line based online judge system implemented in C++.  
It evaluates multiple code submissions against test cases, enforces execution time limits at the OS level, and detects plagiarism using percentage-based similarity analysis.

## Features
- Evaluation of multiple submissions using multiple test cases
- Time Limit Exceeded (TLE) detection using Windows process control
- Safe termination of infinite loops
- Detailed verdict summary with passed and failed test counts
- Plagiarism detection using token-based similarity
- First-Come-First-Serve (FCFS) submission scheduling

## Technology Used
- Programming Language: C++
- Compiler: g++ (MinGW)
- Operating System APIs: Windows process management
- Core Data Structures:
  - unordered_map
  - unordered_set
  - vector

## Plagiarism Detection Approach
1. Source code is normalized to remove formatting differences
2. Code is tokenized into identifiers and keywords
3. Similarity is computed using the Jaccard similarity metric
4. Submissions exceeding a similarity threshold (default 85%) are flagged

## Project Structure
.
├── src/
│   └── main.cpp
├── submissions/
│   ├── sub1/
│   │   └── solution.cpp
│   ├── sub2/
│   │   └── solution.cpp
│   └── sub3/
│       └── solution.cpp
├── problems/
│   └── sample/
│       ├── test1_input.txt
│       ├── test1_expected.txt
│       ├── test2_input.txt
│       ├── test2_expected.txt
│       └── test3_input.txt
│       └── test3_expected.txt
└── README.md

## Possible Extensions

- Comment and string literal stripping to improve plagiarism detection accuracy
- Partial scoring support for test cases
- Memory usage limit enforcement
- Linux compatibility for cross-platform execution
- Web-based interface for submission and result visualization
## Possible Extensions

- Comment and string literal stripping to improve plagiarism detection accuracy
- Partial scoring support for test cases
- Memory usage limit enforcement
- Linux compatibility for cross-platform execution
- Web-based interface for submission and result visualization

## Possible Extensions
- Comment and string literal stripping to improve plagiarism detection accuracy
- Partial scoring support for test cases
- Memory usage limit enforcement
- Linux compatibility for cross-platform execution
- Web-based interface for submission and result visualization

## How to Run
```bash
g++ src/main.cpp -o judge
judge

