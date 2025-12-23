#include "pieces.h"
#include <cmath>


bool Piece::moves_possible(Piece ***pieces, Rule_set *rs) const {
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            if (move_is_legal(i, j, pieces, rs)) {
                return true;
            }
        }
    }
    return false;
}

bool Piece::takes_possible(Piece ***pieces, Rule_set *rs) const {
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            if (take_is_legal(i, j, pieces, rs)) {
                return true;
            }
        }
    }
    return false;
}


bool Man::move_is_legal(int file, int rank, Piece ***pieces, Rule_set *rs) const {
    if ((file < 0) || (file > 7) || (rank < 0) || (rank > 7)) {
        return false;
    }
    if ((abs(file - file_) == 1) && (pieces[file][rank] == nullptr)) {
        return (white_ && (rank - rank_ == 1)) || (!white_ && (rank - rank_ == -1));
    }
    return false;
}

bool Man::take_is_legal(int file, int rank, Piece ***pieces, Rule_set *rs) const {
    if ((file < 0) || (file > 7) || (rank < 0) || (rank > 7)) {
        return false;
    }
    if ((abs(file - file_) == 2) && (pieces[file][rank] == nullptr) && (pieces[(file + file_) / 2][(rank + rank_) / 2] != nullptr)
                                                        && (pieces[(file + file_) / 2][(rank + rank_) / 2]->is_white() != white_)
                                                        && !pieces[(file + file_) / 2][(rank + rank_) / 2]->is_taken()) {
        return (white_ && (rank - rank_ == 2)) || (!white_ && (rank - rank_ == -2)) ||
                (rs->man_back_take_possible() && (abs(rank - rank_) == 2));
    }
    return false;
}

void Man::move(int file, int rank, Piece ***pieces, Rule_set *rs) {
    if (take_is_legal(file, rank, pieces, rs)) {
        pieces[file_][rank_] = nullptr;
        pieces[file][rank] = this;
        pieces[(file + file_) / 2][(rank + rank_) / 2]->set_taken(true);
        //std::cout << file << " " << file_ << " " << (file + file_) / 2 << "\n";
        //std::cout << rank << " " << rank_ << " " << (rank + rank_) / 2 << "\n";
        file_ = file;
        rank_ = rank;
    }
    else if (move_is_legal(file, rank, pieces, rs)) {
        pieces[file_][rank_] = nullptr;
        file_ = file;
        rank_ = rank;
        pieces[file][rank] = this;
    }
    else {
        throw Illegal_move(file, rank, file_, rank_);
    }
}


bool King::move_is_legal(int file, int rank, Piece ***pieces, Rule_set *rs) const {
    if ((file < 0) || (file > 7) || (rank < 0) || (rank > 7)) {
        return false;
    }
    if ((abs(file - file_) != abs(rank - rank_)) || (pieces[file][rank])) {
        return false;
    }
    int d = abs(file - file_);
    if (!rs->king_long_move_possible() && (d > 1)) {
        return false;
    }
    if (file > file_) {
        if (rank > rank_) {
            for (int i = 1; i < d; i++) {
                if (pieces[file_ + i][rank_ + i]) {
                    return false;
                }
            }
        }
        else {
            for (int i = 1; i < d; i++) {
                if (pieces[file_ + i][rank_ - i]) {
                    return false;
                }
            }
        }
    }
    else {
        if (rank > rank_) {
            for (int i = 1; i < d; i++) {
                if (pieces[file_ - i][rank_ + i]) {
                    return false;
                }
            }
        }
        else {
            for (int i = 1; i < d; i++) {
                if (pieces[file_ - i][rank_ - i]) {
                    return false;
                }
            }
        }
    }
    return true;
}

bool King::take_is_legal(int file, int rank, Piece ***pieces, Rule_set *rs) const {
    if ((file < 0) || (file > 7) || (rank < 0) || (rank > 7)) {
        return false;
    }
    if ((abs(file - file_) != abs(rank - rank_)) || (pieces[file][rank])) {
        return false;
    }
    int d = abs(file - file_);
    if ((d < 2) || (!rs->king_long_move_possible() && (d > 2))) {
        return false;
    }
    int k = 0;
    if (file > file_) {
        if (rank > rank_) {
            for (int i = 1; i < d; i++) {
                if (pieces[file_ + i][rank_ + i]) {
                    if ((pieces[file_ + i][rank_ + i]->is_white() != white_) && (!pieces[file_ + i][rank_ + i]->is_taken())) {
                        k++;
                    }
                    else {
                        return false;
                    }
                }
            }
        }
        else {
            for (int i = 1; i < d; i++) {
                if (pieces[file_ + i][rank_ - i]) {
                    if ((pieces[file_ + i][rank_ - i]->is_white() != white_) && (!pieces[file_ + i][rank_ - i]->is_taken())) {
                        k++;
                    }
                    else {
                        return false;
                    }
                }
            }
        }
    }
    else {
        if (rank > rank_) {
            for (int i = 1; i < d; i++) {
                if (pieces[file_ - i][rank_ + i]) {
                    if ((pieces[file_ - i][rank_ + i]->is_white() != white_) && (!pieces[file_ - i][rank_ + i]->is_taken())) {
                        k++;
                    }
                    else {
                        return false;
                    }
                }
            }
        }
        else {
            for (int i = 1; i < d; i++) {
                if (pieces[file_ - i][rank_ - i]) {
                    if ((pieces[file_ - i][rank_ - i]->is_white() != white_) && (!pieces[file_ - i][rank_ - i]->is_taken())) {
                        k++;
                    }
                    else {
                        return false;
                    }
                }
            }
        }
    }
    if (k == 1) {
        return true;
    }
    return false;
}

void King::move(int file, int rank, Piece ***pieces, Rule_set *rs) {
    if (take_is_legal(file, rank, pieces, rs)) {
        pieces[file_][rank_] = nullptr;
        pieces[file][rank] = this;
        

        int d = abs(file - file_);
        if (file > file_) {
            if (rank > rank_) {
                for (int i = 1; i < d; i++) {
                    if (pieces[file_ + i][rank_ + i]) {
                        pieces[file_ + i][rank_ + i]->set_taken(true);
                    }
                }
            }
            else {
                for (int i = 1; i < d; i++) {
                    if (pieces[file_ + i][rank_ - i]) {
                        pieces[file_ + i][rank_ - i]->set_taken(true);
                    }
                }
            }
        }
        else {
            if (rank > rank_) {
                for (int i = 1; i < d; i++) {
                    if (pieces[file_ - i][rank_ + i]) {
                        pieces[file_ - i][rank_ + i]->set_taken(true);
                    }
                }
            }
            else {
                for (int i = 1; i < d; i++) {
                    if (pieces[file_ - i][rank_ - i]) {
                        pieces[file_ - i][rank_ - i]->set_taken(true);
                    }
                }
            }
        }

        file_ = file;
        rank_ = rank;

    }
    else if (move_is_legal(file, rank, pieces, rs)) {
        pieces[file_][rank_] = nullptr;
        file_ = file;
        rank_ = rank;
        pieces[file][rank] = this;
    }
    else {
        throw Illegal_move(file, rank, file_, rank_);
    }
}