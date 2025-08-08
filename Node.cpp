#include "Proto_Node.hpp"
#include "Edge.hpp"
#include "Node.hpp"

#include <memory>
#include <vector>

using namespace std;

Node::Node(Proto_Node n) {
    node = n;
}

Proto_Node& Node::get_node() {
    return node;
}

const Proto_Node& Node::get_node() const {
    return node;
}

double Node::get_value() const {
    return node.get_value();
}

vector<shared_ptr<Edge>> Node::get_edges_in() const {
    return edges_in;
}

vector<shared_ptr<Edge>> Node::get_edges_out() const {
    return edges_out;
}

void Node::propagate() {
    double result = 0;
    for (shared_ptr<Edge> e: edges_in) result += (*e).get_weight() * (*(*e).get_from()).get_value();
    node.set_value(result);
}


