#ifndef NPC_H
#define NPC_H

#include <string>
#include <memory>

class Visitor;

class NPC {
protected:
    std::string name;
    int x;
    int y;

public:
    NPC(const std::string& name, int x, int y);
    virtual ~NPC() = default;

    const std::string& getName() const;
    int getX() const;
    int getY() const;

    virtual void accept(Visitor& visitor) = 0;
    virtual std::string getType() const = 0;
};

class Knight : public NPC {
public:
    Knight(const std::string& name, int x, int y);
    void accept(Visitor& visitor) override;
    std::string getType() const override;
};

class Squirrel : public NPC {
public:
    Squirrel(const std::string& name, int x, int y);
    void accept(Visitor& visitor) override;
    std::string getType() const override;
};

class Pegasus : public NPC {
public:
    Pegasus(const std::string& name, int x, int y);
    void accept(Visitor& visitor) override;
    std::string getType() const override;
};

#endif