#include "presenter.h"

void Cell::draw(QPainter *painter, int x, int y, int r) {
    if (white_) {
        painter->fillRect(x - r, y - r, x + r, y + r, QBrush{"#ffffff"});
    }
    else {
        painter->fillRect(x - r, y - r, x + r, y + r, QBrush{"#69923e"});
    }

    if ((cnt_ == white_man) || (cnt_ == white_king)) {
        QPainterPath path, path1;
        path.moveTo(x + r, y);
        for (int t = 1; t < 629; t++) {
            path.lineTo(x + int(r * cos(t * 1. / 100)), y + int(r * sin(t * 1. / 100)));
        }
        path.closeSubpath();
        painter->fillPath(path, QBrush{"#fffecc"});
        if (cnt_ == white_king) {
            path1.moveTo(x + 0.5 * r, y + 0.5 * r);
            path1.lineTo(x + 0.7 * r, y - 0.3 * r);
            path1.lineTo(x + 0.3 * r, y + 0.0 * r);
            path1.lineTo(x + 0.0 * r, y - 0.7 * r);
            path1.lineTo(x - 0.3 * r, y + 0.0 * r);
            path1.lineTo(x - 0.7 * r, y - 0.3 * r);
            path1.lineTo(x - 0.5 * r, y + 0.5 * r);

            path1.closeSubpath();
            painter->fillPath(path1, QBrush{"#fff200"});
        }
    }
    else if ((cnt_ == black_man) || (cnt_ == black_king)) {
        QPainterPath path, path1;
        path.moveTo(x + r, y);
        for (int t = 1; t < 629; t++) {
            path.lineTo(x + int(r * cos(t * 1. / 100)), y + int(r * sin(t * 1. / 100)));
        }
        path.closeSubpath();
        painter->fillPath(path, QBrush{"#4a1d00"});
        if (cnt_ == black_king) {
            path1.moveTo(x + 0.5 * r, y + 0.5 * r);
            path1.lineTo(x + 0.7 * r, y - 0.3 * r);
            path1.lineTo(x + 0.3 * r, y + 0.0 * r);
            path1.lineTo(x + 0.0 * r, y - 0.7 * r);
            path1.lineTo(x - 0.3 * r, y + 0.0 * r);
            path1.lineTo(x - 0.7 * r, y - 0.3 * r);
            path1.lineTo(x - 0.5 * r, y + 0.5 * r);

            path1.closeSubpath();
            painter->fillPath(path1, QBrush{"#fff200"});
        }
    }
    


    if (selected_) {
        QPainterPath path;
        path.moveTo(x + 0.3 * r, y);
        for (int t = 1; t < 629; t++) {
            path.lineTo(x + int(0.3 * r * cos(t * 1. / 100)), y + int(0.3 * r * sin(t * 1. / 100)));
        }
        path.closeSubpath();
        painter->fillPath(path, QBrush{"#c7c5c5"});
    }
}


int Presenter::start() {
    w.show();
    return app.exec();
}

Screen::Screen(): QWidget(), selected_cell(nullptr), legal_moves_num_(0), legal_moves_(nullptr) {
    
}

Screen::~Screen() {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            delete cells[i][j];
        }
        delete [] cells[i];
    }
    delete [] cells;

    if (legal_moves_) {
        for (int i = 0; i < legal_moves_num_; i++) {
            delete legal_moves_[i];
        }
        delete [] legal_moves_;
    }

}

void Screen::unselect_cells() {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            set_cell_selected(i, j, false);
        }
    }
}

