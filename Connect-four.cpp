#include <iostream>
#include <windows.h>

using namespace std;

bool win = false;
char board[6][7] = {
    {'*', '*', '*', '*', '*', '*', '*'},
    {'*', '*', '*', '*', '*', '*', '*'},
    {'*', '*', '*', '*', '*', '*', '*'},
    {'*', '*', '*', '*', '*', '*', '*'},
    {'*', '*', '*', '*', '*', '*', '*'},
    {'*', '*', '*', '*', '*', '*', '*'}
};

void player_turn() {
    int column;
    cout << "Please enter the column (0-6) : ";
    cin >> column;
    while (column<0 || column>6) {
        cout << "Column out of range, Please enter again : ";
        cin >> column;
    }
    int count=0;
    for (int i=5; i>=0; i--) {
        if (board[i][column]!='*') {
            count++;
        }
    }
    while (count==6) {
        count=0;
        cout << "This column is full, Please select another column : ";
        cin >> column;
        for (int i=5; i>=0; i--) {
        if (board[i][column]!='*') {
            count++;
        }    
    }
}
    for (int row=5; row>=0; row--) {
        if (board[row][column] == '*') {
            board[row][column] = 'X';
            break;
        }
    }
    for (int i=0; i<6; i++) {
        cout << "| ";
        for (int j=0; j<7; j++) {
            cout << board[i][j] << " | ";
        }
        cout << endl;
    }
    cout << endl;
    Sleep(2000);
}

void npc_turn() {
   int column, count=0;
   bool stat=false;
   while (stat==false) {
    column = rand() % 7;
    for (int i=5; i>=0; i--) {
        if (board[i][column]!='*') {
            count++;
        }
        }
    if (count<6) {
        stat=true;
    }
   }
   for (int i=5; i>=0; i--) {
    if (board[i][column]=='*') {
        board[i][column]='O';
        break;
    }
   }
   for (int i=0; i<6; i++) {
    cout << "| ";
    for (int j=0; j<7; j++) {
        cout << board[i][j] << " | ";
    }
    cout << endl;
   }
   cout << endl;
   Sleep(2000);
}

void check_npc() {
for (int row=0; row<6; row++) {
    for (int column=0; column<7; column++) {
        if ((board[row][column]=='O' && board[row][column+1]=='O' && board[row][column+2]=='O' && board[row][column+3]=='O') ||
            (board[row][column]=='O' && board[row+1][column]=='O' && board[row+2][column]=='O' && board[row+3][column]=='O') ||
            (board[row][column]=='O' && board[row+1][column+1]=='O' && board[row+2][column+2]=='O' && board[row+3][column+3]=='O') ||
            (board[row][column]=='O' && board[row+1][column-1]=='O' && board[row+2][column-2]=='O' && board[row+3][column-3]=='O')) {
            win = true;
        }
    }
}
if (win==true) {
    cout << "NPC has won!";
}
}


void check_player() {
for (int row=0; row<6; row++) {
    for (int column=0; column<7; column++) {
        if ((board[row][column]=='X' && board[row][column+1]=='X' && board[row][column+2]=='X' && board[row][column+3]=='X') ||
            (board[row][column]=='X' && board[row+1][column]=='X' && board[row+2][column]=='X' && board[row+3][column]=='X') ||
            (board[row][column]=='X' && board[row+1][column+1]=='X' && board[row+2][column+2]=='X' && board[row+3][column+3]=='X') ||
            (board[row][column]=='X' && board[row+1][column-1]=='X' && board[row+2][column-2]=='X' && board[row+3][column-3]=='X')) {
            win = true;
        }
    }
}
if (win==true) {
    cout << "You have won!";
}
}

int main() {
    string turn;
    int quantity=0;
    cout << "Welcome to Connect-four!" << endl;
    cout << "Would you like to go first (Yes / No)? ";
    cin >> turn;
    for (int i=0; i<6; i++) {
                cout << "| ";
                for (int j=0; j<7; j++) {
                    cout << board[i][j] << " | ";
                }
                cout << endl;
            }
    cout << endl;
    while (win==false) {
        if (turn=="Yes") {
            player_turn();
            quantity++;
            check_player();
            if (win==true) {
                break;
            }
            if (quantity==42) {
                cout << "It's a draw!";
            }
            npc_turn();
            quantity++;
            check_npc();
            if(win==true) {
                break;
            }
            if (quantity==42) {
                cout << "It's a draw!";
            }
        }
        else if (turn=="No") {
            npc_turn();
            quantity++;
            check_npc();
            if(win==true) {
                break;
            }
            if (quantity==42) {
                cout << "It's a draw!";
            }
             player_turn();
             quantity++;
            check_player();
            if (win==true) {
                break;
            }
            if (quantity==42) {
                cout << "It's a draw!";
            }
        }
        else {
            cout << "Invalid input, Please enter again : ";
            cin >> turn;
        }
    }
    return 0;
}