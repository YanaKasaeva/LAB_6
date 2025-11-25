#include <gtest/gtest.h>
#include <fstream>
#include "DungeonEditor.h"
#include "Observer.h"

class DungeonEditorTest : public ::testing::Test {
protected:
    void SetUp() override {
        editor.setObserver(new ConsoleObserver());
    }

    void TearDown() override {
        remove("test_file.txt");
    }

    DungeonEditor editor;
};

TEST_F(DungeonEditorTest, AddNPCValid) {
    editor.addNPC("Knight", "Arthur", 100, 200);
    testing::internal::CaptureStdout();
    editor.printNPCs();
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_TRUE(output.find("Arthur") != std::string::npos);
}

TEST_F(DungeonEditorTest, AddNPCInvalidCoordinates) {
    testing::internal::CaptureStdout();
    editor.addNPC("Knight", "Invalid", -10, 600);
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_TRUE(output.find("Error") != std::string::npos);
}

TEST_F(DungeonEditorTest, AddNPCInvalidType) {
    testing::internal::CaptureStdout();
    editor.addNPC("Dragon", "Invalid", 100, 100);
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_TRUE(output.find("Error") != std::string::npos);
}

TEST_F(DungeonEditorTest, SaveAndLoad) {
    editor.addNPC("Knight", "TestKnight", 111, 222);
    editor.addNPC("Squirrel", "TestSquirrel", 333, 444);

    editor.saveToFile("test_file.txt");

    DungeonEditor editor2;
    editor2.setObserver(new ConsoleObserver());
    editor2.loadFromFile("test_file.txt");

    testing::internal::CaptureStdout();
    editor2.printNPCs();
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_TRUE(output.find("TestKnight") != std::string::npos);
    EXPECT_TRUE(output.find("TestSquirrel") != std::string::npos);
}

TEST_F(DungeonEditorTest, CombatKnightVsSquirrel) {
    editor.addNPC("Knight", "K1", 100, 100);
    editor.addNPC("Squirrel", "S1", 105, 105);

    testing::internal::CaptureStdout();
    editor.startCombat(10);
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(output.find("K1 attacks S1 and kills!") != std::string::npos);
}

TEST_F(DungeonEditorTest, CombatSquirrelVsPegasus) {
    editor.addNPC("Squirrel", "S1", 100, 100);
    editor.addNPC("Pegasus", "P1", 105, 105);

    testing::internal::CaptureStdout();
    editor.startCombat(10);
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(output.find("S1 attacks P1 and kills!") != std::string::npos);
}

TEST_F(DungeonEditorTest, CombatOutOfRange) {
    editor.addNPC("Knight", "K1", 100, 100);
    editor.addNPC("Squirrel", "S1", 200, 200);

    testing::internal::CaptureStdout();
    editor.startCombat(10);
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(output.find("kills") == std::string::npos);
}

TEST_F(DungeonEditorTest, PegasusPeaceful) {
    editor.addNPC("Pegasus", "P1", 100, 100);
    editor.addNPC("Knight", "K1", 105, 105);

    testing::internal::CaptureStdout();
    editor.startCombat(10);
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(output.find("attacks") == std::string::npos ||
                output.find("and kills") == std::string::npos);
}

TEST_F(DungeonEditorTest, EmptyCombat) {
    testing::internal::CaptureStdout();
    editor.startCombat(10);
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(output.find("No NPCs to fight") != std::string::npos);
}