void Screen::select_cells() {
    // int legal_moves_num = 0, legal_takes_num = 0;

    // int i = selected_cell->get_x();
    // int j = selected_cell->get_y();

    // for (int k = 0; k < 8; k++) {
    //     for (int l = 0; l < 8; l++) {
    //         if (P->get_game()->get_board()->move_is_legal(Move(i, j, k, l, P->get_game()->white_turn(), true), P->get_game()->get_rs())) {
    //             legal_moves_num++;
    //         }
    //         if (P->get_game()->get_board()->take_is_legal(Move(i, j, k, l, P->get_game()->white_turn(), false), P->get_game()->get_rs())) {
    //             legal_takes_num++;
    //         }
    //     }
    // }

    // //std::cout << legal_takes_num << " " << legal_moves_num << "\n";

    // Move legal_moves[legal_moves_num], legal_takes[legal_takes_num];
    // int idx_m = 0, idx_t = 0;

    // for (int k = 0; k < 8; k++) {
    //     for (int l = 0; l < 8; l++) {
    //         if (P->get_game()->get_board()->move_is_legal(Move(i, j, k, l, P->get_game()->white_turn(), true), P->get_game()->get_rs())) {
    //             legal_moves[idx_m] = Move(i, j, k, l, P->get_game()->white_turn(), true);
    //             idx_m++;
    //         }
    //         if (P->get_game()->get_board()->take_is_legal(Move(i, j, k, l, P->get_game()->white_turn(), false), P->get_game()->get_rs())) {
    //             legal_takes[idx_t] = Move(i, j, k, l, P->get_game()->white_turn(), false);
    //             idx_t++;
    //         }
    //     }
    // }

    // if (legal_takes_num) {
    //     for (int i = 0; i < legal_takes_num; i++) {
    //         set_cell_selected(legal_takes[i].get_file_to(), legal_takes[i].get_rank_to(), true);
    //     }
    //     return;
    // }

    // if (legal_moves_num && !P->get_game()->get_board()->takes_possible(P->get_game()->get_rs(), P->get_game()->white_turn())) {
    //     for (int i = 0; i < legal_moves_num; i++) {
    //         set_cell_selected(legal_moves[i].get_file_to(), legal_moves[i].get_rank_to(), true);
    //     }
    // }

    P->get_game()->get_board()->get_legal_moves(legal_moves_num_, legal_moves_, P->get_game()->get_rs(), P->get_game()->white_turn());

    for (int i = 0; i < legal_moves_num_; i++) {
        //std::cout << legal_moves_[i] << "\n";
        if ((legal_moves_[i]->get_file_from() == selected_cell->get_x()) && (legal_moves_[i]->get_rank_from() == selected_cell->get_y())) {
            set_cell_selected(legal_moves_[i]->get_file_to(), legal_moves_[i]->get_rank_to(), true);
        }
    }

}

void Screen::update_cells() {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (P->get_game()->get_board()->is_empty(i, j)) {
                cells[i][j]->set_cnt(Cell::Content::empty);
            }
            
        }
    }
}

void Screen::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    int r = height() / 16;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            cells[i][7 - j]->draw(&painter, 2 * r * i + r, 2 * r * j + r, r);
        }
    }
    painter.fillRect(16 * r, 0, width(), height(), QBrush{"#fff000"});
    painter.fillRect(0, 16 * r, width(), height(), QBrush{"#fff000"});
}

void Screen::mouseReleaseEvent(QMouseEvent *event) {
    int x, y, i, j;
    int r = height() / 16;
    switch (event->button()) {
        case Qt::LeftButton:
            x = event->position().x();
            y = event->position().y();

            if ((x <= r * 16) && (y <= r * 16)) {
                i = x / (2 * r);
                j = 7 - y / (2 * r);
                if (get_cell_selected(i, j) && !((selected_cell->get_x() == i) && (selected_cell->get_y() == j))) {
                    Move M(selected_cell->get_x(), selected_cell->get_y(), i, j, P->get_game()->white_turn(),
                                             !P->get_game()->get_board()->take_is_legal(Move(selected_cell->get_x(),
                                                                                            selected_cell->get_y(), i, j,
                                                                                            P->get_game()->white_turn(), false), P->get_game()->get_rs()));
                    move(M);
                    P->get_game()->turn(M);
                    
                    update_cells();
                    unselect_cells();
                    selected_cell = nullptr;
                }
                else if (selected_cell) {
                    unselect_cells();
                    selected_cell = nullptr;
                    set_cell_selected(i, j, false);
                }
                else {
                    selected_cell = cells[i][j];
                    set_cell_selected(i, j, true);
                    select_cells();
                }
            }
            break;
        
        default:
        
            break;
        
    }
    update();
}

void Screen::move(Move M) {
    //cells[M.get_file_from()][M.get_rank_from()]
    cells[M.get_file_to()][M.get_rank_to()]->set_cnt(cells[M.get_file_from()][M.get_rank_from()]->get_cnt());
    cells[M.get_file_from()][M.get_rank_from()]->set_cnt(Cell::Content::empty);

    if ((M.get_rank_to() == 7) && (cells[M.get_file_to()][M.get_rank_to()]->get_cnt() == Cell::Content::white_man)) {
        cells[M.get_file_to()][M.get_rank_to()]->set_cnt(Cell::Content::white_king);
    }
    else if ((M.get_rank_to() == 0) && (cells[M.get_file_to()][M.get_rank_to()]->get_cnt() == Cell::Content::black_man)) {
        cells[M.get_file_to()][M.get_rank_to()]->set_cnt(Cell::Content::black_king);
    }
}


void Screen::promote(Move M) {
    
}

void Screen::update_legal_moves() {
    P->get_game()->get_board()->get_legal_moves(legal_moves_num_, legal_moves_, P->get_game()->get_rs(), P->get_game()->white_turn());
}

void Presenter::move(Move M) {
    w.move(M);
}

void Presenter::promote(Move M) {
    w.promote(M);
}

void Presenter::finish(bool white_win) {
    
}
