#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <map>

#include "../parent_node.h"
#include "multiplication_node.h"

class SubtractionNode : Node {

    private:

        std::vector<std::unique_ptr<Node>> terms;

    public:

        // Push back all

        SubtractionNode(std::vector<std::unique_ptr<Node>> t) {
            for (auto &term : t) {
                terms.push_back(std::move(term));
            }
        }

        void combine_like_terms() {

            // Make the sum of like terms.
            // E.G: 5 - a - 2a - b - 60
            // This will make -55 -3a -b

            float constant_sum = 0;
            float imaginary_sum = 0;
            std::map<std::string , float> variable_map;
            std::vector<std::unique_ptr<Node>> complex;

            for (auto &term : terms) {
                if (ConstantNode *c = dynamic_cast<ConstantNode*>(term.get())) {
                    constant_sum -= c -> get_value();
                }
                else if (ImaginaryNode *i = dynamic_cast<ImaginaryNode*>(term.get())) {
                    imaginary_sum -= c -> get_value();
                }
                else if (VariableNode *v = dynamic_cast<VariableNode*>(term.get())) {
                    variable_map[v -> get_name()] -= 1.0f;
                }
                else if (MultiplicationNode *m = dynamic_cast<MultiplicationNode*>(term.get())) {
                    float coefficient;
                    std::string variable_name;
                    if (m -> get_coefficient_and_variable(coefficient , variable_name)) {
                        variable_map[variable_name] += coefficient;
                    }
                }
                else {
                    return;
                }
            }

            // Rebuild the terms vector

            terms.clear();
            if (constant_sum != 0) {
                terms.push_back(std::make_unique<ConstantNode>(constant_sum));
            }
            if (imaginary_sum != 0) {
                terms.push_back(std::make_unique<MultiplicationNode>(
                    std::make_unique<ImaginaryNode>(imaginary_sum),
                    std::make_unique<VariableNode>("i") // We can treat i as an algebraic expression
                ));
            }
            for (auto &[var , coeff] : variable_map) {
                if (coeff == 1) {
                    terms.push_back(std::make_unique<ConstantNode>(var));
                }
                else {
                    terms.push_back(std::make_unique<MultiplicationNode>(
                        std::make_unique<ConstantNode>(coeff),
                        std::make_unique<VariableNode>(var)
                    ));
                }
            }

            for (auto &c : complex) {
                terms.push_back(std::move(c));
            }

        }

        std::string to_latex() override {
            std::string result;
            for (size_t i = 0; i < terms.size(); ++i) {
                if (i > 0) {
                    result += " - ";
                }
                result += terms[i] -> to_latex();
            }
            return result;
        }

};