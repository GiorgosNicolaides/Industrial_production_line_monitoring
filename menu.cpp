/*
 * ---------------------------------------------------------------------------
 * File:        menu.cpp
 * Author:      George Nicolaides
 * Student ID:  20033328
 * Course:      EE6161 – Advanced Programming
 * Assignment:  #1 – Industrial Production Line Monitoring
 * Date:        October 2025
 * ---------------------------------------------------------------------------
 * Description:
 *   Menu function implementations (MF1–MF4). This file currently includes MF1,
 *   which demonstrates filling a static array with random doubles, printing
 *   used/all views, and reporting min/max.
 *
 *   Output formatting strictly follows the brief:
 *     - Each menu function prints two leading and two trailing newlines.
 *     - Each message is printed on its own line.
 * ---------------------------------------------------------------------------
 * Revision History:
 *   23/10/2025 – Implemented MF1
 *   24/10/2025 - Implemented MF2, MF3 and MF4
 *   26/10/2025 - Function polish
 * ---------------------------------------------------------------------------
 */

#include <iostream>
#include <ctime> // time(nullptr)
#include "menu.h"
#include "functions.h" // Working Functions


// ==============================
// MF1: Random-fill and report
// ==============================
//
// SPECIFICATION:
//   - Create an array of 10 elements.
//   - Fill it with 7 random values in range [0, 10] using seed:
//       static_cast<unsigned int>(time(nullptr))
//   - Print:
//       "used array = { ... }"               // only used values
//       "all array = { ... }"                // includes unused (-1.0)
//       "Values range from min to max"       // min/max over used elements
//   - Start and end by printing two newline characters. Each message on its own line.
//
// IMPLEMENTATION NOTES:
//   - We explicitly clear the array first so the remaining (unused) slots are -1.0.
//   - We rely on WF7/8 to print lists without trailing newlines.
//   - We do not alter stream formatting (precision etc.).
//
// PSEUDOCODE:
//
// High-level
//    create array a[10]
//    clearArray(a, 10)           // set all to -1.0
//    seed ← (unsigned int)time(nullptr)
//    fillWithRandom(a, 10, 7, 0.0, 10.0, seed)
//    print "\n\n"
//    print "used array = "; printUsed(a,10); print "\n"
//    print "all array = ";  printAll(a,10);  print "\n"
//    min ← findMin(a,10); max ← findMax(a,10)
//    print "Values range from " << min << " to " << max << "\n"
//    print "\n\n"
//
void MF1(){

    const int CAP = 10;
    double a[CAP];

    // Ensure unused slots are marked as -1.0 before filling the first 7 positions
    clearArray(a, CAP);

    const unsigned int seed = static_cast<unsigned int>(time(nullptr));
    (void) fillWithRandom(a, CAP, 7, 0.0, 10.0, static_cast<long long> (seed));

    std::cout << "\n\n";

    std::cout << "Used Array = ";
    printUsed(a, CAP);
    std::cout << "\n";

    std::cout << "All Array = ";
    printAll(a, CAP);
    std::cout << "\n";

    const double min = findMin(a, CAP);
    const double max = findMax(a, CAP);
    std::cout << "Values range from " << min << " to " << max << "\n";

    std::cout << "\n\n";

}



// ==============================
// MF2: Expected vs Current statistics
// ==============================
//
// SPECIFICATION:
//   - Create arrays for expected values and current values (each capacity 100).
//   - Fill BOTH with 50 random values in range [10.0, 20.0].
//       * expected -> seed = 7
//       * current  -> seed = 15
//   - Print, each on its own line:
//       "X values are within 30% of expected values and remaining Y values are outside this range."
//       "Expected values range from Emin to Emax and current values range from Cmin to Cmax"
//       "Current values have variance v"
//   - Begin and end with two newline characters.
//
// IMPLEMENTATION NOTES:
//   - Arrays are cleared first so unused slots are marked -1.0.
//   - Tolerance is ±30%. We print “30%” to match the computation.
//   - We rely on WF10 (checkLimits) and WF11 (varianceBetween), plus WF5/WF6 for min/max,
//     and WF4 for used counts.
//
// PSEUDOCODE:
//
// High-level
//    const CAP ← 100; FILL ← 50
//    double expected[CAP], current[CAP]
//    clearArray(expected, CAP); clearArray(current, CAP)
//    fillWithRandom(expected, CAP, FILL, 10.0, 20.0, 7)
//    fillWithRandom(current,  CAP, FILL, 10.0, 20.0, 15)
//    print "\n\n"
//    outside ← checkLimits(current, CAP, expected, CAP, 30.0)
//    used ← countUsed(expected, CAP)
//    within ← used - outside
//    print "X within 30% ... and remaining Y outside"
//    emin ← findMin(expected, CAP); emax ← findMax(expected, CAP)
//    cmin ← findMin(current,  CAP); cmax ← findMax(current,  CAP)
//    print ranges line
//    var ← varianceBetween(current, CAP, expected, CAP)
//    print variance line
//    print "\n\n"
//
void MF2(){

    const int CAP  = 100;
    const int FILL = 50;
    const double PCT = 30.0;  // single source of truth

    double expected[CAP];
    double current[CAP];

    clearArray(expected, CAP);
    clearArray(current,  CAP);

    (void) fillWithRandom(expected, CAP, FILL, 10.0, 20.0, 7);
    (void) fillWithRandom(current,  CAP, FILL, 10.0, 20.0, 15);

    std::cout << "\n\n";

    const int outside = checkLimits(current, CAP, expected, CAP, PCT);
    const int used    = countUsed(expected, CAP);
    const int within  = (outside >= 0 && used >= 0) ? (used - outside) : 0;
    const int remain  = (outside >= 0) ? outside : 0;

    std::cout << within
              << " values are within " << static_cast<int>(PCT)
              << "% of expected values and remaining "
              << remain
              << " values are outside this range.\n";

    const double emin = findMin(expected, CAP);
    const double emax = findMax(expected, CAP);
    const double cmin = findMin(current,  CAP);
    const double cmax = findMax(current,  CAP);

    std::cout << "Expected values range from " << emin << " to " << emax
              << " and current values range from " << cmin << " to " << cmax << "\n";

    const double var = varianceBetween(current, CAP, expected, CAP);
    std::cout << "Current values have variance " << var << "\n";

    std::cout << "\n\n";
}


