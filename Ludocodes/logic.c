#include "Types.h"


//function to initialize pieces to the base state
void INITIALIZE_BASE(){
    for(int i=0; i<Players; i++){
        for(int j=0; j<Pieces; j++){
            piece[i][j].loc = Base;
            piece[i][j].position = -1;
            piece[i][j].total_dicevalue = 0;
            piece[i][j].toss=-1;
        }
    }
}

//function to set up the board with the starting  and  approach points for each player
void INITIALIZE_BOARD(){
    for(int i=0; i<Players; i++){
        for(int j=0; j<Pieces; j++){
            switch(i){
            case 0:
                piece[0][j].startingpoint = 28;
                piece[0][j].approach = 26;
                break;
            case 1:
                piece[1][j].startingpoint = 41;
                piece[1][j].approach = 39;
                break;
            case 2:
                piece[2][j].startingpoint = 2;
                piece[2][j].approach = 0;
                break;
            case 3:
                piece[3][j].startingpoint = 15;
                piece[3][j].approach = 13;
                break;
            }
        }
    }
}
//array to hold pieces for each player
void INITIALIZE_PLAYERS(){
    for(int i=0; i<Players; i++){
        PLAYER[i].num_inbase = Pieces;
        PLAYER[i].num_inboard = 0;
        PLAYER[i].num_inhome = 0;
        PLAYER[i].num_capture - 0;
        PLAYER[i].count = 0;
        PLAYER[i].round = 0;
    }
}

const char* pieces[Players][Pieces] = {
    {"R1","R2","R3","R4"},
    {"G1","G2","G3","G4"},
    {"Y1","Y2","Y3","Y4"},
    {"B1","B2","B3","B4"}
};
const char* players[Players] = {"red","green","yellow","blue"};

