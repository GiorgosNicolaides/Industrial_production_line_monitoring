/*
 * ---------------------------------------------------------------------------
 * File:        functions.cpp
 * Author:      George Nicolaides
 * Student ID:  20033328
 * Course:      EE6161 – Advanced Programming
 * Assignment:  #1 – Industrial Production Line Monitoring
 * Date:        October 2025
 * ---------------------------------------------------------------------------
 * Description:
 *   This source file contains the implementation of the “working functions”
 *   (WF1–WF11) required for the assignment. Each function performs a single,
 *   well-defined task related to array processing, such as filling arrays,
 *   counting used elements, or calculating variance.
 *
 *   The functions are implemented using standard C++ (no vectors, no global
 *   variables) and static arrays only. Unused array elements are represented
 *   by the value -1.0 as specified.
 *
 * ---------------------------------------------------------------------------
 * Revision History:
 *   20/10/2025 – Implemented WF1 (fillFromKeyboard) and WF2 (fillWithRandom)
 *   21/10/2025 – Added WF3 (clearArray), WF4 (countUsed), WF5 (findMin)
 *                and WF6 (findMax)
 *   22/10/2025 - Added WF7 (printUsed) and WF8 (printAll)
 *   23/10/2025 - Added WF9 (compareUsed), WF10 (checkLimits)
 *                and WF11 (varienceBetween)
 *   27/10/2025 - Function Polish
 *
 * ---------------------------------------------------------------------------
 */

#include <iostream>
#include "functions.h"

// ========================
// WF1: Fill from keyboard
// ========================
//
// SPECIFICATION:
//
// Input: double arr[] (output array), int capacity (>0)
// Output: int (number of used elements stored)
// Behavior:
//   - Read double values from std::cin one by one.
//   - Stop if a negative value is read or 'capacity' elements have been stored.
//   - An element is "used" if it is >= 0.0.
//   - After stopping, set all remaining positions in the array to -1.0 (unused marker).
//   - Do not print anything (working function).
//
// PSEUDOCODE:
// High level
//    used <- 0
//    set all arr[i] to -1.0
//    while used < capacity:
//        read x from input
//        if x < 0: break
//        arr[used] <- x
//        used <- used + 1
//    return used
//
int fillFromKeyboard(double arr[], int capacity){

    if(capacity <= 0){
        return 0;
    }

    // Mark all as unused first
    for(int i=0; i<capacity; i++){
        arr[i] = -1.0;
    }

    int used = 0;
    double x;

    while (used < capacity){
        // Print meseage
        printf("\nPlease enter value: ");
        if(!(std::cin >> x)){
            // Input stream error/EOF: stop reading
            break;
        }
        if(x < 0.0){
            // Negative sentinel: stop
            break;
        }
        arr[used++] = x; // Store and count as used
    }

    return used;

}

#include <cstdlib> // rand, srand
#include<cmath> // floor


// ==============================
// WF2: Fill with random
// ==============================
//
// SPECIFICATION:
// Inputs:
//   - arr[]: target array (double)
//   - capacity: maximum number of elements in arr (>= 0)
//   - toFill: number of elements to write (0..capacity)
//   - minVal, maxVal: inclusive bounds for generated values (min may be > max; handle gracefully)
//   - seed: if seed >= 0 -> srand(seed), else do not seed (preserve current RNG state)
// Output:
//   - int: number of elements actually written (min(toFill, capacity))
// Behavior:
//   - Write up to 'n' values into arr[0..n-1], each uniformly in [minVal, maxVal] as double.
//   - Ensure that most generated numbers have a fractional part (by sampling as double).
//   - Do NOT modify any remaining elements beyond n (they remain unchanged).
//   - No input/output (pure working function).
//
// NOTES:
//   - Uses static arrays only (no vector, no globals).
//   - Keeps used elements at the front by writing from index 0 upwards.
//
// PSEUDOCODE:
//  High-level
//    if seed >= 0: srand((unsigned)seed)
//    if capacity <= 0 or toFill <= 0: return 0
//    if minVal > maxVal: swap(minVal, maxVal)
//    n <- min(toFill, capacity)
//    for i in 0..n-1:
//        r <- uniformDoubleIn[0,1)
//        val <- minVal + r * (maxVal - minVal)
//        arr[i] <- val (fractional by construction)
//    return n
//
//
//
int fillWithRandom(double arr[], int capacity, int toFill, double minVal, double maxVal, long long seed){

    if (seed >= 0) {
        std::srand(static_cast<unsigned int>(seed));
    }

    if (capacity <= 0 || toFill <= 0) {
        return 0;
    }

    if (minVal > maxVal) {
        double tmp = minVal;
        minVal = maxVal;
        maxVal = tmp;
    }

    const int n = (toFill < capacity) ? toFill : capacity;

    for (int i = 0; i < n; ++i) {
        // Uniform r in [0,1), nudged by 0.5 to strongly avoid integer landings after scaling
        const double r = (static_cast<double>(std::rand()) + 0.5) / (static_cast<double>(RAND_MAX) + 1.0);
        double val = minVal + r * (maxVal - minVal);

        // Ultra-rare guard: if exactly integer and there is room, add tiny jitter to keep fractional part
        if (maxVal > minVal) {
            if (std::fabs(val - std::floor(val)) < 1e-12) {
                const double jitter = (static_cast<double>(std::rand()) / (static_cast<double>(RAND_MAX) + 1.0)) * 1e-6;
                val = val + jitter;
                if (val > maxVal) val = maxVal; // keep within bounds
            }
        }

        arr[i] = val;
    }

    return n;
}


