#include "DungeonEditor.h"
#include "NPC.h"
#include "Factory.h"
#include "Visitor.h"
#include "Observer.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <memory>
#include <cmath>

DungeonEditor::DungeonEditor() : observer(nullptr) {}

DungeonEditor::DungeonEditor(const DungeonEditor& other) : observer(nullptr) {
    for (const auto& npc : other.npcs) {
        npcs.push_back(std::shared_ptr<NPC>(NPCFactory::createNPC(
            npc->getType(), npc->getName(), npc->getX(), npc->getY())));
    }
    if (other.observer) {
        observer = new ConsoleObserver();
    }
}

DungeonEditor& DungeonEditor::operator=(const DungeonEditor& other) {
    if (this != &other) {
        if (observer) {
            delete observer;
            observer = nullptr;
        }

        npcs.clear();
        for (const auto& npc : other.npcs) {
            npcs.push_back(std::shared_ptr<NPC>(NPCFactory::createNPC(
                npc->getType(), npc->getName(), npc->getX(), npc->getY())));
        }
        if (other.observer) {
            observer = new ConsoleObserver();
        }
    }
    return *this;
}

DungeonEditor::~DungeonEditor() {
    if (observer) {
        delete observer;
    }
}

void DungeonEditor::addNPC(const std::string& type, const std::string& name, int x, int y) {
    if (x < 0 || x > 500 || y < 0 || y > 500) {
        std::cout << "Error: Coordinates must be between 0 and 500" << std::endl;
        return;
    }

    auto npc = NPCFactory::createNPC(type, name, x, y);
    if (npc) {
        npcs.push_back(npc);
        std::cout << "Added " << type << " '" << name << "' at (" << x << ", " << y << ")" << std::endl;
    } else {
        std::cout << "Error: Unknown NPC type '" << type << "'" << std::endl;
    }
}

void DungeonEditor::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (file.is_open()) {
        for (const auto& npc : npcs) {
            file << npc->getType() << " " << npc->getName() << " "
                 << npc->getX() << " " << npc->getY() << std::endl;
        }
        std::cout << "Saved " << npcs.size() << " NPCs to " << filename << std::endl;
    } else {
        std::cout << "Error: Cannot open file " << filename << std::endl;
    }
}

void DungeonEditor::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (file.is_open()) {
        npcs.clear();
        std::string line;
        int count = 0;
        while (std::getline(file, line)) {
            if (!line.empty()) {
                auto npc = NPCFactory::loadFromString(line);
                if (npc) {
                    npcs.push_back(npc);
                    count++;
                }
            }
        }
        std::cout << "Loaded " << count << " NPCs from " << filename << std::endl;
    } else {
        std::cout << "Error: Cannot open file " << filename << std::endl;
    }
}

void DungeonEditor::printNPCs() const {
    if (npcs.empty()) {
        std::cout << "No NPCs in dungeon" << std::endl;
        return;
    }

    std::cout << "\n=== NPC List ===" << std::endl;
    for (const auto& npc : npcs) {
        std::cout << "Type: " << npc->getType()
                  << ", Name: " << npc->getName()
                  << ", Position: (" << npc->getX() << ", " << npc->getY() << ")" << std::endl;
    }
    std::cout << "Total: " << npcs.size() << " NPCs" << std::endl;
}

void DungeonEditor::startCombat(int range) {
    if (npcs.empty()) {
        std::cout << "No NPCs to fight!" << std::endl;
        return;
    }

    std::cout << "\n=== COMBAT STARTED (Range: " << range << ") ===" << std::endl;

    std::vector<bool> killed(npcs.size(), false);
    bool anyKills = false;

    for (size_t i = 0; i < npcs.size(); ++i) {
        if (killed[i]) continue;

        for (size_t j = 0; j < npcs.size(); ++j) {
            if (i == j || killed[j]) continue;

            double distance = std::sqrt(std::pow(npcs[i]->getX() - npcs[j]->getX(), 2) +
                                      std::pow(npcs[i]->getY() - npcs[j]->getY(), 2));

            if (distance <= range) {
                FightVisitor visitor(npcs[j].get(), observer, range);
                npcs[i]->accept(visitor);

                std::string type1 = npcs[i]->getType();
                std::string type2 = npcs[j]->getType();

                if (type1 == "Knight" && type2 == "Squirrel") {
                    killed[j] = true;
                    anyKills = true;
                }
                else if (type1 == "Squirrel" && type2 == "Pegasus") {
                    killed[j] = true;
                    anyKills = true;
                }
            }
        }
    }

    if (!anyKills) {
        std::cout << "No fights occurred - no NPCs in range or no compatible types!" << std::endl;
    }

    std::vector<std::shared_ptr<NPC>> survivors;
    for (size_t i = 0; i < npcs.size(); ++i) {
        if (!killed[i]) {
            survivors.push_back(npcs[i]);
        }
    }

    npcs = survivors;
    
    std::cout << "=== COMBAT FINISHED ===" << std::endl;
    std::cout << "Survivors: " << npcs.size() << std::endl;
}

void DungeonEditor::setObserver(Observer* obs) {
    if (observer) {
        delete observer;
    }
    observer = obs;
}