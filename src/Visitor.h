#ifndef VISITOR_H
#define VISITOR_H

class Knight;
class Squirrel;
class Pegasus;
class NPC;
class Observer;

class Visitor {
public:
    virtual ~Visitor() = default;
    virtual void visit(Knight& knight) = 0;
    virtual void visit(Squirrel& squirrel) = 0;
    virtual void visit(Pegasus& pegasus) = 0;
};

class FightVisitor : public Visitor {
private:
    NPC* other;
    Observer* observer;
    int range;

public:
    FightVisitor(NPC* other, Observer* observer, int range);
    void visit(Knight& knight) override;
    void visit(Squirrel& squirrel) override;
    void visit(Pegasus& pegasus) override;
};

#endif