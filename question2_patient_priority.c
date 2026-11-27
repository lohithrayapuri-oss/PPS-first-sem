#include <stdio.h>

typedef enum {
    GREEN,
    AMBER,
    RED,
    INDETERMINATE
} Category;

const char *categoryName(Category c) {
    switch (c) {
        case RED: return "RED";
        case AMBER: return "AMBER";
        case GREEN: return "GREEN";
        default: return "INDETERMINATE";
    }
}

/*
   Before index k: apply the original threshold rules directly.
   Thus a missing value (-1) is evaluated by the thresholds.
   From index k onward: any missing sensor value gives INDETERMINATE.
*/
Category classifyPatient(int oxygen, int pulse, int index, int k) {
    if (index >= k && (oxygen == -1 || pulse == -1))
        return INDETERMINATE;

    if (oxygen < 90 || pulse > 130)
        return RED;
    if (oxygen < 95 || pulse > 110)
        return AMBER;
    return GREEN;
}

int main(void) {
    int n, k;
    int shift, oxygen, pulse;
    int previousShift = 0;
    int currentStreak = 0;
    int longestStreak = 0;
    int totalRed = 0;
    int firstRecord = 1;

    printf("PATIENT PRIORITY CLASSIFICATION\n");
    printf("Enter number of records: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid number of records.\n");
        return 1;
    }

    printf("Enter policy-change index k (0 to %d): ", n);
    if (scanf("%d", &k) != 1 || k < 0 || k > n) {
        printf("Invalid policy-change index.\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("\nRecord %d - enter shift number, oxygen (-1 if missing), pulse (-1 if missing): ", i);
        if (scanf("%d %d %d", &shift, &oxygen, &pulse) != 3) {
            printf("Invalid input.\n");
            return 1;
        }

        if (!firstRecord && shift != previousShift) {
            printf("Shift %d: total RED records = %d, longest consecutive RED streak = %d\n",
                   previousShift, totalRed, longestStreak);
            currentStreak = 0;
            longestStreak = 0;
            totalRed = 0;
        }

        Category result = classifyPatient(oxygen, pulse, i, k);
        printf("Classification: %s\n", categoryName(result));

        if (result == RED) {
            totalRed++;
            currentStreak++;
            if (currentStreak > longestStreak)
                longestStreak = currentStreak;
        } else {
            currentStreak = 0;
        }

        previousShift = shift;
        firstRecord = 0;
    }

    if (!firstRecord) {
        printf("Shift %d: total RED records = %d, longest consecutive RED streak = %d\n",
               previousShift, totalRed, longestStreak);
    }

    return 0;
}
