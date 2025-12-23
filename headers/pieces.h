#ifndef PIECES_H
#define PIECES_H

#include <iostream>

#include "common.h"
#include "game.h"
#include "error.h"


class Piece {
protected:
    int file_, rank_;
    bool white_;
    bool taken_;
public:
    Piece(): file_(), rank_(), white_(), taken_() {}
    Piece(int file, int rank, bool white, bool taken=false): file_(file), rank_(rank), white_(white), taken_(taken) {}
    virtual ~Piece() {}
    inline void set_taken(bool taken) {taken_ = taken;}
    inline bool is_taken() const {return taken_;}
    inline bool is_white() const {return white_;}
    
    virtual bool move_is_legal(int file, int rank, Piece ***pieces, Rule_set *rs) const = 0;
    virtual bool take_is_legal(int file, int rank, Piece ***pieces, Rule_set *rs) const = 0;
    virtual void move(int file, int rank, Piece ***pieces, Rule_set *rs) = 0;
    virtual bool moves_possible(Piece ***pieces, Rule_set *rs) const;
    virtual bool takes_possible(Piece ***pieces, Rule_set *rs) const;

    virtual void print() = 0;
};


class Man: public Piece {
public:
    Man(): Piece() {}
    Man(int file, int rank, bool white, bool taken=false): Piece(file, rank, white, taken) {/*std::cout << "mc " << file << " " << rank << "\n";*/}
    ~Man() {}
    virtual bool move_is_legal(int file, int rank, Piece ***pieces, Rule_set *rs) const override;
    virtual bool take_is_legal(int file, int rank, Piece ***pieces, Rule_set *rs) const override;
    virtual void move(int file, int rank, Piece ***pieces, Rule_set *rs) override;

    virtual void print() {
        std::cout << (white_ ? "W" : "B") << "M ";
    }
};


class King: public Piece {
public:
    King(): Piece() {}
    King(int file, int rank, bool white, bool taken=false): Piece(file, rank, white, taken) {}
    ~King() {}
    virtual bool move_is_legal(int file, int rank, Piece ***pieces, Rule_set *rs) const override;
    virtual bool take_is_legal(int file, int rank, Piece ***pieces, Rule_set *rs) const override;
    virtual void move(int file, int rank, Piece ***pieces, Rule_set *rs) override;

    virtual void print() {
        std::cout << (white_ ? "W" : "B") << "K ";
    }
};


#endif