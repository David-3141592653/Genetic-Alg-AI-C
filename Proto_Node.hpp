#ifndef PROTO_NODE_H
#define PROTO_NODE_H

#include <vector>

using namespace std;

class Proto_Node {
    public:
        Proto_Node(int v = 0);
        int get_value() const;
    private:
        int value;
};

#endif
