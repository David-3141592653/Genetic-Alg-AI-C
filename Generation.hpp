#ifndef GENERATION_H
#define GENERATION_H

#include "Proto_Node.hpp"
#include "Edge.hpp"
#include "Node.hpp"
#include "Network.hpp"

#include <array>
#include <memory>
#include <vector>

using namespace std;

// template: the Generation can have whatever subtype of Network the user wishes to implement

template<typename Net>

class Generation {
    public:
        Generation(int num_in, int num_out, int num_mid_lay, int num_mid, double mp, double ma, int size = 1000);
        Generation(vector<shared_ptr<Net>> nets, double mut_prob, double mut_amount);
        vector<shared_ptr<Net>> get_networks() const;
        int get_size() const;
        double get_mutation_probability() const;
        double get_mutation_amount() const;

        Generation<Net> TNG(); // The next generation :P
        array<shared_ptr<Net>, 2> max_two_fitness();
        shared_ptr<Net> baby(Net mom, Net pop); 
    private:
        vector<shared_ptr<Net>> networks;
        const int size;
        const double mutation_probability; // should decrease in inverse proportional relatioship
                                           // with successive generations - implemented in cpp file
        const double mutation_amount;
};

#endif

