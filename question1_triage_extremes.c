#include <stdio.h>

#define EXCLUDED 9999

int main(void) {
    int n, score;
    int minScore = 0, maxScore = 0;
    int minFirst = -1, minLast = -1;
    int maxFirst = -1, maxLast = -1;
    int validCount = 0;

    printf("HOSPITAL TRIAGE - EXTREME SCORES\n");
    printf("Enter number of records: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid number of records.\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("Enter score for record %d (9999 to exclude): ", i);
        if (scanf("%d", &score) != 1) {
            printf("Invalid input.\n");
            return 1;
        }

        if (score == EXCLUDED)
            continue;

        if (validCount == 0) {
            minScore = maxScore = score;
            minFirst = minLast = maxFirst = maxLast = i;
        } else {
            if (score < minScore) {
                minScore = score;
                minFirst = minLast = i;
            } else if (score == minScore) {
                minLast = i;
            }

            if (score > maxScore) {
                maxScore = score;
                maxFirst = maxLast = i;
            } else if (score == maxScore) {
                maxLast = i;
            }
        }
        validCount++;
    }

    if (validCount == 0) {
        printf("\nNo eligible scores were entered.\n");
        return 0;
    }

    printf("\nLeast urgent (minimum score): %d\n", minScore);
    printf("First occurrence position: %d\n", minFirst);
    printf("Last occurrence position : %d\n", minLast);

    printf("\nMost urgent (maximum score): %d\n", maxScore);
    printf("First occurrence position: %d\n", maxFirst);
    printf("Last occurrence position : %d\n", maxLast);

    printf("\nPositions are zero-based and excluded scores are ignored.\n");
    return 0;
}
