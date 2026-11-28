#include <stdio.h>
#include <stdlib.h>

char board[9];

void resetBoard(void) {
    for (int i = 0; i < 9; i++)
        board[i] = '1' + i;
}

void drawBoard(void) {
    printf("\n");
    printf("     |     |     \n");
    printf("  %c  |  %c  |  %c  \n", board[0], board[1], board[2]);
    printf("_____|_____|_____\n");
    printf("     |     |     \n");
    printf("  %c  |  %c  |  %c  \n", board[3], board[4], board[5]);
    printf("_____|_____|_____\n");
    printf("     |     |     \n");
    printf("  %c  |  %c  |  %c  \n", board[6], board[7], board[8]);
    printf("     |     |     \n\n");
}


int checkStatus(void) {
    int wins[8][3] = {
        {0, 1, 2}, {3, 4, 5}, {6, 7, 8},   /* rows */
        {0, 3, 6}, {1, 4, 7}, {2, 5, 8},   /* columns */
        {0, 4, 8}, {2, 4, 6}               /* diagonals */
    };

    for (int i = 0; i < 8; i++) {
        if (board[wins[i][0]] == board[wins[i][1]] &&
            board[wins[i][1]] == board[wins[i][2]])
            return 1;
    }

    for (int i = 0; i < 9; i++) {
        if (board[i] != 'X' && board[i] != 'O')
            return 0;
    }
    return -1;
}

int getMove(char player) {
    int choice;
    char buffer[100];

    while (1) {
        printf("Player %c, enter a position (1-9): ", player);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL)
            exit(0);

        if (sscanf(buffer, "%d", &choice) != 1 || choice < 1 || choice > 9) {
            printf("Invalid input. Enter a number from 1 to 9.\n");
            continue;
        }
        if (board[choice - 1] == 'X' || board[choice - 1] == 'O') {
            printf("That square is already taken. Try again.\n");
            continue;
        }
        return choice - 1;
    }
}

int main(void) {
    char again;
    char buffer[100];

    do {
        char player = 'X';
        int status = 0;

        resetBoard();

        while (status == 0) {
            drawBoard();
            int move = getMove(player);
            board[move] = player;
            status = checkStatus();

            if (status == 0)
                player = (player == 'X') ? 'O' : 'X';
        }

        drawBoard();
        if (status == 1)
            printf("Player %c wins!\n", player);
        else
            printf("It's a draw!\n");

        printf("\nPlay again? (y/n): ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL)
            break;
        again = buffer[0];
    } while (again == 'y' || again == 'Y');

    printf("Thanks for playing!\n");
    return 0;
}