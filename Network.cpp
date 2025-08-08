#include "Proto_Node.hpp"
#include "Edge.hpp"
#include "Node.hpp"
#include "Network.hpp"

#include <vector>

using namespace std;

Network::Network(int num_in, int num_out, int num_mid_lay, int num_mid) :
    num_input_nodes(num_in),
    num_output_nodes(num_out),
    num_middle_layers(num_mid_lay),
    num_middle_nodes(num_mid)

{
    inputs = vector<Node>(num_input_nodes, Node());
    middle = vector<vector<Node>>(num_middle_layers, vector<Node>(num_middle_nodes, Node()));
    outputs = vector<Node>(num_output_nodes, Node());
}

vector<Node> Network::get_inputs() const {
    return inputs;
}

vector<vector<Node>> Network::get_middle() const {
    return middle;
}

vector<Node> Network::get_middle_col_index(int i) const {
    return middle[i];
}

vector<Node> Network::get_outputs() const {
    return outputs;
}

void Network::add_edge(Node& from, Node& to, double weight) {
    Edge edge = Edge(&(from.get_node()), &(to.get_node()), weight);
    from.get_edges_out().push_back(edge);
    to.get_edges_in().push_back(edge);
}

