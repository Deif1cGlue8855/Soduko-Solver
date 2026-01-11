#include <iostream>


bool checkRow(int y,int x, int attempt, int board[9][9]){
    for(int i = 0; i < 9 ; i++){
        if(board[y][i] == attempt){
            return false;
        }
    }
    return true;
}

bool checkCol(int y,int x, int attempt, int board[9][9]){
    for(int i = 0; i < 9; i++){
        if(board[i][x] == attempt){
            return false;
        }
   }
    return true;
}

bool checkBox(int y, int x, int attempt, int board[9][9]){
    int box_y = (y/3)*3;
    int box_x = (x/3)*3;

    for(int i = box_y; i < box_y+3; i++){
        for(int j = box_x; j < box_x+3; j++){
            if(board[i][j] == attempt){
                return false;
            }
        }
    }
    return true;
}


void printBoard(int board[9][9]){
    std::cout << std::endl << "╔═══╦═══╦═══╗" << std::endl;
    for(int i = 0; i < 9; i++){
        if(i == 3 || i== 6){
            std::cout << "╠═══╬═══╬═══╣" << std::endl << "║";
        }
        else{std::cout << "║";}
        for(int j = 0; j < 9; j++){
            if(board[i][j] == 0){
                std::cout << " ";
            }
            else{
                std::cout << board[i][j];
            }

            if(j == 2 || j == 5){
                std::cout << "║";
            }
        }    

        std::cout << "║"<< std::endl;
    }
    std::cout << "╚═══╩═══╩═══╝" << std::endl;
}

bool solve(int board[9][9]){
    int pointers[81][2];
    int count = 0;

    for(int i = 0; i < 9; i++){
        for(int j = 0; j < 9; j++){
            if(board[i][j] == 0){
                pointers[count][0] = i;//store y value
                pointers[count][1] = j;//store x value

                count++;
            }
        }   
        //std::cout << std::endl; 
    }

    int point = 0;
    int attempt = 1;
    while(point < count){

        int y = pointers[point][0];
        int x = pointers[point][1];
        if(checkRow(y,x,attempt,board) == true && checkCol(y,x,attempt,board)== true && checkBox(y,x,attempt,board)== true){

            board[y][x] = attempt;
            attempt = 1;
            point++;
            //std::cout << "DONE" << std::endl;
        }
        else{
            if(attempt != 9){
                attempt++;
            }
            else{
                board[y][x] = 0;
                point--;
                //std::cout << "CHNAGE: " << board[pointers[point][0]][pointers[point][1]] << std::endl;
                attempt = board[pointers[point][0]][pointers[point][1]];
            }
        }

        //std::cout << point << " " << count<< std::endl;
        //printBoard(board);
    }
    
    return true; //Solved successfully
}


int main(){
    int board[9][9] ={
        { 0, 0, 1,   7, 0, 2,   9, 0, 0},
        { 8, 7, 0,   0, 0, 0,   0, 4, 2},
        { 0, 0, 0,   0, 4, 0,   0, 0, 0},

        { 6, 0, 0,   0, 5, 0,   7, 0, 9},
        { 7, 0, 0,   0, 1, 0,   0, 0, 3},
        { 4, 0, 2,   0, 8, 0,   0, 0, 1},

        { 0, 0, 0,   0, 6, 0,   0, 0, 0},
        { 2, 3, 0,   0, 0, 0,   0, 1, 6},
        { 0, 0, 4,   5, 0, 3,   8, 0, 0}};
    printBoard(board);

    std::cout << std::endl << "=========" << std::endl;
    bool b = solve(board);

    printBoard(board);

    return 0; 
}
