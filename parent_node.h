#ifndef PARENT_NODE_H
#define PARENT_NODE_H

#include <string>

class Node {

    public:

        virtual ~Node() {};
        virtual std::string to_latex() = 0;

};

class ConstantNode : public Node {

    private:

        float term;

    public:

        ConstantNode(float t) : term(t) {}

        std::string to_latex() override {
            return std::to_string(term);
        }

        float get_value() const {
            return term;
        }

};

class VariableNode : public Node {

    private:

        std::string term;

    public:

        VariableNode(std::string t) : term(t) {}

        std::string to_latex() override {
            return term;
        }

        std::string get_name() const {
            return term;
        }

};

class ImaginaryNode : public Node {

    private:

        float term;

    public:

        ImaginaryNode(float t) : term(t) {}

        std::string to_latex() override {
            return std::to_string(term);
        }

        float get_value() const {
            return term;
        }

};

#endif