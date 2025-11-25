#include "Factory.h"
#include "NPC.h"
#include <sstream>

std::shared_ptr<NPC> NPCFactory::createNPC(const std::string& type, const std::string& name, int x, int y) {
    if (type == "Knight") {
        return std::make_shared<Knight>(name, x, y);
    } else if (type == "Squirrel") {
        return std::make_shared<Squirrel>(name, x, y);
    } else if (type == "Pegasus") {
        return std::make_shared<Pegasus>(name, x, y);
    }
    return nullptr;
}

std::shared_ptr<NPC> NPCFactory::loadFromString(const std::string& data) {
    std::istringstream iss(data);
    std::string type, name;
    int x, y;
    
    if (iss >> type >> name >> x >> y) {
        return createNPC(type, name, x, y);
    }
    return nullptr;
}