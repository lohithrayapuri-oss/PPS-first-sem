#include <stdio.h>

#define MAX_PATIENTS 40

int main(void) {
    int n;
    int id[MAX_PATIENTS];
    int severity[MAX_PATIENTS];
    int arrival[MAX_PATIENTS];
    int eligible[MAX_PATIENTS];
    int order[MAX_PATIENTS];
    int count = 0;

    printf("PATIENT RANKING - TOP THREE\n");
    printf("Enter number of patients (maximum %d): ", MAX_PATIENTS);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_PATIENTS) {
        printf("Invalid number of patients.\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        arrival[i] = i;
        printf("\nPatient %d - enter integer ID, severity score, eligible (1=yes, 0=no): ", i + 1);
        if (scanf("%d %d %d", &id[i], &severity[i], &eligible[i]) != 3 ||
            (eligible[i] != 0 && eligible[i] != 1)) {
            printf("Invalid input.\n");
            return 1;
        }

        if (eligible[i])
            order[count++] = i;
    }

    /* Sort only the index array; original parallel arrays stay unchanged.
       Higher severity ranks first; earlier arrival breaks ties. */
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            int a = order[i];
            int b = order[j];

            if (severity[b] > severity[a] ||
                (severity[b] == severity[a] && arrival[b] < arrival[a])) {
                int temp = order[i];
                order[i] = order[j];
                order[j] = temp;
            }
        }
    }

    if (count == 0) {
        printf("\nNo eligible patients.\n");
        return 0;
    }

    printf("\nTop eligible patient ranks:\n");
    int limit = count < 3 ? count : 3;
    for (int rank = 0; rank < limit; rank++) {
        int i = order[rank];
        printf("Rank %d: ID=%d, Severity=%d, Arrival position=%d\n",
               rank + 1, id[i], severity[i], arrival[i]);
    }

    printf("\nOriginal patient records remain in their input order.\n");
    return 0;
}
