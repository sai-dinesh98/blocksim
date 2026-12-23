#pragma once
#include <string>
#include <vector>

class Block {
    std::string name_;
    std::string type_;
    std::vector<Block*> inputs_;
    public:
        virtual ~Block() = default;
        Block(const Block&) = delete;
        Block& operator=(const Block&) = delete;
        explicit Block(std::string name, std::string type, int num_ports) : name_(name), type_(type), inputs_(num_ports, nullptr){}
        void connect(int port, Block* block);
        double input(int port) const;
        void describe() const;
        virtual double output() const = 0;
        virtual void step(double) {}
};