#ifndef GAME_H
#define GAME_H

#include "common.h"
#include "players.h"
#include "presenter.h"


class Rule_set {
    bool man_back_take_;
    bool king_long_move_;

public:
    Rule_set(): man_back_take_(true), king_long_move_(true) {}
    Rule_set(bool man_back_take, bool king_long_move): man_back_take_(man_back_take), king_long_move_(king_long_move) {}
    ~Rule_set() {}

    inline bool man_back_take_possible() {return man_back_take_;}
    inline bool king_long_move_possible() {return king_long_move_;}
};


class Move {
    int file_from_, rank_from_, file_to_, rank_to_;
    bool white_;
    bool silent_;
public:
    Move(): file_from_(0), rank_from_(0), file_to_(0), rank_to_(0), white_(true), silent_(true) {}
    Move(int file_from, int rank_from, int file_to, int rank_to, bool white, bool silent): file_from_(file_from), rank_from_(rank_from),
                                                                  file_to_(file_to), rank_to_(rank_to), white_(white), silent_(silent) {}
    Move(const Move &M): file_from_(M.file_from_), rank_from_(M.rank_from_), file_to_(M.file_to_), rank_to_(M.rank_to_),
                                                                                white_(M.white_), silent_(M.silent_) {}
    ~Move() {}

    inline int get_file_from() {return file_from_;}
    inline int get_rank_from() {return rank_from_;}
    inline int get_file_to() {return file_to_;}
    inline int get_rank_to() {return rank_to_;}

    inline void set_file_from(int file_from) {file_from_ = file_from;}
    inline void set_rank_from(int rank_from) {rank_from_ = rank_from;}
    inline void set_file_to(int file_to) {file_to_ = file_to;}
    inline void set_rank_to(int rank_to) {rank_to_ = rank_to;}

    inline bool white_turn() {return white_;}
    inline void set_white_turn(bool white) {white_ = white;}

    inline bool is_silent() {return silent_;}
};


class Game {
public:
    enum Player_type {
        person,
        computer
    };
private:
    Player *white_player, *black_player;
    Player_type wpt, bpt;
    Board *B;
    Rule_set *rs;
    Presenter *P;
    bool white_turn_;
public:
    Game(int argc, char **argv);
    ~Game();

    Board *get_board() {
        return B;
    }
    bool white_turn() {
        return white_turn_;
    }
    Rule_set *get_rs() {
        return rs;
    }

    void turn(Move M);
    int start();
};


#endif