// ==============================
// WF3: Clear array
// ==============================
//
// SPECIFICATION:
//   Input :
//       arr[]      → static array of doubles
//       capacity   → total number of elements
//   Output :
//       int        → number of elements set (equal to capacity)
//   Behavior :
//       Sets every element in the array to the unused marker value (-1.0).
//       Does not print anything or perform input/output.
//       Used to reset arrays before filling new data.
//
// NOTES:
//   - Follows rule: unused elements are represented as -1.0
//   - No global variables used
//   - Static arrays only (no STL containers)
//
// PSEUDOCODE:
//
// Detailed refinement
//    if capacity <= 0 then
//        return 0
//    for i from 0 to capacity - 1 do
//        arr[i] ← -1.0
//    end for
//    return capacity
//
int clearArray(double arr[], int capacity){

    if (capacity <= 0)
        return 0;

    for (int i = 0; i < capacity; ++i)
        arr[i] = -1.0;

    return capacity;
}


// ==============================
// WF4: Count used
// ==============================
//
// SPECIFICATION:
//   Input :
//       arr[]      → static array of doubles
//       capacity   → total number of elements
//   Output :
//       int        → count of “used” elements (>= 0.0)
//   Behavior :
//       Iterates through the array from index 0 up to capacity-1.
//       A “used” element is any value >= 0.0.
//       A “-1.0” marks the first “unused” element; all elements after that
//       are also considered unused (as per specification).
//       The loop stops immediately when -1.0 is encountered.
//
// NOTES:
//   - No I/O operations
//   - No global variables
//   - Works for any array size ≥ 0
//
// PSEUDOCODE (two refinement levels):
//
// Detailed refinement
//    if capacity <= 0 then
//        return 0
//    used ← 0
//    for i from 0 to capacity - 1 do
//        if arr[i] < 0.0 then
//            break   // first unused element found
//        else
//            used ← used + 1
//    end for
//    return used
//
int countUsed(const double arr[], int capacity){

    if (capacity <= 0)
        return 0;

    int used = 0;

    for (int i = 0; i < capacity; ++i)
    {
        if (arr[i] < 0.0)
            break;
        ++used;
    }

    return used;
}


