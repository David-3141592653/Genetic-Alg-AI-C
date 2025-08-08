#include "Proto_Node.hpp"

Proto_Node::Proto_Node(double v) {
    value = v;
}

double Proto_Node::get_value() const {
    return value;
}

void Proto_Node::set_value(double v) {
    value = v;
}


