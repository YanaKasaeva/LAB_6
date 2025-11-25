#include "Visitor.h"
#include "NPC.h"
#include "Observer.h"
#include <cmath>

FightVisitor::FightVisitor(NPC* other, Observer* observer, int range) 
    : other(other), observer(observer), range(range) {}

void FightVisitor::visit(Knight& knight) {
    if (!other) return;
    
    double distance = std::sqrt(std::pow(knight.getX() - other->getX(), 2) + 
                               std::pow(knight.getY() - other->getY(), 2));
    
    if (distance <= range) {
        if (other->getType() == "Squirrel") {
            if (observer) {
                observer->onFight(knight.getName(), other->getName(), true);
            }
        } else {
            if (observer) {
                observer->onFight(knight.getName(), other->getName(), false);
            }
        }
    }
}

void FightVisitor::visit(Squirrel& squirrel) {
    if (!other) return;
    
    double distance = std::sqrt(std::pow(squirrel.getX() - other->getX(), 2) + 
                               std::pow(squirrel.getY() - other->getY(), 2));
    
    if (distance <= range) {
        if (other->getType() == "Pegasus") {
            if (observer) {
                observer->onFight(squirrel.getName(), other->getName(), true);
            }
        } else {
            if (observer) {
                observer->onFight(squirrel.getName(), other->getName(), false);
            }
        }
    }
}

void FightVisitor::visit(Pegasus& pegasus) {
    if (!other) return;
    
    double distance = std::sqrt(std::pow(pegasus.getX() - other->getX(), 2) + 
                               std::pow(pegasus.getY() - other->getY(), 2));
    
    if (distance <= range) {
        if (observer) {
            observer->onFight(pegasus.getName(), other->getName(), false);
        }
    }
}