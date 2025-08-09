#include "Proto_Node.hpp"
#include "Edge.hpp"
#include "Node.hpp"
#include "Network.hpp"

#include <cmath>
#include <memory>
#include <random>
#include <vector>

using namespace std;

double rand_from_interval(double start, double end) {
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<> dist(start, end);
    return dist(gen);
}

Network::Network(int num_in, int num_out, int num_mid_lay, int num_mid) :
    num_input_nodes(num_in),
    num_output_nodes(num_out),
    num_middle_layers(num_mid_lay),
    num_middle_nodes(num_mid),
    fitness(0)

{
    inputs = vector<shared_ptr<Node>>(num_input_nodes, shared_ptr<Node>());
    middle = vector<vector<shared_ptr<Node>>>(
            num_middle_layers, 
            vector<shared_ptr<Node>>(num_middle_nodes, shared_ptr<Node>())
    );
    outputs = vector<shared_ptr<Node>>(num_output_nodes, shared_ptr<Node>());

    // add edges from input to first middle layer; last middle layer to output layer; and between middle layers
    for (shared_ptr<Node> i: inputs) {
        for (shared_ptr<Node> m: middle[0]) {
            add_edge(*i, *m, sqrt(2.0f / (num_input_nodes + num_middle_nodes)) * rand_from_interval(0.5, 1.5)); 
            // Xavier init + some randomness
        }
    }

    for (shared_ptr<Node> m: middle[num_middle_layers - 1]) {
        for (shared_ptr<Node> o: outputs) {
            add_edge(*m, *o, sqrt(2.0f / (num_middle_nodes + num_output_nodes)) * rand_from_interval(0.5, 1.5));        
        }
    }

    for (int l = 0; l < num_middle_layers - 1; l++) {
        for (shared_ptr<Node> m1: middle[l]) {
            for (shared_ptr<Node> m2: middle[l + 1]) {
                add_edge(*m1, *m2, sqrt(1.0f / num_middle_nodes) * rand_from_interval(0.5, 1.5));
            }
        }
    }
}

vector<shared_ptr<Node>> Network::get_inputs() const {
    return inputs;
}

vector<vector<shared_ptr<Node>>> Network::get_middle() const {
    return middle;
}

vector<shared_ptr<Node>> Network::get_middle_col_index(int i) const {
    return middle[i];
}

vector<shared_ptr<Node>> Network::get_outputs() const {
    return outputs;
}

double Network::get_fitness() const{
    return fitness;
}

void Network::add_edge(Node& from, Node& to, double weight) {
    auto edge = make_shared<Edge>(&(from.get_node()), &(to.get_node()), weight);
    from.get_edges_out().push_back(edge);
    to.get_edges_in().push_back(edge);
}

void Network::propagate() {
    // propagate middle
    for (int l = 0; l < middle.size(); l++ ) {
        for (shared_ptr<Node> m: middle[l]) {
            (*m).propagate();
        }
    }

    // propagate outputs
    for (shared_ptr<Node> o: outputs) {
        (*o).propagate();
    }
}

void Network::set_inputs() {};
void Network::set_fitness() {};
