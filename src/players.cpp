#include "players.h"


Move Computer::make_move(Board *B, Rule_set *rs, Presenter *P) {
    int legal_moves_num = 0, legal_takes_num = 0;

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            for (int k = 0; k < 8; k++) {
                for (int l = 0; l < 8; l++) {
                    if (B->move_is_legal(Move(i, j, k, l, white_, true), rs)) {
                        legal_moves_num++;
                    }
                    if (B->take_is_legal(Move(i, j, k, l, white_, false), rs)) {
                        legal_takes_num++;
                    }
                }
            }
        }
    }

    Move legal_moves[legal_moves_num], legal_takes[legal_takes_num];
    int idx_m = 0, idx_t = 0;

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            for (int k = 0; k < 8; k++) {
                for (int l = 0; l < 8; l++) {
                    if (B->move_is_legal(Move(i, j, k, l, white_, true), rs)) {
                        legal_moves[idx_m] = Move(i, j, k, l, white_, true);
                        idx_m++;
                    }
                    if (B->take_is_legal(Move(i, j, k, l, white_, false), rs)) {
                        legal_takes[idx_t] = Move(i, j, k, l, white_, false);
                        idx_t++;
                    }
                }
            }
        }
    }

    if (legal_takes_num) {
        return legal_takes[0];
    }

    if (!legal_moves_num) {
        throw No_legal_moves();
    }

    int opt_move = 0;
    if (white_) {
        int min_rank = legal_moves[0].get_rank_from();
        for (int i = 0; i < legal_moves_num; i++) {
            if (legal_moves[i].get_rank_from() < min_rank) {
                min_rank = legal_moves[i].get_rank_from();
                opt_move = i;
            }
        }
    }
    else {
        int max_rank = legal_moves[0].get_rank_from();
        for (int i = 0; i < legal_moves_num; i++) {
            if (legal_moves[i].get_rank_from() > max_rank) {
                max_rank = legal_moves[i].get_rank_from();
                opt_move = i;
            }
        }
    }
    return legal_moves[opt_move];
}


Move Person::make_move(Board *B, Rule_set *rs, Presenter *P) {}
