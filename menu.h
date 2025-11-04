/*
 * ---------------------------------------------------------------------------
 * File:        menu.h
 * Author:      George Nicolaides
 * Student ID:  25033328
 * Course:      EE6161 – Advanced Programming
 * Assignment:  #1 – Industrial Production Line Monitoring
 * Date:        October 2025
 * ---------------------------------------------------------------------------
 * Description:
 *   This header file declares the prototypes for all menu functions (MF1-MF4)
 *   used in the assignment. The functions operate on static arrays of type double
 *   and handle both “used” and “unused” array elements as defined by the specification.
 *
 *   All implementations are located in menu.cpp.
 * ---------------------------------------------------------------------------
 */

#ifndef MENU_H
#define MENU_H


// MF1: Random-fill demo (capacity 10, fill 7 values in [0,10])
// Prints:
//   used array = {...}
//   all array = {...}
//   Values range from min to max
// NOTE: Starts and ends by printing two newline characters.
void MF1();


// MF2: Expected vs Current (random-filled; capacity 100, 50 values each in [10.0, 20.0])
// Seeds: expected -> 7, current -> 15
// Prints:
//   X values are within 30% of expected values and remaining Y values are outside this range.
//   Expected values range from Emin to Emax and current values range from Cmin to Cmax
//   Current values have variance v
// NOTE: Starts and ends by printing two newline characters.
void MF2();


// MF3: Keyboard-driven expected/current arrays (capacity 100)
// Flow:
//   - Read expected values from keyboard (WF1)
//   - Read current values from keyboard (WF1)
//   - Compare used counts and print one of:
//       "Both arrays have the same number of used elements"
//       "Current values has more used elements"
//       "Expected values has more elements"
//     If counts differ, also print "Mismatching number of used elements" and TERMINATE MF3.
//   - Otherwise:
//       Print: "X values are within 5% of expected values and remaining Y values are outside this range."
//       Print: "Current values have variance v"
// Notes:
//   - Starts and ends by printing two newline characters.
//   - Each message on its own line.
void MF3();


// MF4: Expected (capacity 50) + 10 sets of current (2D: 10 x 50), all from keyboard
// Flow:
//   - Read expected values (WF1) into a 1D array of capacity 50.
//   - Read 10 sets of current values (WF1) into a 2D array [10][50].
//   - Compare used-count of expected vs each current set; if ANY mismatch:
//       print "Mismatching number of used elements" and TERMINATE MF4.
//   - Otherwise, for each set i:
//       print "Current Values #i has variance v"
//   - Then print:
//       "Set X has lowest variance (at value v1) and set Z has highest variance (at value v2)"
// Notes:
//   - Starts and ends with two newline characters.
//   - Each message on its own line.
void MF4();


#endif // MENU_H
