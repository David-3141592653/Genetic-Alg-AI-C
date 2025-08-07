#include "Node.hpp"

Node::Node(int v = 0; Node* ptr = nullptr) {
    value = v; pointer = ptr;
}

int Node::get_val() const {
    return value;
}

Node* Node::get_ptr() const {
    return pointer;
}
