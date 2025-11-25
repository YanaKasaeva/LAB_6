#include <iostream>
#include <limits>
#include "DungeonEditor.h"
#include "Observer.h"

void printMenu() {
    std::cout << "\n=== Balagur Fate 3 - Dungeon Editor ===" << std::endl;
    std::cout << "1. Add NPC" << std::endl;
    std::cout << "2. Print all NPCs" << std::endl;
    std::cout << "3. Save to file" << std::endl;
    std::cout << "4. Load from file" << std::endl;
    std::cout << "5. Start combat" << std::endl;
    std::cout << "6. Clear all NPCs" << std::endl;
    std::cout << "0. Exit" << std::endl;
    std::cout << "Choose option: ";
}

void addNPCInteractive(DungeonEditor& editor) {
    std::string type, name;
    int x, y;

    std::cout << "Enter NPC type (Knight/Squirrel/Pegasus): ";
    std::cin >> type;
    std::cout << "Enter NPC name: ";
    std::cin >> name;
    std::cout << "Enter X coordinate (0-500): ";
    std::cin >> x;
    std::cout << "Enter Y coordinate (0-500): ";
    std::cin >> y;

    editor.addNPC(type, name, x, y);
}

void startCombatInteractive(DungeonEditor& editor) {
    int range;
    std::cout << "Enter combat range: ";
    std::cin >> range;
    editor.startCombat(range);
}

void saveToFileInteractive(DungeonEditor& editor) {
    std::string filename;
    std::cout << "Enter filename: ";
    std::cin >> filename;
    editor.saveToFile(filename);
}

void loadFromFileInteractive(DungeonEditor& editor) {
    std::string filename;
    std::cout << "Enter filename: ";
    std::cin >> filename;
    editor.loadFromFile(filename);
}

void clearNPCs(DungeonEditor& editor) {
    DungeonEditor newEditor;
    newEditor.setObserver(new ConsoleObserver());
    editor = newEditor;
    std::cout << "All NPCs cleared!" << std::endl;
}

int main() {
    DungeonEditor editor;
    editor.setObserver(new ConsoleObserver());

    int choice;
    bool running = true;

    while (running) {
        printMenu();
        std::cin >> choice;

        switch (choice) {
            case 1:
                addNPCInteractive(editor);
                break;
            case 2:
                editor.printNPCs();
                break;
            case 3:
                saveToFileInteractive(editor);
                break;
            case 4:
                loadFromFileInteractive(editor);
                break;
            case 5:
                startCombatInteractive(editor);
                break;
            case 6:
                clearNPCs(editor);
                break;
            case 0:
                running = false;
                break;
            default:
                std::cout << "Invalid option!" << std::endl;
                break;
        }

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }

    return 0;
}
  // mkdir build
  // cd build
  // cmake ..
  // make
// ./main
//./tests