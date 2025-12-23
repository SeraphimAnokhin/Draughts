#ifndef PRESENTER_H
#define PRESENTER_H

#include <math.h>

#include <QApplication>
#include <QWidget>
#include <QPainter>
#include <QPainterPath>
#include <QMouseEvent>

#include "common.h"
#include "game.h"


class Cell {
public:
    enum Content {
        empty,
        white_man,
        black_man,
        white_king,
        black_king
    };
private:
    const int x_, y_;
    bool selected_;
    const bool white_;
    Content cnt_;
public:
    Cell(): x_(0), y_(0), white_(false), selected_(false), cnt_(white_man) {}
    Cell(int x, int y): x_(x), y_(y), white_((x + y) % 2), selected_(false) {
        if ((y <= 2) && ((x + y + 1) % 2)) {
            cnt_ = white_man;
        }
        else if ((y >= 5) && ((x + y + 1) % 2)) {
            cnt_ = black_man;
        }
        else {
            cnt_ = empty;
        }
    }
    ~Cell() {}
    void set_cnt(Content cnt) {
        cnt_ = cnt;
    }
    Content get_cnt() {
        return cnt_;
    }
    void set_selected(bool selected) {
        selected_ = selected;
    }
    bool get_selected() {
        return selected_;
    }
    int get_x() {
        return x_;
    }
    int get_y() {
        return y_;
    }
    void draw(QPainter *painter, int x, int y, int r);
};


class Screen : public QWidget {
    Cell ***cells;
    Cell *selected_cell;
    int legal_moves_num_;
    Move **legal_moves_;
    Presenter *P;
public:
    Screen();

    void set_cells(Cell ***cells_) {
        cells = cells_;
    }
    void set_presenter(Presenter *P_) {
        P = P_;
    }
    void set_cell_cnt(int i, int j, Cell::Content cnt) {
        cells[i][j]->set_cnt(cnt);
    }
    void set_cell_selected(int i, int j, bool selected) {
        cells[i][j]->set_selected(selected);
    }
    bool get_cell_selected(int i, int j) {
        return cells[i][j]->get_selected();
    }

    void unselect_cells();
    void select_cells();
    void update_cells();


    void paintEvent(QPaintEvent *event);
    void mouseReleaseEvent(QMouseEvent *event);

    void move(Move M);
    void promote(Move M);

    void update_legal_moves();

    ~Screen();
};


class Presenter {
    QApplication app;
    Screen w;
    Game *G;
public:
    Presenter(int argc, char **argv, Game *G_): app(argc, argv), w(), G(G_) {
        
        Cell ***cells = new Cell ** [8];
        for (int i = 0; i < 8; i++) {
            cells[i] = new Cell * [8];
            for (int j = 0; j < 8; j++) {
                cells[i][j] = new Cell(i, j);
            }
        }

        w.set_cells(cells);
        w.set_presenter(this);
    }
    ~Presenter() {}

    Game *get_game() {
        return G;
    }

    int start();
    void update_cells() {
        w.update_cells();
    }

    void move(Move M);
    void promote(Move M);

    void finish(bool white_win);
};



#endif