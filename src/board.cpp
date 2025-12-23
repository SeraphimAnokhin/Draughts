#include <iostream>
#include "board.h"

Board::Board() {
    pieces = new Piece ** [8];
    for (int i = 0; i < 8; i++) {
        pieces[i] = new Piece * [8];
        for (int j = 0; j < 7; j++) {
            pieces[i][j] = nullptr;
        }
    }
    for (int i = 0; i < 12; i++) {
        pieces[2 * (i % 4) + ((i / 4) % 2)][i / 4] = new Man(2 * (i % 4) + ((i / 4) % 2), i / 4, true, false);
        pieces[7 - (2 * (i % 4) + ((i / 4) % 2))][7 - i / 4] = new Man(7 - (2 * (i % 4) + ((i / 4) % 2)), 7 - i / 4, false, false);
    }
}

Board::~Board() {
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            if (pieces[i][j]) {
                delete pieces[i][j];
            }
        }
        delete [] pieces[i];
    }
    delete [] pieces;
}

bool Board::move_is_legal(Move M, Rule_set *rs) {
    return pieces[M.get_file_from()][M.get_rank_from()] && 
           (pieces[M.get_file_from()][M.get_rank_from()]->is_white() == M.white_turn()) &&
           pieces[M.get_file_from()][M.get_rank_from()]->move_is_legal(M.get_file_to(), M.get_rank_to(), pieces, rs);
}

bool Board::take_is_legal(Move M, Rule_set *rs) {
    return pieces[M.get_file_from()][M.get_rank_from()] && 
           (pieces[M.get_file_from()][M.get_rank_from()]->is_white() == M.white_turn()) &&
           pieces[M.get_file_from()][M.get_rank_from()]->take_is_legal(M.get_file_to(), M.get_rank_to(), pieces, rs);

}

void Board::move(Move M, Rule_set *rs) {
    if (take_is_legal(M, rs) || move_is_legal(M, rs)) {
        pieces[M.get_file_from()][M.get_rank_from()]->move(M.get_file_to(), M.get_rank_to(), pieces, rs);
    }
    else {
        throw Illegal_move(M.get_file_from(), M.get_rank_from(), M.get_file_to(), M.get_rank_to());
    }
    print();
}

bool Board::is_empty(int i, int j) {
    return !pieces[i][j];
}

bool Board::moves_possible(Rule_set *rs, bool white) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            for (int k = 0; k < 8; k++) {
                for (int l = 0; l < 8; l++) {
                    if (move_is_legal(Move(i, j, k, l, white, true), rs)) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool Board::takes_possible(Rule_set *rs, bool white) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            for (int k = 0; k < 8; k++) {
                for (int l = 0; l < 8; l++) {
                    if (take_is_legal(Move(i, j, k, l, white, false), rs)) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool Board::takes_possible_from(int file, int rank, Rule_set *rs) {
    return pieces[file][rank] && pieces[file][rank]->takes_possible(pieces, rs);
}

void Board::promote(int file, int rank) {
    if (pieces[file][rank]) {
        bool white = pieces[file][rank]->is_white();
        delete pieces[file][rank];
        pieces[file][rank] = new King(file, rank, white, false);
    }
}

void Board::get_legal_moves(int &moves_num, Move **&moves, Rule_set *rs, bool white) {
    bool tp = takes_possible(rs, white);
    //std::cout << tp << "\n";
    
    if (moves) {
        for (int i = 0; i < moves_num; i++) {
            delete moves[i];
        }
        delete [] moves;
    }
    moves_num = 0;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            for (int k = 0; k < 8; k++) {
                for (int l = 0; l < 8; l++) {
                    if ((take_is_legal(Move(i, j, k, l, white, false), rs)) || (!tp && move_is_legal(Move(i, j, k, l, white, true), rs))) {
                        moves_num++;
                    }
                }
            }
        }
    }
    //std::cout << moves_num << "\n";
    int idx = 0;
    moves = new Move* [moves_num];
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            for (int k = 0; k < 8; k++) {
                for (int l = 0; l < 8; l++) {
                    if (take_is_legal(Move(i, j, k, l, white, false), rs)) {
                        moves[idx] = new Move(i, j, k, l, white, false);
                        idx++;
                    }
                    else if (!tp && move_is_legal(Move(i, j, k, l, white, true), rs)) {
                        moves[idx] = new Move(i, j, k, l, white, true);
                        idx++;
                    }
                }
            }
        }
    }
    //std::cout << "a\n";
}

void Board::delete_taken_pieces() {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (pieces[i][j] && pieces[i][j]->is_taken()) {
                delete pieces[i][j];
                pieces[i][j] = nullptr;
            }
        }
    }
}

void Board::print() {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (pieces[i][j])
                pieces[i][j]->print();
            else 
                std::cout << "   ";
            
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}