// ==============================
// WF5: Find min
// ==============================
//
// SPECIFICATION:
//   Input :
//       arr[]    → static array of doubles
//       capacity → total number of elements
//   Output:
//       double   → minimum value among “used” elements (>= 0.0)
//                  If no used elements are present or capacity <= 0, returns -1.0.
//   Behavior:
//       Considers only “used” elements (>= 0.0).
//       Stops scanning at the first -1.0, since remaining elements are unused
//       by assignment convention.
//       Performs no I/O.
//
// NOTES:
//   - No globals, no STL containers.
//   - Return of -1.0 is unambiguous because used values are >= 0.0.
//
// PSEUDOCODE:
//
// Detailed refinement
//    if capacity <= 0 then
//        return -1.0
//    i ← 0
//    while i < capacity and arr[i] < 0.0 do
//        // actually, per spec, used elements are at the front, so if arr[0] < 0.0, none are used
//        // but we still safely check general case
//        i ← i + 1
//    end while
//    if i == capacity or arr[i] < 0.0 then
//        return -1.0
//    minVal ← arr[i]
//    i ← i + 1
//    while i < capacity and arr[i] >= 0.0 do
//        if arr[i] < minVal then
//            minVal ← arr[i]
//        end if
//        i ← i + 1
//    end while
//    return minVal
//
double findMin(const double arr[], int capacity){

    if (capacity <= 0)
        return -1.0;

    int i = 0;

    // Find first used element (>= 0.0). Given the spec, this is typically index 0.
    while (i < capacity && arr[i] < 0.0) {
        // If arr[0] is -1.0, then there are no used elements at all.
        ++i;
    }

    if (i >= capacity || arr[i] < 0.0)
        return -1.0; // no used elements

    double minVal = arr[i];
    ++i;

    // Scan until first unused marker (-1.0)
    while (i < capacity && arr[i] >= 0.0) {
        if (arr[i] < minVal)
            minVal = arr[i];
        ++i;
    }

    return minVal;
}


// ==============================
// WF6: Find max
// ==============================
//
// SPECIFICATION:
//   Input :
//       arr[]    → static array of doubles
//       capacity → total number of elements
//   Output:
//       double   → maximum value among “used” elements (>= 0.0)
//                  If no used elements are present or capacity <= 0, returns -1.0.
//   Behavior:
//       Considers only “used” elements (>= 0.0).
//       Stops scanning at the first -1.0 since remaining elements are unused.
//       Performs no I/O.
//
// NOTES:
//   - No globals, no STL containers.
//   - Return -1.0 signals “no used elements” unambiguously.
//
// PSEUDOCODE:
//
// Detailed refinement
//    if capacity <= 0 then
//        return -1.0
//    i ← 0
//    while i < capacity and arr[i] < 0.0 do
//        i ← i + 1
//    end while
//    if i == capacity or arr[i] < 0.0 then
//        return -1.0
//    maxVal ← arr[i]
//    i ← i + 1
//    while i < capacity and arr[i] >= 0.0 do
//        if arr[i] > maxVal then
//            maxVal ← arr[i]
//        end if
//        i ← i + 1
//    end while
//    return maxVal
//
double findMax(const double arr[], int capacity){

    if (capacity <= 0)
        return -1.0;

    int i = 0;

    while (i < capacity && arr[i] < 0.0) {
        ++i;
    }

    if (i >= capacity || arr[i] < 0.0)
        return -1.0; // no used elements

    double maxVal = arr[i];
    ++i;

    while (i < capacity && arr[i] >= 0.0) {
        if (arr[i] > maxVal)
            maxVal = arr[i];
        ++i;
    }

    return maxVal;
}


// ==============================
// WF7: Print used
// ==============================
//
// SPECIFICATION:
//   Input :
//       arr[]    → static array of doubles
//       capacity → total number of elements in arr
//   Output:
//       (prints to stdout) the used portion in the exact form:
//           {v1, v2, ..., vN}
//       where each vi is a "used" value (>= 0.0). If no used elements exist,
//       prints {}. No trailing newline is printed.
//   Behavior:
//       Scans from index 0 and includes elements until the first -1.0 (unused marker).
//       Does not print any extra spaces before '{' or after '}'.
//       Separates elements with ", " (comma+space).
//
// NOTES:
//   - This is a "working function" that *does* perform I/O because the assignment
//     explicitly requires printing.
//   - It does not modify stream format flags (precision, fixed, etc.).
//   - No globals, no STL containers.
//
// PSEUDOCODE:
//
// Detailed refinement
//    if capacity <= 0 then
//        print "{}"
//        return
//    // find usedCount
//    usedCount ← 0
//    for i in 0..capacity-1:
//        if arr[i] < 0.0 then break
//        usedCount ← usedCount + 1
//    // emit output
//    print "{"
//    for i in 0..usedCount-1:
//        print arr[i]
//        if i < usedCount-1 then print ", "
//    print "}"
//
void printUsed(const double arr[], int capacity)
{
    // Determine how many elements are "used"
    int usedCount = 0;
    if (capacity > 0) {
        for (int i = 0; i < capacity; ++i) {
            if (arr[i] < 0.0) break;
            ++usedCount;
        }
    }

    std::cout << "{";
    for (int i = 0; i < usedCount; ++i) {
        std::cout << arr[i];
        if (i < usedCount - 1) {
            std::cout << ", ";
        }
    }
    std::cout << "}";
    // NOTE: no newline here by design
}


