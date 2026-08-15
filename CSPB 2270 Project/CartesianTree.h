#ifndef CARTESIAN_TREE_H__
#define CARTESIAN_TREE_H__

#include <vector>
#include <string>

using namespace std;

struct cart_node {
    cart_node* left;
    cart_node* right;
    int data;
    int index; //index in original sequence
};

class cart_tree {
private:
    cart_node** root;

    void delete_cart_tree(cart_node* node);
    cart_node* new_node(int data, int index);
    void run_euler_tour(cart_node* node, int depth);
    void build_sparse_table();

    //lowest common ancestor (LCA) vectors
    vector<int> euler_tour;
    vector<int> node_depths;
    vector<int> first_visit;

    //lookup tables for O(1) RMQ
    vector<int> log_table;
    vector<int> power_table;
    vector<vector<int>> sparse_table;

    //printing tree
    int tree_height(cart_node* node);
    int print_node_depth(cart_node* node, int IX, int depth);
    int print_node_data(cart_node* node, int IX);
public:
    cart_tree();
    ~cart_tree();

    //core functions for creating tree, RMQ operation, and printing tree
    void create_cart_tree(const vector<int>& data);
    int RMQ(int left, int right);
    void print_tree();
};

#endif // CARTESIAN_TREE_H__