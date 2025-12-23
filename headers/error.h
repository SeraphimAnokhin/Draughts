#ifndef ERROR_H
#define ERROR_H

#include "common.h"

class Error {
public:
    Error() {}
    Error(const Error &) {}
    virtual ~Error() {}
    virtual void what() = 0;
};


class Illegal_move: public Error {
    int file_from_, rank_from_, file_to_, rank_to_;
public:
    Illegal_move(): file_from_(), rank_from_(), file_to_(), rank_to_() {}
    Illegal_move(int file_from, int rank_from, int file_to, int rank_to): file_from_(file_from), rank_from_(rank_from),
                                                                          file_to_(file_to), rank_to_(rank_to) {}
    Illegal_move(const Illegal_move &IM);
    ~Illegal_move() {}
    virtual void what() override;
};


class No_legal_moves: public Error {
public:
    No_legal_moves() {}
    No_legal_moves(const No_legal_moves &NLM);
    ~No_legal_moves() {}
    virtual void what() override;
};


#endif