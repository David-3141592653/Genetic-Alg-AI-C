#ifndef PROTO_NODE_H
#define PROTO_NODE_H

class Proto_Node {
    public:
        Proto_Node(double v = 0);
        double get_value() const;

        void new_value(double v);
    private:
        double value;
};

#endif
