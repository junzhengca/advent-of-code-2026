#include <stdio.h>

#define TREE '#'
#define LAND '.'

int main() {
    // read the input file
    FILE *file = fopen("./input.txt", "r");
    if (file == NULL) {
        perror("failed to open file");
        return 1;
    }

    // who don't have unlimited memory lol
    int grid[1024][1024];


    int row_count = 0;
    int col_count = 0;
    char line_buffer[256];
    while (fgets(line_buffer, sizeof(line_buffer), file) != NULL) {   
        for (int i = 0; line_buffer[i] != '\0' && line_buffer[i] != '\n'; i++) {
            char c = line_buffer[i];
            grid[row_count][i] = c;
            if (i + 1 > col_count) col_count = i + 1;
        }
        row_count++;
    }

    // close file
    fclose(file);


    // ------------------- ACTUAL SOLUTION ------------------------
    // we basically have to look to the right and down, never look back
    // minus one since no point checking the edge ones
    int total_squares = 0;
    for (int row_index = 0; row_index < row_count - 1; row_index++) {
        for (int col_index = 0; col_index < col_count - 1; col_index++) {
            // go right and find every single instance of tree that we can
            // possibly find on that row, but only if we are at a tree
            if (grid[row_index][col_index] == TREE) {
                for (int k = col_index + 1; k < col_count; k++) {
                    // if we found another tree, then we can just check and see if we
                    // we meet the square requirement
                    // this can probably be optimized, but we are just going to go through
                    // the full grid
                    if (grid[row_index][k] == TREE) {
                        int distance = k - col_index;
                        if (row_index + distance < row_count && grid[row_index + distance][col_index] == TREE && grid[row_index + distance][k] == TREE) {
                            total_squares++;
                        }
                    }
                }
            }
        }
    }
    printf("total squares %d", total_squares);


    // ------------------- SOLUTION FOR PART 2 --------------------------
    int total_rotated_squares = 0;
    
    // we basically have to make sure x_1/y_1, x_2/y_2, x_3/y_3, x_4/y_4 are all TREE
    
    for (int y_1 = 0; y_1 < row_count; y_1++) {
        for (int x_1 = 0; x_1 < col_count; x_1++) {
            
            if (grid[y_1][x_1] == TREE) {
                // y_2/x_2 pair
                for (int y_2 = y_1; y_2 < row_count; y_2++) {
                    for (int x_2 = x_1 + 1; x_2 < col_count; x_2++) {

                        if (grid[y_2][x_2] == TREE) {

                            // now we find y_3/x_3 and y_4/x_4
                            int y_3 = y_1 + x_2 - x_1;
                            int x_3 = x_1 - (y_2 - y_1);

                            int y_4 = y_3 + (y_2 - y_1);
                            int x_4 = x_3 + (x_2 - x_1);

                            printf("%d %d %d %d\n", y_3, x_3, y_4, x_4);

                            if (grid[y_3][x_3] == TREE && grid[y_4][x_4] == TREE) {
                                total_rotated_squares++;
                            }

                        }

                    }
                }
            }
        
        }
    }

    printf("total rotated squares %d", total_rotated_squares);

    return 0;
}


/**

.#...
....#
.....
#....
...#.


 */