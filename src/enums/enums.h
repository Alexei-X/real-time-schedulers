#ifndef ENUM_H
#define ENUM_H

/**
 * @brief Represents the scheduling algorithm.
 */
enum Scheduling {
    RM, ///< 0 = Rate Monotonic
    DM, ///< 1 = Deadline Monotonic
    EDF ///< 2 = Earliest Deadline First
};

/**
 * @brief Represents the heuristic for partitioning.
 */
enum Heuristic {
    FF, ///< 0 = First-Fit
    BF, ///< 1 = Best-Fit
    NF, ///< 2 = Next-Fit
    WF  ///< 3 = Worst-Fit
};

/**
 * @brief Represents the sorting for the tasks.
 */
enum Sorting {
    DU, ///< 0 = Decreased Utilization Order
    IU  ///< 1 = Increased Utilization Order
};

/**
 * @brief Represents the different typesets possible.
 */
enum TypeSet {
    AS_ARB, ///< 0 = Asynchronous Arbitrary Deadlines System
    AS_CON, ///< 1 = Asynchronous Constrained Deadlines System
    AS_IMP, ///< 2 = Asynchronous Implicit Deadlines System
    SY_ARB, ///< 3 = Synchronous Arbitrary Deadlines System
    SY_CON, ///< 4 = Synchronous Constrained Deadlines System
    SY_IMP  ///< 5 = Synchronous Implicit Deadlines System
};

#endif // ENUM_H