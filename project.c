#include <time.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#define YOU 1
#define ME 0
#define EMPTY -1
struct Table{
    int **mytable;
    uint8_t row;
    uint8_t column;
};
bool isMovesLeft(struct Table *t) {
    for (int i = 0; i < t->row; i++) {
        for (int j = 0; j < t->column; j++) {
            if (t->mytable[i][j] == EMPTY) {
                return true; // Vẫn còn ít nhất một ô trống
            }
        }
    }
    return false; // Bàn cờ đã đầy
}
void print_the_table(struct Table *t) {
    for (int i = 0; i < t->row; i++) {
        int *currentRow = t->mytable[i];
        for (int j = 0; j < t->column; j++)
            printf("%d ", currentRow[j]);
        printf("\n");
    }
}
int evaluate(struct Table *t) {
    for (int i = 0; i < 3; i++) {
        if (t->mytable[i][0] == t->mytable[i][1] && t->mytable[i][1] == t->mytable[i][2]) {
            if (t->mytable[i][0] == ME) return +10;
            else if (t->mytable[i][0] == YOU) return -10;
        }
        if (t->mytable[0][i] == t->mytable[1][i] && t->mytable[1][i] == t->mytable[2][i]) {
            if (t->mytable[0][i] == ME) return +10;
            else if (t->mytable[0][i] == YOU) return -10;
        }
    }
    if (t->mytable[0][0] == t->mytable[1][1] && t->mytable[1][1] == t->mytable[2][2]) {
        if (t->mytable[0][0] == ME) return +10;
        else if (t->mytable[0][0] == YOU) return -10;
    }
    if (t->mytable[0][2] == t->mytable[1][1] && t->mytable[1][1] == t->mytable[2][0]) {
        if (t->mytable[0][2] == ME) return +10;
        else if (t->mytable[0][2] == YOU) return -10;
    }
    return 0;
}
int minimax(struct Table *t, int depth, bool isMax) {
    int score = evaluate(t);
    if (score == 10 || score == -10) return score;
    if (!isMovesLeft(t)) return 0;
    if (isMax) {
        int best = -1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (t->mytable[i][j] == -1) {
                    t->mytable[i][j] = ME;
                    int val = minimax(t, depth + 1, !isMax);
                    if (val > best) best = val;
                    t->mytable[i][j] = -1;
                }
            }
        }
        return best;
    } else {
        int best = 1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (t->mytable[i][j] == -1) {
                    t->mytable[i][j] = YOU;
                    int val = minimax(t, depth + 1, !isMax);
                    if (val < best) best = val;
                    t->mytable[i][j] = -1;
                }
            }
        }
        return best;
    }
}
void findBestMove(struct Table *t) {
    int bestVal = -1000;
    int row = -1, col = -1;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (t->mytable[i][j] == -1) {
                t->mytable[i][j] = ME;
                int moveVal = minimax(t, 0, false);
                t->mytable[i][j] = -1;
                if (moveVal > bestVal) {
                    row = i; col = j;
                    bestVal = moveVal;
                }
            }
        }
    }
    t->mytable[row][col] = ME;
}
void checkTheGame(struct Table *t, bool foundYou, bool foundSystem){
        int** table = t->mytable;
        if(table[0][0] == YOU && table[0][1] == YOU && table[0][2] == YOU){
            foundYou = true;
            foundSystem = false;
        }else if(table[0][0] == ME && table[1][1] == ME && table[0][2] == ME){
            foundYou = false;
            foundSystem = true;
        }else if(table[1][0] == YOU && table[1][1] == YOU && table[1][2] == YOU){
            foundYou = true;
            foundSystem = false;
        }else if(table[1][0] == ME && table[1][1] == ME && table[1][2] == ME){
            foundYou = false;
            foundSystem = true;
        }else if(table[0][0] == YOU && table[1][1] == YOU && table[2][2] == YOU){
            foundYou = true;
            foundSystem = false;
        }else if(table[2][2] == ME && table[1][1] == ME && table[0][0] == ME){
            foundYou = false;
            foundSystem = true;
        }else if(table[0][2] == YOU && table[1][1] == YOU && table[2][0] == YOU){
            foundYou = true;
            foundSystem = false;
        }else if(table[0][2] == ME && table[1][1] == ME && table[2][0] == ME){
            foundYou = false;
            foundSystem = true;
        }
}

int main(){
    struct Table *table = malloc(sizeof(struct Table));
    table->column = 3;
    table->row = 3;
    table->mytable = (int**) malloc(sizeof(int*) * table->row);
    bool myturn = true;
    for(int i = 0; i < table->row; i++) {
    table->mytable[i] = (int*) malloc(sizeof(int) * table->column);
    for(int j = 0; j < table->column; j++) {
        table->mytable[i][j] = EMPTY;
    }
}
    printf("Welcome To Tic-Tac-Toe\n");
    printf("This game is simple, type the value row and column, for example: 0,2 \n");
    printf("It means 0 is row index and 2 is column index\n");
    printf("If the column, diagonal or line fulls of 1 and it is not blocked, you win !\n");
    printf("Type 0 if you want to play, 1 if you want to stop and 2 if you want to exit\n");
    int row_index, column_index;
    int option = 0;
    scanf("%d", &option);
    if(option == 0){
    while(1){
    int score = evaluate(table);
    if(score == -10) {
        printf("Congratulations! You win!\n");
        break;
    } else if(score == 10) {
        printf("AI wins! Better luck next time.\n");
        break;
    } else if(!isMovesLeft(table)) {
        printf("It's a Draw!\n");
        break;
    }

    if(myturn){
        printf("Your turn (row, col): ");
        if(scanf("%d, %d", &row_index, &column_index) == 2) {
            if(row_index < 3 && column_index < 3 && table->mytable[row_index][column_index] == EMPTY) {
                table->mytable[row_index][column_index] = YOU;
                myturn = false;
                system("cls");
            } else {
                printf("Invalid move, try again.\n");
            }
        }
    } else {
        printf("AI is thinking...\n");
        findBestMove(table);
        print_the_table(table);
        myturn = true;
    }
}

    }
}


