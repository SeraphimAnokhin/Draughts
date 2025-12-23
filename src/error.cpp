#include "error.h"


Illegal_move::Illegal_move(const Illegal_move &IM) {
    file_from_ = IM.file_from_;
    rank_from_ = IM.rank_from_;
    file_to_ = IM.file_to_;
    rank_to_ = IM.rank_to_;
}

void Illegal_move::what() {
    
}

No_legal_moves::No_legal_moves(const No_legal_moves &NLM)
{
}

void No_legal_moves::what()
{
}
