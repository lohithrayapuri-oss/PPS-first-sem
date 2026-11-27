#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int index;
    float value;
} Element;

typedef struct {
    int dimension;
    int nnz;
    Element *data;
} SparseVector;

// Sort elements by index
int compare(const void *a, const void *b) {
    Element *x = (Element *)a;
    Element *y = (Element *)b;

    return (x->index > y->index) -
           (x->index < y->index);
}

// Read sparse vector
SparseVector readVector(int dimension, char name) {
    SparseVector v;

    v.dimension = dimension;

    printf("\nEnter number of entries in Vector %c: ", name);
    scanf("%d", &v.nnz);

    if (v.nnz < 0) {
        printf("Invalid number of entries!\n");
        exit(1);
    }

    v.data = malloc(v.nnz * sizeof(Element));

    if (v.nnz > 0 && v.data == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    printf("Enter index and value:\n");

    for (int i = 0; i < v.nnz; i++) {
        printf("Entry %d: ", i + 1);
        scanf("%d %f", &v.data[i].index,
              &v.data[i].value);

        if (v.data[i].index < 0 ||
            v.data[i].index >= dimension) {
            printf("Invalid index!\n");
            exit(1);
        }
    }

    return v;
}

// Sort and combine duplicate indices
void normalize(SparseVector *v) {
    qsort(v->data, v->nnz,
          sizeof(Element), compare);

    int k = 0;

    for (int i = 0; i < v->nnz; i++) {
        if (k > 0 &&
            v->data[k - 1].index == v->data[i].index) {

            v->data[k - 1].value += v->data[i].value;
        }
        else {
            v->data[k++] = v->data[i];
        }
    }

    v->nnz = k;
}

// Display vector
void display(SparseVector v, char name) {
    printf("\nVector %c: ", name);

    for (int i = 0; i < v.nnz; i++) {
        printf("(%d, %.2f) ",
               v.data[i].index,
               v.data[i].value);
    }

    if (v.nnz == 0)
        printf("Empty");

    printf("\n");
}

// Calculate sparse dot product
float dotProduct(SparseVector a, SparseVector b) {
    int i = 0, j = 0;
    float sum = 0;

    while (i < a.nnz && j < b.nnz) {

        if (a.data[i].index < b.data[j].index) {
            i++;
        }

        else if (a.data[i].index > b.data[j].index) {
            j++;
        }

        else {
            sum += a.data[i].value *
                   b.data[j].value;

            i++;
            j++;
        }
    }

    return sum;
}

// Main function
int main() {
    int dimension;

    printf("SPARSE VECTOR DOT PRODUCT\n");

    printf("\nEnter vector dimension: ");
    scanf("%d", &dimension);

    if (dimension <= 0) {
        printf("Invalid dimension!\n");
        return 1;
    }

    SparseVector A = readVector(dimension, 'A');
    SparseVector B = readVector(dimension, 'B');

    normalize(&A);
    normalize(&B);

    display(A, 'A');
    display(B, 'B');

    float result = dotProduct(A, B);

    printf("\nDot Product = %.2f\n", result);

    free(A.data);
    free(B.data);

    return 0;
}
