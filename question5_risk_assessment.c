#include <stdio.h>

typedef enum {
    CATEGORY_LOW,
    CATEGORY_MEDIUM,
    CATEGORY_HIGH,
    CATEGORY_INVALID
} Category;

typedef int (*PolicyFunction)(int inputScore,
                              int *adjustedScore,
                              int *valid);

/* Example policy 1. Thresholds are demonstration values because
   the assignment does not provide a risk-scoring formula. */
int oldPolicy(int inputScore, int *adjustedScore, int *valid) {
    if (inputScore < 0 || inputScore > 100) {
        *valid = 0;
        return 0;
    }

    *adjustedScore = inputScore;
    *valid = 1;
    return 1;
}

/* Example policy 2 demonstrates a replaceable policy module. */
int newPolicy(int inputScore, int *adjustedScore, int *valid) {
    if (inputScore < 0 || inputScore > 100) {
        *valid = 0;
        return 0;
    }

    *adjustedScore = inputScore + 5;
    if (*adjustedScore > 100)
        *adjustedScore = 100;

    *valid = 1;
    return 1;
}

Category getCategory(int score) {
    if (score < 0 || score > 100)
        return CATEGORY_INVALID;
    if (score >= 70)
        return CATEGORY_HIGH;
    if (score >= 40)
        return CATEGORY_MEDIUM;
    return CATEGORY_LOW;
}

const char *categoryName(Category c) {
    switch (c) {
        case CATEGORY_LOW: return "LOW";
        case CATEGORY_MEDIUM: return "MEDIUM";
        case CATEGORY_HIGH: return "HIGH";
        default: return "INVALID";
    }
}

/* Caller outputs are committed only after all checks and assessment succeed.
   Returns 1 for success and 0 for failure. */
int assessRisk(int inputScore,
               int *callerScore,
               int *validity,
               Category *category,
               PolicyFunction policy) {
    int localAdjusted = 0;
    int localValid = 0;

    if (callerScore == NULL || validity == NULL ||
        category == NULL || policy == NULL)
        return 0;

    if (!policy(inputScore, &localAdjusted, &localValid) || !localValid)
        return 0;

    Category localCategory = getCategory(localAdjusted);
    if (localCategory == CATEGORY_INVALID)
        return 0;

    /* Commit all results only after successful assessment. */
    *callerScore = localAdjusted;
    *validity = localValid;
    *category = localCategory;
    return 1;
}

int main(void) {
    int inputScore;
    int adjustedScore = -999; /* sentinel proves failure leaves it unchanged */
    int valid = 0;
    Category category = CATEGORY_INVALID;
    PolicyFunction selectedPolicy;

    printf("MODULAR RISK ASSESSMENT\n");
    printf("Enter input score (0-100): ");
    if (scanf("%d", &inputScore) != 1) {
        printf("Invalid input.\n");
        return 1;
    }

    selectedPolicy = oldPolicy; /* Change to newPolicy to use revised policy. */

    if (assessRisk(inputScore, &adjustedScore, &valid,
                   &category, selectedPolicy)) {
        printf("Assessment successful.\n");
        printf("Adjusted score: %d\n", adjustedScore);
        printf("Validity flag : %d\n", valid);
        printf("Risk category : %s\n", categoryName(category));
    } else {
        printf("Assessment failed. Caller score remains: %d\n", adjustedScore);
    }

    return 0;
}