#include <iomanip> // setprecision()
// ==============================
// MF3: Keyboard input + comparisons
// ==============================
//
// SPECIFICATION:
//   - Create expected[] and current[] with capacity 100.
//   - Read expected values from keyboard (stop on negative).
//   - Read current values from keyboard (stop on negative).
//   - Compare number of used elements and print exactly ONE of:
//       "Both arrays have the same number of used elements"
//       "Current values has more used elements"
//       "Expected values has more elements"
//     If not equal, also print:
//       "Mismatching number of used elements"
//     and terminate MF3 (not the application).
//   - Otherwise (counts equal):
//       • Evaluate ±5%: print
//           "X values are within 5% of expected values and remaining Y values are outside this range."
//       • Compute variance (current vs expected): print
//           "Current values have variance v"
//   - Begin and end with two newline characters.
//
// IMPLEMENTATION NOTES:
//   - Uses WF1 (fillFromKeyboard) to read both arrays.
//   - Uses WF9 (compareUsed), WF10 (checkLimits), WF11 (varianceBetween), WF4 (countUsed).
//   - No extra prompts are printed during WF1; MF3 just brackets output per spec.
//
// PSEUDOCODE:
//
// High-level
//    CAP ← 100
//    expected[CAP], current[CAP]
//    clearArray(expected, CAP); clearArray(current, CAP)
//    fillFromKeyboard(expected, CAP)
//    fillFromKeyboard(current,  CAP)
//    print "\n\n"
//    cmp ← compareUsed(expected, CAP, current, CAP)
//    if cmp == 0:
//        print "Both arrays have the same number of used elements"
//        outside ← checkLimits(current, CAP, expected, CAP, 5.0)
//        used ← countUsed(expected, CAP)
//        within ← used - outside
//        print "X within 5% ... remaining Y outside ..."
//        var ← varianceBetween(current, CAP, expected, CAP)
//        print "Current values have variance v"
//    else if cmp < 0:
//        print "Current values has more used elements"
//        print "Mismatching number of used elements"
//        return
//    else:
//        print "Expected values has more elements"
//        print "Mismatching number of used elements"
//        return
//    print "\n\n"
//
void MF3(){

    const int CAP = 100;
    double expected[CAP];
    double current[CAP];

    clearArray(expected, CAP);
    clearArray(current,  CAP);

    // Read expected, then current (WF1 does no prompts)
    (void) fillFromKeyboard(expected, CAP);
    (void) fillFromKeyboard(current,  CAP);

    std::cout << "\n\n";

    // Unify numeric formatting for stable outputs
    std::cout.setf(std::ios::fixed);
    std::cout << std::setprecision(6);

    const int cmp = compareUsed(expected, CAP, current, CAP);

    if (cmp == 0) {

        std::cout << "Both arrays have the same number of used elements\n";

        const int outside = checkLimits(current, CAP, expected, CAP, 5.0);
        const int used    = countUsed(expected, CAP);
        const int within  = (outside >= 0) ? (used - outside) : 0;
        const int remain  = (outside >= 0) ? outside : 0;

        // EXACT wording:
        std::cout << within
                  << " values are within 5% of expected values and remaining "
                  << remain
                  << " values are outside this range.\n";

        const double var = varianceBetween(current, CAP, expected, CAP);

        std::cout << "Current values have variance " << var << "\n";

        std::cout << "\n\n";
        return;
    }

    if (cmp < 0) {

        std::cout << "Current values has more used elements\n";
        std::cout << "Mismatching number of used elements\n";
        std::cout << "\n\n";
        return;
    }

    // cmp > 0
    std::cout << "Expected values has more elements\n";
    std::cout << "Mismatching number of used elements\n";
    std::cout << "\n\n";
}



