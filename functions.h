/*
 * ---------------------------------------------------------------------------
 * File:        functions.h
 * Author:      George Nicolaides
 * Student ID:  25033328
 * Course:      EE6161 – Advanced Programming
 * Assignment:  #1 – Industrial Production Line Monitoring
 * Date:        October 2025
 * ---------------------------------------------------------------------------
 * Description:
 *   This header file declares the prototypes for all working functions (WF1–WF11)
 *   used in the assignment. The functions operate on static arrays of type double
 *   and handle both “used” and “unused” array elements as defined by the specification.
 *
 *   All implementations are located in functions.cpp.
 * ---------------------------------------------------------------------------
 */

#ifndef FUNCTIONS_H
#define FUNCTIONS_H


// WF1: Fill from keyboard
// Reads non-negative doubles from stdin into 'arr' untill a negative is seen
// or 'capacity' is reached. Unused slots are set to -1.0.
// Returns the number of used elements written.
int fillFromKeyboard(double arr[], int capaxity);


// WF2: Fill with random
// Receives: array, capacity, number to fill, min, max, seed
// Fills up to 'toFill' elements with random doubles in [minVal, maxVal].
// Ensures most values have a fractional part. If seed >= 0, seeds RNG with it;
// if seed < 0, leaves RNG state unchanged. Remaining elements are left unchanged.
// Returns the number of elements actually written.
int fillWithRandom(double arr[], int capacity, int toFill, double minVal, double maxVal, long long seed);


// WF3: Clear array
// Sets all elements to the unused marker (-1.0).
// Returns the number of elements set (i.e., capacity).
int clearArray(double arr[], int capacity);


// WF4: Count used
// Counts elements marked as "used" (>= 0.0). Stops on first -1.0, assuming
// all remaining elements are unused per spec.
// Returns the count of used elements.
int countUsed(const double arr[], int capacity);


// WF5: Find min
// Returns the minimum among "used" elements (values >= 0.0).
// If no used elements exist or capacity <= 0, returns -1.0 (unused marker).
double findMin(const double arr[], int capacity);

// WF6: Find max
// Returns the maximum among "used" elements (values >= 0.0).
// If no used elements exist or capacity <= 0, returns -1.0 (unused marker).
double findMax(const double arr[], int capacity);


// WF7: Print used
// Prints only the "used" elements (values >= 0.0) in the form {n1, n2, ..., nk}.
// If there are no used elements, prints {}.
// NOTE: This function prints ONLY the brace-enclosed list and NO trailing newline.
//       The caller (e.g., MF1) should print any surrounding text and the newline.
void printUsed(const double arr[], int capacity);


// WF8: Print all
// Prints ALL elements (used and unused) in the form {n1, n2, ..., nCapacity}.
// Unused elements are printed as -1 (per assignment spec).
// NOTE: Prints only the brace-enclosed list and NO trailing newline.
void printAll(const double arr[], int capacity);


// WF9: Compare used
// Compares the number of used elements (>= 0.0) in two arrays.
// Returns: -1 if arr1 has fewer used elements than arr2,
//           0 if they are equal,
//          +1 if arr1 has more used elements than arr2.
int compareUsed(const double arr1[], int capacity1,
                const double arr2[], int capacity2);


// WF10: Check limits
// Compares used elements of arr1 to arr2 element-by-element and counts how many
// arr1[i] are OUTSIDE the ±percent% band around arr2[i].
// Returns:
//   - number of out-of-range elements if both arrays have the same used count
//   - -1 if the number of used elements differs between arrays
int checkLimits(const double arr1[], int capacity1,
                const double arr2[], int capacity2,
                double percent);


// WF11: Variance between arrays
// Computes v = (1/N) * sum_{i=0..N-1} (arr1[i] - arr2[i])^2
// considering ONLY the 'used' elements (>= 0.0) from the start of each array.
// Preconditions:
//   - Both arrays must have the SAME number of used elements N (> 0).
// Returns:
//   - v (double) if N > 0 and used counts match
//   - -1.0 if used counts differ OR if N == 0 (no used data)
double varianceBetween(const double arr1[], int capacity1,
                       const double arr2[], int capacity2);


#endif // FUNCTIONS_H
