#include <iostream>
#include "game.h"

Game::Game(int argc, char **argv) {
    white_player = new Person(true);
    black_player = new Computer(false);
    wpt = person;
    bpt = computer;

    B = new Board();
    rs = new Rule_set(true, true);
    P = new Presenter(argc, argv, this);
    white_turn_ = true;

    //std::cout << "e\n";
}

Game::~Game() {
    delete white_player;
    delete black_player;
    delete B;
    delete rs;
    delete P;
}

void Game::turn(Move M) {

    B->move(M, rs);

    if ((white_turn_ && (M.get_rank_to() == 7)) || (!white_turn_ && (M.get_rank_to() == 0))) {
        B->promote(M.get_file_to(), M.get_rank_to());
        P->promote(M);
    }


    //менять очередность только если ход уже окончен (ход был тихим или взятия ТОЙ ЖЕ ФИГУРОЙ невозможны). Иначе запрашивать дальше
    if (M.is_silent() || !B->takes_possible_from(M.get_file_to(), M.get_rank_to(), rs)) {
        white_turn_ = !white_turn_;
        B->delete_taken_pieces();

        if (!B->moves_possible(rs, white_turn_)) {
            // победил не-white_turn_
            P->finish(!white_turn_);
        }
    }
    

    while ((white_turn_ && (wpt == computer)) || (!white_turn_ && (bpt == computer))) {
        if (white_turn_ && (wpt == computer)) {
            M = white_player->make_move(B, rs, P);
        }
        else if (!white_turn_ && (bpt == computer)) {
            M = black_player->make_move(B, rs, P);
        }
        P->move(M);
        B->move(M, rs);
        //P->update_cells();

        if ((white_turn_ && (M.get_rank_to() == 7)) || (!white_turn_ && (M.get_rank_to() == 0))) {
            B->promote(M.get_file_to(), M.get_rank_to());
            P->promote(M);
        }

        if (M.is_silent() || !B->takes_possible_from(M.get_file_to(), M.get_rank_to(), rs)) {
            white_turn_ = !white_turn_;
            B->delete_taken_pieces();

            if (!B->moves_possible(rs, white_turn_)) {
                // победил не-white_turn_
                P->finish(!white_turn_);
            }
        }
    }
    
    
    
}

int Game::start() {
    return P->start();
}
