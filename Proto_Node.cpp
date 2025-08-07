#include "Proto_Node.hpp"

Proto_Node::Proto_Node(int v) {
    value = v;
}

int Proto_Node::get_val() const {
    return value;
}
