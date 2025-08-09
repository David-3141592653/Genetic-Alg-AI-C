#include "Proto_Node.hpp"
#include "Edge.hpp"

Edge::Edge(Proto_Node *f, Proto_Node *t, double w) {
    from = f;
    to = t;
    weight = w;
}

Proto_Node* Edge::get_from() const {
    return from;
}

Proto_Node* Edge::get_to() const {
    return to;
}

double Edge::get_weight() const {
    return weight;
}

void Edge::set_weight(double w) {
    weight = w;
}
