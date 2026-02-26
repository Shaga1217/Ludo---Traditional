#ifndef TYPES_H
#define TYPES_H

#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define Players 4
#define Pieces  4
#define Board_size 52
#define Base 0
#define Board 1
#define Homestraight 2
#define Home 3
#define HOMESTRAIGHT 6

// Structure to represent each piece on the board
struct Piece{
    int loc;                //current location(base,board,homestraight and home)
    int position;           //current position
    int approach;           //Approach values for every players
    int homestraight;       //position in homestraight
    int startingpoint;      //startingpoints for players
    int total_dicevalue;    //total values by dice rolls
    int toss;               //direction of movement()
};
//structure to represent the status of each player
struct players{
    int num_inbase;         //number of pieces in base
    int num_inhome;         //number of pieces in home
    int num_inboard;        //number of pieces in board
    int num_capture;        //number of captures made by the player
    int count;              //consective sixes rolled
    int round;              //count the number of players in round
};
struct Piece piece[4][4];   //array to hold pieces information for each player
struct players PLAYER[4];   //array to hold player information

void INITIALIZE_BASE();
void INITIALIZE_BOARD();
void INITIALIZE_PLAYERS();
const char* pieces[Players][Pieces];
const char* players[Players];
void PrintPieces(int playerindex);
int rolldice();
int coin_toss();
void capture_check(int player,int pieceindex);
void move_piece(int player,int dice_value);
int check_win_condition(int player);
void summarising_round(int player);

#endif
