#ifndef MULTIPLICATION_NODE_H
#define MULTIPLICATION_NODE_H

#include <string>
#include <vector>
#include <memory>

#include "../parent_node.h"

class MultiplicationNode : public Node {

    private:
    
        std::vector<std::unique_ptr<Node>> terms;

    public:

        MultiplicationNode(std::vector<std::unique_ptr<Node>> t) {
            for (auto &term : t) {
                terms.push_back(std::move(term));
            }
        }

        bool get_coefficient_and_variable(float &coefficient , std::string &variable_name);

};

#endif