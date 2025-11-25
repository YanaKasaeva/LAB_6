#ifndef OBSERVER_H
#define OBSERVER_H

#include <string>

class Observer {
public:
    virtual ~Observer() = default;
    virtual void onFight(const std::string& attacker, const std::string& defender, bool defenderDied) = 0;
};

class ConsoleObserver : public Observer {
public:
    void onFight(const std::string& attacker, const std::string& defender, bool defenderDied) override;
};

class FileObserver : public Observer {
private:
    std::string filename;

public:
    FileObserver(const std::string& filename);
    void onFight(const std::string& attacker, const std::string& defender, bool defenderDied) override;
};

#endif