// Function to print the names of the pieces for each player
void PrintPieces(int playerindex){
    printf("The %s player has four (04) pieces named %s, %s, %s and %s.\n",players[playerindex],pieces[playerindex][0],pieces[playerindex][1],pieces[playerindex][2],pieces[playerindex][3]);
}
// Function to roll a dice (returns a value between 1 and 6)
int rolldice(){
    return (rand()%6) + 1;
}
// Function to simulate a coin toss (returns 0 or 1)
int coin_toss(){
    return rand()%2;
}
// Function to check and handle piece captures
void capture_check(int player,int pieceindex){
     for(int i =0; i<Players; i++){
        if(i !=player){
            for(int j=0; j<Pieces;j++ ){
                // If another player's piece is on the same spot, capture it
                if( piece[i][j].loc == Board&&piece[player][pieceindex].position==piece[i][j].position){
                    piece[i][j].loc = Base;
                    piece[i][j].position = -1;
                    PLAYER[i].num_inbase++;
                    PLAYER[i].num_inboard--;
                    piece[i][j].total_dicevalue = 0;
                    printf("%s piece %s captures %s %s and return it to the base.\n",players[player],pieces[player][pieceindex],players[i],pieces[i][j]);
                    printf("%s player has %d/4 pieces on the board %d/4 pieces on the base.\n",players[i],PLAYER[i].num_inboard,PLAYER[i].num_inbase);
                    PLAYER[player].num_capture =1;
                    return;
                }
            }
        }
    }
}
// Function to move a piece based on the rolled dice value
void move_piece(int player,int dice_value){
    int round;
    int a=-1,b=-1,c=-1;
    // Check if there are any pieces in the base that can be moved out (on rolling a 6)
    for(int i=0; i<Pieces; i++){
        if(piece[player][i].loc == Base){
            a =i;
            break;
        }
    }
    // Select a piece that is already on the board to move
    int choosepiece=rand()%Pieces;
    for(int i=0; i<Pieces; i++){
        if(piece[player][choosepiece].loc == Board){
            b = choosepiece;
            break;
        }
    choosepiece = (choosepiece +1)% Pieces;
    }
    // Check if any piece is in the homestraight and can reach home with the current roll
    for(int i=0; i<Pieces; i++){
        if(piece[player][i].loc == Homestraight&& dice_value==HOMESTRAIGHT-piece[player][i].homestraight){
            c = i;
            break;
        }
    }
    // Check if any piece is in the homestraight that closer to home and can move with current roll
    for(int i=0; i<Pieces; i++){
        if(piece[player][i].loc == Homestraight &&dice_value<(HOMESTRAIGHT-piece[player][i].homestraight)){
            c = i;
            break;
        }
    }
    // Move the piece from the base to the board on rolling a 6
    if(dice_value == 6 && a>=0){
        piece[player][a].position = piece[player][a].startingpoint;
        piece[player][a].loc = Board;
        PLAYER[player].num_inbase--;
        PLAYER[player].num_inboard++;
        printf("%s moves piece %s to the starting point.\n",players[player],pieces[player][a]);
        printf("%s player has %d/4 pieces on the board %d/4 pieces on the base.\n",players[player],PLAYER[player].num_inboard,PLAYER[player].num_inbase);
        piece[player][a].toss=coin_toss();
        if(piece[player][a].toss==0){
            printf("%s is moving counter clockwise.\n",pieces[player][a]);
        }
        else{
            printf("%s is moving clockwise.\n",pieces[player][a]);
        }
        return;
    }

    else if(c>=0){
        // Move the piece from homestraight to home if possible
        if(dice_value==(HOMESTRAIGHT - piece[player][c].homestraight)){
            piece[player][c].loc = Home;
            PLAYER[player].num_inhome++;
            PLAYER[player].num_inboard--;
            piece[player][c].homestraight = HOMESTRAIGHT;
            piece[player][c].total_dicevalue += dice_value;
            printf("%s moves piece %s from %d to Home.\n",players[player],pieces[player][c],piece[player][c].homestraight);
            printf("%s reached home\n",pieces[player][c]);
            printf("%s has %d/4 on the base, %d/4 on the board %d/4 on the home.\n",players[player],PLAYER[player].num_inbase,PLAYER[player].num_inboard,PLAYER[player].num_inhome);
            return;
        }
        else if(dice_value<HOMESTRAIGHT - piece[player][c].homestraight){
             // Move within the homestraight
            printf("%s moves piece %s from %d to ",players[player],pieces[player][c],piece[player][c].homestraight);
            piece[player][c].homestraight += dice_value;
            piece[player][c].total_dicevalue += dice_value;
            printf("%d.\n",piece[player][c].homestraight);
            return;
        }
    }
    else if(b>=0){
        // Move the piece on the board
        if(piece[player][b].toss == 1){
            // Moving clockwise
            printf("%s moves piece %s from L%d to ",players[player],pieces[player][b],piece[player][b].position);
            piece[player][b].total_dicevalue += dice_value;
            piece[player][b].position = (piece[player][b].position + dice_value)%Board_size;
            if(piece[player][b].total_dicevalue>=Board_size-1){
                piece[player][b].homestraight =piece[player][b].position- piece[player][b].approach ;
                piece[player][b].loc = Homestraight;
                if(piece[player][b].homestraight == HOMESTRAIGHT){
                    piece[player][b].loc = Home;
                    PLAYER[player].num_inhome++;
                    PLAYER[player].num_inboard--;
                    printf("Home.\n");
                    printf("%s reached home\n",pieces[player][b]);
                    printf("%s has %d/Pieces on the base, %d/Pieces on the board %d/Pieces on the home.\n",players[player],PLAYER[player].num_inbase,PLAYER[player].num_inboard,PLAYER[player].num_inhome);
                }
                else{
                    printf("%d in homestraight.\n",piece[player][b].homestraight);
                }
            }
            else{
                printf("L%d.\n",piece[player][b].position);
                if(piece[player][b].position !=2&&piece[player][b].position !=15&&piece[player][b].position !=28&&piece[player][b].position !=41){
                    capture_check(player,b);
                }
            }
            return;
        }
        else if(piece[player][b].toss==0){
            // Moving counterclockwise
            printf("%s moves piece %s from L%d to ",players[player],pieces[player][b],piece[player][b].position);
            piece[player][b].total_dicevalue += dice_value;
            if(piece[player][b].total_dicevalue>=Board_size+3){
                piece[player][b].homestraight =piece[player][b].approach- piece[player][b].position+dice_value ;
                piece[player][b].loc = Homestraight;
                if(piece[player][b].homestraight == HOMESTRAIGHT){
                    piece[player][b].loc = Home;
                    PLAYER[player].num_inhome++;
                    PLAYER[player].num_inboard--;
                    printf("Home.\n");
                    printf("%s has %d/Pieces on the base, %d/Pieces on the board %d/Pieces on the home.\n",players[player],PLAYER[player].num_inbase,PLAYER[player].num_inboard,PLAYER[player].num_inhome);
                }
                else{
                    printf("%d in homestraight.\n",piece[player][b].homestraight);
                }
            }
            else{
                piece[player][b].position = ( Board_size + piece[player][b].position- dice_value)%Board_size;
                printf("L%d.\n",piece[player][b].position);
                if(piece[player][b].position !=2&&piece[player][b].position !=15&&piece[player][b].position !=28&&piece[player][b].position !=41){
                    capture_check(player,b);
                }
            }
            return;
        }
    }
}

int check_win_condition(int player){
    return (PLAYER[player].num_inhome == Pieces);
}
void summarising_round(int player){
    for(int i=0; i<Players; i++){
        printf("\n");
        printf("%s player now has %d/4 pieces on the base %d/4 pieces on board %d/4 pieces on home.\n",players[player],PLAYER[player].num_inbase,PLAYER[player].num_inboard,PLAYER[player].num_inhome);
        printf("=================================\n");
        printf("    Location of pieces %s\n",players[player]);
        printf("=================================");
        for(int j=0; j<Pieces; j++){
            if(piece[player][j].loc==Base){
                printf("\nPiece %s -> Base",pieces[player][j]);
            }
            else if(piece[player][j].loc==Board){
                printf("\nPiece %s -> L%d",pieces[player][j],piece[player][j].position);
            }
            else if(piece[player][j].loc ==Homestraight){
                printf("\nPiece %s -> %d in homestraight",pieces[player][j],piece[player][j].homestraight);
            }
            else{
                printf("\nPiece %s -> Home",pieces[player][j]);
            }
        }
        printf("\n");
        player= (player+1)%Players;
    }
    printf("\n");

}
