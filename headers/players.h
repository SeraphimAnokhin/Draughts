#ifndef PLAYERS_H
#define PLAYERS_H

#include "common.h"
#include "game.h"
#include "board.h"
#include "error.h"


class Player {
protected:
    bool white_;
public:
    Player() {}
    Player(bool white): white_(white) {}
    virtual ~Player() {}
    virtual Move make_move(Board *B, Rule_set *rs, Presenter *P) = 0;
};

class Computer: public Player {
public:
    Computer() {}
    Computer(bool white): Player(white) {}
    ~Computer() {}

    virtual Move make_move(Board *B, Rule_set *rs, Presenter *P) override;
};



/*

Стратегия компьютера основывается на следующих принципах.

0. Если есть возможность бить, то это нужно делать.
    При этом выбор взятия можно осуществлять случайно, а можно так, чтобы цепочка была наиболее длинной.
    В противном случае -- переход к следующему пункту.
1. Ходить под бой не следует. Если есть ходы, не ведущие под бой, то далее рассматриваются только они. Иначе -- все возможные.
2. Ходить следует самыми задними шашками, какими это возможно.
3. Если таковых несколько, то ходить следует теми из них, что находятся ближе к центру.

Пока реализованы 0 и 2.

*/


class Person: public Player {
public:
    Person() {}
    Person(bool white): Player(white) {}
    ~Person() {}

    virtual Move make_move(Board *B, Rule_set *rs, Presenter *P) override;
};


#endif