// ==============================
// WF8: Print all
// ==============================
//
// SPECIFICATION:
//   Input :
//       arr[]    → static array of doubles
//       capacity → total number of elements
//   Output:
//       Prints to stdout the ENTIRE array (length = capacity) in the form:
//           {v1, v2, ..., vCapacity}
//       This includes both used (>= 0.0) and unused (-1.0) elements.
//       Prints "{}" if capacity <= 0. No trailing newline.
//   Behavior:
//       Iterates 0..capacity-1 and prints each element, separating with ", ".
//       Does not alter stream state (precision, fixed, etc.).
//
// NOTES:
//   - This function intentionally prints -1.0 for unused elements, exactly as stored.
//   - Caller controls any surrounding text and newline.
//   - No globals, no STL containers.
//
// PSEUDOCODE:
//
// Detailed refinement
//    if capacity <= 0 then
//        print "{}"
//        return
//    print "{"
//    for i in 0..capacity-1:
//        print arr[i]
//        if i < capacity-1 then
//            print ", "
//    print "}"
//
void printAll(const double arr[], int capacity)
{
    if (capacity <= 0) {
        std::cout << "{}";
        return;
    }

    std::cout << "{";
    for (int i = 0; i < capacity; ++i) {
        std::cout << arr[i];
        if (i < capacity - 1) {
            std::cout << ", ";
        }
    }
    std::cout << "}";
    // NOTE: no newline here by design
}


// ==============================
// WF9: Compare used
// ==============================
//
// SPECIFICATION:
//   Input :
//       arr1[], capacity1 → first static array and its capacity
//       arr2[], capacity2 → second static array and its capacity
//   Output:
//       int → comparison result:
//              -1 if used(arr1) < used(arr2)
//               0 if used(arr1) == used(arr2)
//              +1 if used(arr1) > used(arr2)
//   Behavior:
//       Counts “used” elements in each array (values >= 0.0), stopping at
//       the first -1.0 per the assignment’s convention. Compares the counts.
//       Performs no I/O.
//
// NOTES:
//   - Relies on WF4 (countUsed) for correctness and reuse.
//   - No globals, no STL containers.
//   - Works for any non-negative capacities.
//
// PSEUDOCODE:
//
// Detailed refinement
//    u1 ← 0; u2 ← 0
//    if capacity1 > 0 then u1 ← countUsed(arr1, capacity1)
//    if capacity2 > 0 then u2 ← countUsed(arr2, capacity2)
//    if u1 < u2 then
//        return -1
//    else if u1 > u2 then
//        return +1
//    else
//        return 0
//
int compareUsed(const double arr1[], int capacity1,
                const double arr2[], int capacity2)
{
    int u1 = (capacity1 > 0) ? countUsed(arr1, capacity1) : 0;
    int u2 = (capacity2 > 0) ? countUsed(arr2, capacity2) : 0;

    if (u1 < u2) return -1;
    if (u1 > u2) return +1;
    return 0;
}


// From <cmath> (already declared) --> std::fabs

