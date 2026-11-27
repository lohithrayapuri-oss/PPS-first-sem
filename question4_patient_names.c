#include <stdio.h>
#include <string.h>

#define SIZE 32

/* Reads one line, keeps leading spaces, and removes one final newline.
   Returns 1 on success and 0 if the line is too long or input fails. */
int readName(char buffer[SIZE], const char *prompt) {
    int ch;
    size_t len;

    printf("%s", prompt);
    if (fgets(buffer, SIZE, stdin) == NULL)
        return 0;

    len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';       /* remove exactly one newline */
        return 1;
    }

    if (len == SIZE - 1) {
        ch = getchar();
        if (ch != '\n' && ch != EOF) {
            while (ch != '\n' && ch != EOF)
                ch = getchar();
            return 0;                /* input exceeded 31 characters */
        }
    }
    return 1;
}

int main(void) {
    char original[SIZE];
    char registration[SIZE];
    char display[SIZE];
    char suffix[SIZE];
    size_t nameLength, suffixLength;

    printf("PATIENT NAME COMPARISON AND DISPLAY\n");

    if (!readName(original, "Enter patient name: ")) {
        printf("Name is too long or could not be read.\n");
        return 1;
    }
    if (!readName(registration, "Enter registration name: ")) {
        printf("Registration name is too long or could not be read.\n");
        return 1;
    }
    if (!readName(suffix, "Enter ward suffix (example: -WARD-A): ")) {
        printf("Suffix is too long or could not be read.\n");
        return 1;
    }

    /* Exact comparison: leading spaces are significant. */
    if (strcmp(original, registration) == 0)
        printf("\nRegistration match: YES\n");
    else
        printf("\nRegistration match: NO\n");

    /* Build a separate display copy; never modify original[]. */
    nameLength = strlen(original);
    suffixLength = strlen(suffix);

    if (nameLength + suffixLength >= SIZE) {
        printf("Cannot append suffix: resulting label exceeds 31 characters.\n");
        return 1;
    }

    strcpy(display, original);
    strcat(display, suffix);

    printf("Original name (preserved): [%s]\n", original);
    printf("Display label            : [%s]\n", display);

    return 0;
}
