
# Algorithms - Homework 1

## Course Scheduling Problem

This project implements three algorithms for scheduling
courses in classrooms using C++.

## Algorithms

### 1. COUNT
A greedy algorithm that selects the maximum number
of non-overlapping courses in one classroom.

### 2. ROOMS
A greedy algorithm that allocates all courses using
the minimum number of classrooms.

### 3. ENROLLMENTS
A dynamic programming algorithm that maximizes
the total number of enrollments in one classroom.

## Sorting

Merge Sort is implemented manually.
The standard sorting function std::sort is not used.

## Time Complexity

- Merge Sort: O(n log n)
- COUNT: O(n log n), including sorting
- ROOMS: O(n^2)
- ENROLLMENTS: O(n^2)

## Compilation

g++ -std=c++17 -Wall -Wextra main.cpp Algorithms.cpp -o courses

## Run the Program

./courses

## Run Unit Tests

g++ -std=c++17 -Wall -Wextra tests.cpp Algorithms.cpp -o tests

./tests

## Test Results

- Test cases: 7 passed, 0 failed.
- Assertions: 265 passed, 0 failed.
- Status: SUCCESS.

## Input and Output Tests

./courses < testdata/sample.in | diff - testdata/sample.out

./courses < testdata/empty.in | diff - testdata/empty.out

./courses < testdata/ties.in | diff - testdata/ties.out

All three input and output tests passed.

## Project Files

- Course.h
- Algorithms.h
- Algorithms.cpp
- main.cpp
- tests.cpp
- doctest.h
- testdata/
- README.md
