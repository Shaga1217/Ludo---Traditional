#include "Types.h"

int main(){
    srand(time(0));          // Initialize the random number generator
    INITIALIZE_BASE();
    INITIALIZE_BOARD();
    INITIALIZE_PLAYERS();
    int Player1,Player2,max=0;
    int playercount=0;
    int current_player;
    int first_player=0,second_player=0,third_player=0,fourth_player=0;
    int round=1,k=0;

    for (int i=0; i<Players; i++){
        PrintPieces(i);
    }
    printf("\n");
    for (int i=0; i<Players; i++){
        int dicevalue = rolldice();
        if(dicevalue>max){
            max=dicevalue;
            Player1=i;
        }
        printf("%s rolls %d\n",players[i],dicevalue);
        }
    printf("\n%s player has the highest roll and will begin the game.\n",players[Player1]);
    printf("The order of a single round is %s",players[Player1]);
    Player2 = Player1;
    for (int i=0; i<Players-1; i++){
        Player2 = (Player2 + 1) % Players;
        if (i==2){
            printf(" and ");
        }
        else{
            printf(", ");
        }
        printf("%s",players[Player2]);
    }
    printf(".\n");
    printf("\n");
    current_player = Player1;
    round=1;
    while(1){
        printf("\n");
     	if (round == Players+1) {
            round=1;
            summarising_round(Player1);
        }
        int dicevalue = rolldice();
        printf("%s player rolled %d.\n",players[current_player],dicevalue);
        move_piece(current_player,dicevalue);
        if (check_win_condition(current_player)){
            printf("%s has won the game.\n",players[current_player]);
            playercount++;
            // Assign players to their respective winning positions
            switch(playercount){
            case(1):
                first_player=current_player;
            case(2):
                second_player=current_player;
            case(3):
                third_player=current_player;
	    }
	    if(playercount==3){
                for(int i=0; i<Players; i++){
                    if(i!=first_player&&i!=second_player&&i!=third_player){
                        fourth_player=i;
                    }
                }
                printf("WINNING ORDER OF THE PLAYERS: %s, %s, %s and %s.\n",players[first_player],players[second_player],players[third_player],players[fourth_player]);
		summarising_round(Player1);
                break;
            }
        }
        // Handle the case where the player rolls a 6
        if(dicevalue== 6&&PLAYER[current_player].count<3){
            PLAYER[current_player].count++;
            current_player = current_player;
            if(PLAYER[(current_player+1)%Players].count==3){
                PLAYER[(current_player+1)%Players].count = 0;
                current_player = (current_player+1)%Players;
            }
        }
        // Move to the next player if conditions are met
        else if(dicevalue<6 && PLAYER[current_player].count>0&&PLAYER[current_player].num_capture !=1){
            PLAYER[current_player].count = 0;
            current_player=(current_player+1)%Players;
       	    round++;
	}
        else if(PLAYER[current_player].num_capture ==1 ){
            if(dicevalue<6 && PLAYER[current_player].count>0){
                PLAYER[current_player].count = 0;
            }
            PLAYER[current_player].num_capture= 0;
            current_player=current_player;
        }
        else{
            current_player = (current_player + 1) % Players;
	    round++;
        }
	for(int i=0; i<4; i++){
        	if(!check_win_condition(current_player)){
          		 break;
        	}
    		current_player =(current_player + 1)%Players;
    	}	
    }
    return 0;
}


