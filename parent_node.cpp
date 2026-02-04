#include <iostream>
#include <string>

class Node {

    // This will be our base Node class from which all classes will be derived.

    public:

        virtual ~Node() {};
        virtual std::string to_latex() = 0;

};

class ConstantNode : public Node {

    // This node will be a constructor for all numeric terms.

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

class ImaginaryNode : public Node {

    // This node will be a constructor for the complex part of an imaginary number.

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

class VariableNode : public Node {

    // This node will be a constructor for all algebraic terms.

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