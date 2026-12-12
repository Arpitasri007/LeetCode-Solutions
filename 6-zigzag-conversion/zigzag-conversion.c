#include <stdlib.h>
#include <string.h>

char* convert(char* s, int numRows) {
    int len = strlen(s);

    if (numRows == 1 || numRows >= len) {
        char *res = (char*)malloc((len + 1) * sizeof(char));
        strcpy(res, s);
        return res;
    }

    char **rows = (char**)malloc(numRows * sizeof(char*));

    for (int i = 0; i < numRows; i++) {
        rows[i] = (char*)malloc((len + 1) * sizeof(char));
        rows[i][0] = '\0';
    }

    int currRow = 0;
    int goingDown = 0;

    for (int i = 0; i < len; i++) {
        int rowLen = strlen(rows[currRow]);
        rows[currRow][rowLen] = s[i];
        rows[currRow][rowLen + 1] = '\0';

        if (currRow == 0 || currRow == numRows - 1)
            goingDown = !goingDown;

        currRow += goingDown ? 1 : -1;
    }

    char *result = (char*)malloc((len + 1) * sizeof(char));
    result[0] = '\0';

    for (int i = 0; i < numRows; i++) {
        strcat(result, rows[i]);
        free(rows[i]);
    }

    free(rows);

    return result;
}