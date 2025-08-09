#include "Proto_Node.hpp"
#include "Edge.hpp"
#include "Node.hpp"
#include "Network.hpp"
#include "Generation.hpp"

#include <array>
#include <cstdlib>
#include <ctime>
#include <memory>
#include <random>
#include <vector>

using namespace std;

// helper function for random event generation
static bool true_with_prob(double p) {
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<> dist(0.0, 1.0);

    return (dist(gen) <= p);
}

template<typename Net>
Generation<Net>::Generation(int num_in, int num_out, int num_mid_lay, int num_mid, double mp, double ma, int s): 
    mutation_probability(mp),
    mutation_amount(ma),
    size(s) 
{
    networks = vector<shared_ptr<Net>>(size, shared_ptr<Net>(num_in, num_out, num_mid_lay, num_mid));
}

template<typename Net>
Generation<Net>::Generation(vector<shared_ptr<Net>> nets, double mp, double ma): 
    networks(nets), mutation_probability(mp), mutation_amount(ma), size(nets.size()) {}

template<typename Net>
vector<shared_ptr<Net>> Generation<Net>::get_networks() const {
    return networks;
}

template<typename Net>
int Generation<Net>::get_size() const {
    return size;
}

template<typename Net>
double Generation<Net>::get_mutation_probability() const {
    return mutation_probability;
}

template<typename Net>
double Generation<Net>::get_mutation_amount() const {
    return mutation_amount;
}

// here we turn this generation into TNG instead of created a new generation and deleting this one -
// more efficient and equally useful for the purposes of the Genetic Algorithm
template<typename Net>
void Generation<Net>::TNG() {
    shared_ptr<Net> parents[] = max_two_fitness();
    for (int i = 0; i < size; i++) {
        // keep parents as they are - 
        // ensures TNG top two at LEAST as good as current ones 
        if (*networks[i] == *parents[0] || *networks[i] == *parents[1]) continue;

        make_baby(*networks[i], *parents[0], *parents[1]);
    }
    mutation_probability = 1/(1/mutation_probability+1); // 1/n becomes 1/n+1 - inverse proportional relationship
}

template<typename Net>
array<shared_ptr<Net>, 2> Generation<Net>::max_two_fitness() {
    shared_ptr<Net> result[] = {networks[0], networks[1]};
    
    if (*result[1].get_fitness() > *result[0].get_fitness()) {
        result[0] = networks[1];
        result[1] = networks[0];
    }

    for (int i = 2; i < networks.size(); i++) {
        if (*networks[i].get_fitness() > *result[0].get_fitness()) {
            result[1] = result[0];
            result[0] = networks[i];
        } else if (*networks[i].get_fitness() > *result[1].get_fitness()) result[1] = networks[i];
    }

    return result;
}

template<typename Net>
void Generation<Net>::make_baby(Net& baby, Net& mom, Net& pop) {
    // iterate through edges thusly: edges pointing out of input layer, 
    // followed by edges pointing out of each middle layer
    // (note that thanks to shared pointers this updates edge in both from edges_out and to edges_in
    //
    // each edge gets one of the parent's weights and has a random mutation chance
    
    for (int i = 0; i < baby.get_num_input_nodes(); i++) {
        for (int j = 0; j < baby.get_num_middle_nodes(); i++) {
            if (true_with_prob(0.5)) {
               (*(*baby.get_inputs[i]).get_edges_out()[j])
                   .set_weight(
                        (*(*mom.get_inputs[i]).get_edges_out()[j]).get_weight()
                    );
            } else {
                (*(*baby.get_inputs[i]).get_edges_out()[j])
                    .set_weight(
                        (*(*pop.get_inputs[i]).get_edges_out()[j]).get_weight()
                    );
            }

            // mutation?
            if (true_with_prob(this->mutation_probability)) {
                if (true_with_prob(0.5)) {
                    (*(*baby.get_inputs[i]).get_edges_out()[j])
                        .set_weight(
                            (*(*baby.get_inputs[i]).get_edges_out()[j]).get_weight() + this->mutation_amount
                        );
                } else {
                    (*(*baby.get_inputs[i]).get_edges_out()[j])
                        .set_weight(
                            (*(*baby.get_inputs[i]).get_edges_out()[j]).get_weight() - this->mutation_amount
                        );
                }
            }
        }
    }

    // now the same for middle layers up until last layer
    for (int l = 0; l < baby.get_num_middle_layers() - 1; l++) {
        for (int i = 0; i < baby.get_num_middle_nodes(); i++) {
            for (int j = 0; j < baby.get_num_middle_nodes(); i++) {
                if (true_with_prob(0.5)) {
                    (*(*baby.get_middle[l][i]).get_edges_out()[j])
                        .set_weight(
                            (*(*mom.get_middle[l][i]).get_edges_out()[j]).get_weight()
                        );
                } else {
                    (*(*baby.get_middle[l][i]).get_edges_out()[j])
                        .set_weight(
                            (*(*pop.get_middle[l][i]).get_edges_out()[j]).get_weight()
                        );
                }

                // mutation?
                if (true_with_prob(this->mutation_probability)) {
                    if (true_with_prob(0.5)) {
                        (*(*baby.get_middle[l][i]).get_edges_out()[j])
                            .set_weight(
                                (*(*baby.get_middle[l][i]).get_edges_out()[j]).get_weight() + this->mutation_amount
                            );
                    } else {
                        (*(*baby.get_middle[l][i]).get_edges_out()[j])
                            .set_weight(
                                (*(*baby.get_middle[l][i]).get_edges_out()[j]).get_weight() - this->mutation_amount
                            );
                    }
                }
            }
        }
    }

    // finally for last middle layer
    int l = baby.get_num_middle_layers - 1;
    for (int i = 0; i < baby.get_num_middle_nodes(); i++) {
        for (int j = 0; j < baby.get_num_output_nodes(); i++) {
            if (true_with_prob(0.5)) {
                (*(*baby.get_middle[l][i]).get_edges_out()[j])
                    .set_weight(
                        (*(*mom.get_middle[l][i]).get_edges_out()[j]).get_weight() 
                    );
                   
            } else {
                (*(*baby.get_middle[l][i]).get_edges_out()[j])
                    .set_weight(
                        (*(*pop.get_middle[l][i]).get_edges_out()[j]).get_weight() 
                    );
            
            }

            // mutation?
            if (true_with_prob(this->mutation_probability)) {
                if (true_with_prob(0.5)) {
                    (*(*baby.get_middle[l][i]).get_edges_out()[j])
                        .set_weight(
                            (*(*baby.get_middle[l][i]).get_edges_out()[j]).get_weight() + this->mutation_amount
                        );
                } else {
                    (*(*baby.get_middle[l][i]).get_edges_out()[j])
                        .set_weight(
                            (*(*baby.get_middle[l][i]).get_edges_out()[j]).get_weight() - this->mutation_amount
                        );
                }
            }
        }
    }
}

template<typename Net>
void Generation<Net>::evolve(int iterations) {
    for (int i = 0; i < iterations; i++) TNG();
}

// and finally - a genius is born

template<typename Net>
Net Generation<Net>::create_genius(int iterations) {
    evolve(iterations);
    return *(max_two_fitness()[0]);
}

