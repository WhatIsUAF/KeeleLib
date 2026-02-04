#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <map>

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

        void multiply_like_terms() {

            // Make the product of like terms.
            // E.G: 5 x a x 4a x 9b
            // This will make 180(a^5)b

            float constant_product = 0;
            std::map<std::string , float> variable_map;

        }

        bool get_coefficient_and_variable(float &coefficient , std::string &variable_name) const {
            for (auto &term : terms) {
                ConstantNode *c = dynamic_cast<ConstantNode*>(term.get());
                VariableNode *v = dynamic_cast<VariableNode*>(term.get());
                if (c && v) {
                    coefficient = c -> get_value();
                    variable_name = v -> get_name();
                    return true;
                }
                else {
                    return false;
                }
            }
        }

};