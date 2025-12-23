#ifndef BOARD_H
#define BOARD_H

#include "common.h"
#include "pieces.h"
#include "game.h"


class Board {
    Piece ***pieces;
public:
    Board();
    ~Board();
    bool move_is_legal(Move M, Rule_set *rs);
    bool take_is_legal(Move M, Rule_set *rs);
    void move(Move M, Rule_set *rs);
    bool is_empty(int i, int j);
    bool moves_possible(Rule_set *rs, bool white);
    bool takes_possible(Rule_set *rs, bool white);
    bool takes_possible_from(int file, int rank, Rule_set *rs);
    void promote(int file, int rank);
    void get_legal_moves(int &moves_num, Move **&moves, Rule_set *rs, bool white);
    void delete_taken_pieces();
    void print();
};

#endif