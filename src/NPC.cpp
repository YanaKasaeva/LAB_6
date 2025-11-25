#include "NPC.h"
#include "Visitor.h"

NPC::NPC(const std::string& name, int x, int y) : name(name), x(x), y(y) {}

const std::string& NPC::getName() const {
    return name;
}

int NPC::getX() const {
    return x;
}

int NPC::getY() const {
    return y;
}

Knight::Knight(const std::string& name, int x, int y) : NPC(name, x, y) {}

void Knight::accept(Visitor& visitor) {
    visitor.visit(*this);
}

std::string Knight::getType() const {
    return "Knight";
}

Squirrel::Squirrel(const std::string& name, int x, int y) : NPC(name, x, y) {}

void Squirrel::accept(Visitor& visitor) {
    visitor.visit(*this);
}

std::string Squirrel::getType() const {
    return "Squirrel";
}

Pegasus::Pegasus(const std::string& name, int x, int y) : NPC(name, x, y) {}

void Pegasus::accept(Visitor& visitor) {
    visitor.visit(*this);
}

std::string Pegasus::getType() const {
    return "Pegasus";
}