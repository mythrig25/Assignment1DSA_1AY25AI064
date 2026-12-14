#include <stdio.h>

#define MAX 20

typedef struct {
    int row, col, value;
} Term;

void fastTranspose(Term original[], Term transposed[]) {
    int rowCount[MAX] = {0};
    int startPosition[MAX] = {0};
    int nextPosition[MAX];
    int i, column, position, total;

    total = original[0].value;
    transposed[0].row = original[0].col;
    transposed[0].col = original[0].row;
    transposed[0].value = total;

    for (i = 1; i <= total; i++)
        rowCount[original[i].col]++;

    startPosition[0] = 1;

    for (i = 1; i < original[0].col; i++)
        startPosition[i] = startPosition[i - 1] + rowCount[i - 1];

    printf("\\nrow_terms[]: ");
    for (i = 0; i < original[0].col; i++)
        printf("%d ", rowCount[i]);

    printf("\\nstarting_pos[]: ");
    for (i = 0; i < original[0].col; i++)
        printf("%d ", startPosition[i]);

    for (i = 0; i < original[0].col; i++)
        nextPosition[i] = startPosition[i];

    for (i = 1; i <= total; i++) {
        column = original[i].col;
        position = nextPosition[column]++;

        transposed[position].row = original[i].col;
        transposed[position].col = original[i].row;
        transposed[position].value = original[i].value;
    }
}

void displayTriples(Term matrix[]) {
    int i;

    printf("Row\\tCol\\tValue\\n");
    for (i = 0; i <= matrix[0].value; i++)
        printf("%d\\t%d\\t%d\\n",
               matrix[i].row, matrix[i].col, matrix[i].value);
}

int main(void) {
    int matrix[MAX][MAX];
    int rows, cols, i, j, nonZeroCount = 0;
    Term original[MAX * MAX + 1], transposed[MAX * MAX + 1];

    printf("Enter rows and columns: ");
    if (scanf("%d %d", &rows, &cols) != 2 ||
        rows <= 0 || rows > MAX || cols <= 0 || cols > MAX) {
        printf("Invalid matrix dimensions.\\n");
        return 1;
    }

    printf("Enter matrix elements row by row:\\n");
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            if (scanf("%d", &matrix[i][j]) != 1)
                return 1;

            if (matrix[i][j] != 0) {
                nonZeroCount++;
                original[nonZeroCount].row = i;
                original[nonZeroCount].col = j;
                original[nonZeroCount].value = matrix[i][j];
            }
        }
    }

    original[0].row = rows;
    original[0].col = cols;
    original[0].value = nonZeroCount;

    printf("\\nOriginal matrix triples:\\n");
    displayTriples(original);

    fastTranspose(original, transposed);

    printf("\\nTransposed matrix triples:\\n");
    displayTriples(transposed);

    printf("\\nTriples are already in row-major order.\\n");
    return 0;
}