// ==============================
// WF10: Check limits ±x%
// ==============================
//
// SPECIFICATION:
//   Inputs:
//     - arr1[], capacity1 : first static array (e.g., CURRENT values)
//     - arr2[], capacity2 : second static array (e.g., EXPECTED values)
//     - percent           : tolerance percentage x (e.g., 30 means ±30% band)
//   Output:
//     - int: number of elements in arr1 that are OUTSIDE the ±x% band
//            around corresponding elements in arr2
//            If the arrays do not have the SAME number of used elements,
//            return -1.
//   Behavior:
//     - Consider only “used” elements (>= 0.0) from the start of each array,
//       stopping at first -1.0 (unused marker).
//     - First, compute u1 = used(arr1), u2 = used(arr2). If u1 != u2 → return -1.
//     - For i in [0 .. u1-1], check if:
//           arr2[i] * (1 - x/100)  <=  arr1[i]  <=  arr2[i] * (1 + x/100)
//       Count how many violate this condition and return that count.
//     - Handles arr2[i] == 0.0 correctly: band collapses to [0, 0], so only 0 is “within”.
//     - No I/O; no globals.
//
// NOTES:
//   - We treat 'percent' as non-negative; if negative is passed, we use its absolute value.
//   - A tiny epsilon is used to avoid floating-point boundary issues.
//   - Uses countUsed (WF4) for reliability and reuse.
//
// PSEUDOCODE:
//
// Detailed refinement
//    u1 ← (capacity1 > 0) ? countUsed(arr1, capacity1) : 0
//    u2 ← (capacity2 > 0) ? countUsed(arr2, capacity2) : 0
//    if u1 != u2 then return -1
//    tol ← fabs(percent) / 100.0
//    eps ← 1e-12
//    outside ← 0
//    for i ← 0 to u1-1:
//        a1 ← arr1[i]; a2 ← arr2[i]
//        low  ← a2 * (1.0 - tol)
//        high ← a2 * (1.0 + tol)
//        // include epsilon to avoid rejecting values due to tiny FP errors
//        if (a1 + eps) < low or (a1 - eps) > high then
//            outside ← outside + 1
//    return outside
//
int checkLimits(const double arr1[], int capacity1,
                const double arr2[], int capacity2,
                double percent)
{
    const int u1 = (capacity1 > 0) ? countUsed(arr1, capacity1) : 0;
    const int u2 = (capacity2 > 0) ? countUsed(arr2, capacity2) : 0;

    if (u1 != u2) {
        return -1; // mismatching number of used elements
    }

    const double tol = std::fabs(percent) / 100.0;
    const double eps = 1e-12;
    int outside = 0;

    for (int i = 0; i < u1; ++i) {
        const double base = arr2[i];
        const double low  = base * (1.0 - tol);
        const double high = base * (1.0 + tol);
        const double v    = arr1[i];

        // Allow tiny epsilon wiggle room on both bounds
        if ((v + eps) < low || (v - eps) > high) {
            ++outside;
        }
    }

    return outside;
}


// ==============================
// WF11: Variance between arrays
// ==============================
//
// SPECIFICATION:
//   Inputs:
//     - arr1[], capacity1 : first static array (e.g., CURRENT values)
//     - arr2[], capacity2 : second static array (e.g., EXPECTED values)
//   Output:
//     - double: variance v = (1/N) * Σ (a1[i] - a2[i])^2, using only the first N "used" elements,
//               where N is the used count; if used counts differ OR N == 0, return -1.0
//
//   Behavior:
//     - Determine used counts u1 and u2 (values >= 0.0, stop at first -1.0).
//     - If u1 != u2, return -1.0 (mismatching used length).
//     - If u1 == 0 (both empty), return -1.0 (variance undefined).
//     - Otherwise, compute the mean squared difference of element pairs 0..N-1.
//     - No I/O. No mutation of inputs.
//
// NOTES:
//   - Relies on WF4 (countUsed) to determine used elements count.
//   - Uses simple arithmetic; no need for std::pow for performance/precision.
//   - No globals, no STL containers.
//
// PSEUDOCODE:
//
// Detailed refinement
//    u1 ← (capacity1 > 0) ? countUsed(arr1, capacity1) : 0
//    u2 ← (capacity2 > 0) ? countUsed(arr2, capacity2) : 0
//    if u1 != u2 then
//        return -1.0
//    if u1 == 0 then
//        return -1.0
//    totalSq ← 0.0
//    for i ← 0 .. u1-1:
//        diff ← arr1[i] - arr2[i]
//        totalSq ← totalSq + (diff * diff)
//    return totalSq / static_cast<double>(u1)
//
double varianceBetween(const double arr1[], int capacity1,
                       const double arr2[], int capacity2)
{
    const int u1 = (capacity1 > 0) ? countUsed(arr1, capacity1) : 0;
    const int u2 = (capacity2 > 0) ? countUsed(arr2, capacity2) : 0;

    if (u1 != u2) {
        return -1.0;                 // mismatching number of used elements
    }
    if (u1 == 0) {
        return -1.0;                 // no data → variance undefined by spec choice
    }

    double totalSq = 0.0;
    for (int i = 0; i < u1; ++i) {
        const double diff = arr1[i] - arr2[i];
        totalSq += diff * diff;
    }
    return totalSq / static_cast<double>(u1);
}
