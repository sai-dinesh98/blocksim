#pragma once
#include <string>
#include <vector>

class Block {
    std::string name_;
    std::string type_;
    std::vector<Block*> inputs_;
    void port_check(std::size_t) const;
    public:
        virtual ~Block() = default;
        Block(const Block&) = delete;
        Block& operator=(const Block&) = delete;
        explicit Block(std::string name, std::string type, std::size_t num_ports) : name_(name), type_(type), inputs_(num_ports, nullptr){}
        void connect(std::size_t port, Block* block);
        double input(std::size_t port) const;
        void describe() const;
        virtual double output() const = 0;
        virtual void compute() {}
        virtual void update(double) {}
        virtual void validate() const;
};