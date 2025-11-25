#ifndef DUNGEONEDITOR_H
#define DUNGEONEDITOR_H

#include <vector>
#include <memory>
#include <string>

class NPC;
class Observer;

class DungeonEditor {
private:
    std::vector<std::shared_ptr<NPC>> npcs;
    Observer* observer;

public:
    DungeonEditor();
    DungeonEditor(const DungeonEditor& other);
    DungeonEditor& operator=(const DungeonEditor& other);
    ~DungeonEditor();

    void addNPC(const std::string& type, const std::string& name, int x, int y);
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
    void printNPCs() const;
    void startCombat(int range);
    void setObserver(Observer* obs);
};

#endif