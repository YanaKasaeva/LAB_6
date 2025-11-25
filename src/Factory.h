#ifndef FACTORY_H
#define FACTORY_H

#include <memory>
#include <string>

class NPC;

class NPCFactory {
public:
    static std::shared_ptr<NPC> createNPC(const std::string& type, const std::string& name, int x, int y);
    static std::shared_ptr<NPC> loadFromString(const std::string& data);
};

#endif