/*
 * MF4: Expected + 10 sets of Current (keyboard-driven)
 *
 * SPECIFICATION:
 *   - Create expected values array (capacity 50).
 *   - Create 2D array for current values (10 sets × capacity 50).
 *   - Read expected values from keyboard (WF1).
 *   - Read 10 sets of current values from keyboard (WF1).
 *   - Compare used-count of expected with each current set:
 *       If ANY mismatch → print "Mismatching number of used elements" and terminate MF4.
 *   - Otherwise:
 *       For each set i, compute variance vs expected and print:
 *           "Current Values #i has variance v"
 *       Finally, find and print:
 *           "Set X has lowest variance (at value v1) and set Z has highest variance (at value v2)"
 *   - Begin and end with two newline characters; each message on its own line.
 *
 * IMPLEMENTATION NOTES:
 *   - Uses WF1 (fillFromKeyboard) for input, WF4 (countUsed) to compare lengths,
 *     WF11 (varianceBetween) for per-set variance.
 *   - All arrays are cleared to -1.0 before reading, so unused tail is well-defined.
 *   - Index i in the output is the 0-based index in the 2D array, per spec wording.
 *
 * PSEUDOCODE:
 *
 * High-level
 *   CAP <- 50; ROWS <- 10
 *   double expected[CAP]; double current[ROWS][CAP]
 *   clearArray(expected, CAP)
 *   for r in 0..ROWS-1: clearArray(current[r], CAP)
 *   fillFromKeyboard(expected, CAP)
 *   for r in 0..ROWS-1: fillFromKeyboard(current[r], CAP)
 *   print "\n\n"
 *   expUsed <- countUsed(expected, CAP)
 *   for r in 0..ROWS-1:
 *       curUsed <- countUsed(current[r], CAP)
 *       if curUsed != expUsed:
 *           print "Mismatching number of used elements"
 *           print "\n\n"
 *           return
 *   // matched lengths; compute per-set variances
 *   bestIdx <- 0; worstIdx <- 0
 *   bestVar <- varianceBetween(current[0], CAP, expected, CAP)
 *   worstVar <- bestVar
 *   print "Current Values #0 has variance bestVar"
 *   for r in 1..ROWS-1:
 *       v <- varianceBetween(current[r], CAP, expected, CAP)
 *       print "Current Values #r has variance v"
 *       if v < bestVar: bestVar <- v; bestIdx <- r
 *       if v > worstVar: worstVar <- v; worstIdx <- r
 *   print "Set bestIdx has lowest variance (at value bestVar) and set worstIdx has highest variance (at value worstVar)"
 *   print "\n\n"
 */
void MF4(){

    const int CAP  = 50;  // Capacity 50
    const int ROWS = 10;  // 10 sets of current values

    double expected[CAP];
    double current[ROWS][CAP];

    // Initialize arrays to unused (-1.0)
    clearArray(expected, CAP);
    for (int r = 0; r < ROWS; ++r) {
        clearArray(current[r], CAP);
    }

    // Read expected values from keyboard
    (void) fillFromKeyboard(expected, CAP);

    // Read 10 sets of current values from keyboard
    for (int r = 0; r < ROWS; ++r) {
        (void) fillFromKeyboard(current[r], CAP);
    }

    std::cout << "\n\n";

    // Verify used counts match for every set; terminate MF4 on any mismatch
    const int expUsed = countUsed(expected, CAP);
    for (int r = 0; r < ROWS; ++r) {
        const int curUsed = countUsed(current[r], CAP);
        if (curUsed != expUsed) {
            std::cout << "Mismatching number of used elements\n";
            std::cout << "\n\n";
            return; // terminate MF4 only
        }
    }

    // Compute per-set variances and track min/max
    double bestVar  = varianceBetween(current[0], CAP, expected, CAP);
    double worstVar = bestVar;
    int    bestIdx  = 0;
    int    worstIdx = 0;

    std::cout << "Current Values #0 has variance " << bestVar << "\n";

    for (int r = 1; r < ROWS; ++r) {
        const double v = varianceBetween(current[r], CAP, expected, CAP);
        std::cout << "Current Values #" << r << " has variance " << v << "\n";
        if (v < bestVar) {
            bestVar = v;
            bestIdx = r;
        }
        if (v > worstVar) {
            worstVar = v;
            worstIdx = r;
        }
    }

    std::cout << "Set " << bestIdx << " has lowest variance (at value " << bestVar
              << ") and set " << worstIdx << " has highest variance (at value " << worstVar << ")\n";

    std::cout << "\n\n";

}

