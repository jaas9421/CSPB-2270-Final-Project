/*references:
https://www.youtube.com/watch?v=sD1IoalFomA
https://www.youtube.com/watch?v=uUatD9AudXo
https://en.wikipedia.org/wiki/Cartesian_tree
*/

#include "CartesianTree.h"

#include <iostream>

cart_tree::cart_tree() {
    root = new cart_node*;
    *root = NULL;
}

cart_tree::~cart_tree() {
    delete_cart_tree(*root);
}

//creates new node with data and index
cart_node* cart_tree::new_node(int data, int index) {
    cart_node* node(new cart_node);
    node->data = data;
    node->index = index;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void cart_tree::delete_cart_tree(cart_node* node) {
    if (node == NULL) {
        return;
    }
    delete_cart_tree(node->left);
    delete_cart_tree(node->right);
    delete node;
}

void cart_tree::create_cart_tree(const vector<int>& data) {
    delete_cart_tree(*root);
    *root = NULL;

    //checks for empty tree
    if (data.size() < 1) {
        return;
    }

    //stack
    vector<cart_node*> s;
    for (int i=0; i<data.size(); i++) {

        //creates node with data and index from data vector
        cart_node* cursor = new_node(data[i], i);
        //creates node that's getting popped from the stack
        cart_node* popped = NULL;

        //if stack is populated and current element is is smaller than minimum, 
        //we need to pop to maintain min-heap property
        while ((s.size() > 0) && (s[s.size()-1]->data > data[i])) {
            popped = s[s.size()-1];
            s.erase(s.begin() + (s.size()-1));
        }

        //if we removed an element, build left subtree with the larger element
        if (popped != NULL) {
            cursor->left = popped;
        }
        
        //if stack has elements, top node is smaller than current node so add to right subtree
        if (s.size() > 0) {
            s[s.size()-1]->right = cursor;
        }
        //add current node to stack for evaluation
        s.push_back(cursor);
    }
    //root should be top of min-heap tree and smallest node value at this point
    if (s.size() > 0) {
        *root = s[0];
    }

    //making sure vectors are empty
    euler_tour.clear();
    node_depths.clear();
    
    //keep track of nodes we haven't logged yet by assiging all to initial values
    first_visit.assign(data.size(), -1);

    //find lowest common ancestors by recording visits
    run_euler_tour(*root, 0);

    //build table to precalculate the query ranges
    build_sparse_table();
}

void cart_tree::run_euler_tour(cart_node* node, int depth) {
    //gut checking for empty nodes
    if (node == NULL) {
        return;
    }

    //if node unvisited (via index value) change value from
    //unvisited (-1) to it's relative position in euler tour
    if (first_visit[node->index] == -1) {
        first_visit[node->index] = euler_tour.size();
    }

    //record node depth and value in vectors
    euler_tour.push_back(node->data);
    node_depths.push_back(depth);

    //running left subtree recursively
    if (node->left != NULL) {
        run_euler_tour(node->left, depth + 1);
        //record current/parent node again for RMQ/depth lookup between two nodes
        euler_tour.push_back(node->data);
        node_depths.push_back(depth);
    }

    //running right subtree recursively
    if (node->right != NULL) {
        run_euler_tour(node->right, depth + 1);
        //record current/parent node again for RMQ/depth lookup between two nodes
        euler_tour.push_back(node->data);
        node_depths.push_back(depth);
    }
}

void cart_tree::build_sparse_table() {
    //length of full euler tour
    int size = node_depths.size();
    if (size < 1) {
        return;
    }

    log_table.assign(size+1, 0);

    //adding log values with the equivalent of floor of log2(i)
    //to find largest power of 2 (p) for range lookup
    for (int i=2; i<=size; i++) {
        log_table[i] = log_table[i/2] + 1;
    }
    
    //maximum p for table
    int max_log = log_table[size] + 1;

    //vector for powers of 2 (2^j)
    power_table.assign(max_log+1, 1);
    for (int j=1; j<=max_log; j++) {
        power_table[j] = power_table[j-1] * 2;
    }

    //initializing sparse table matrix: euler tour (rows) & powers (columns)
    sparse_table.assign(size, vector<int>(max_log, 0));

    //changing first column values to index value base cases
    for (int k=0; k<size; k++) {
        sparse_table[k][0] = k;
    }

    //loop through columns and rows to complete sparse table
    for (int power=1; power_table[power] <= size; power++) {
        for (int row_start=0; row_start + power_table[power] - 1 < size; row_start++) {
            //getting minimum index for left and right halves
            int min_IX_left = sparse_table[row_start][power-1];
            int min_IX_right = sparse_table[row_start + power_table[power-1]][power-1];

            //if left half index-depth is smaller, that's the least common ancestor index
            if (node_depths[min_IX_left] < node_depths[min_IX_right]) {
                sparse_table[row_start][power] = min_IX_left;
            }
            //else, it's the right half index
            else {
                sparse_table[row_start][power] = min_IX_right;
            }
        }
    }
}

int cart_tree::RMQ(int left, int right) {
    //gut check for empty root or incorrect search params
    if ((*root == NULL) || (left > right)) {
        return -1;
    }

    //left and right search indices for first euler tour positions
    int left_visit = first_visit[left];
    int right_visit = first_visit[right];

    //swap visits if left ended being visited for the first time after right
    if (left_visit > right_visit) {
        int temporary_visit = left_visit;
        left_visit = right_visit;
        right_visit = temporary_visit;
    }

    //width of steps between left and right
    int width = right_visit - left_visit + 1;

    //get largest power of two that fits in width from pre-constructed table
    int power = log_table[width];

    //getting minimum depth index for left and right
    int min_IX_left_depth = sparse_table[left_visit][power];
    int min_IX_right_depth = sparse_table[right_visit - power_table[power] + 1][power];

    //return minimum lowest common ancestor from euler tour vector
    //based on smallest depth value
    if (node_depths[min_IX_left_depth] < node_depths[min_IX_right_depth]) {
        return euler_tour[min_IX_left_depth];
    }
    else {
        return euler_tour[min_IX_right_depth];
    }
}

int cart_tree::tree_height(cart_node* node) {
    if (node == NULL) {
        return 0;
    }

    //go recursively through tree, left>right and return largest height
    int left_height = tree_height(node->left);
    int right_height = tree_height(node->right);
    if (left_height > right_height) {
        return 1 + left_height;
    }
    else {
        return 1 + right_height;
    }
}

int cart_tree::print_node_depth(cart_node* node, int IX, int depth) {
    if (node == NULL) {
        return -1;
    }
    
    //return matching node-index depth or go recursively through tree based on target index
    if (node->index == IX) {
        return depth;
    }
    if (IX < node->index) {
        return print_node_depth(node->left, IX, depth + 1);
    }
    else {
        return print_node_depth(node->right, IX, depth + 1);
    }
}

int cart_tree::print_node_data(cart_node* node, int IX) {
    if (node == NULL) {
        return -1;
    }
    
    //return matching node-index data or go recursively through tree based on target index
    if (node->index == IX) {
        return node->data;
    }
    if (IX < node->index) {
        return print_node_data(node->left, IX);
    }
    return print_node_data(node->right, IX);
}

void cart_tree::print_tree() {
    if (*root == NULL) {
        cout << "Empty tree..." << endl;
        return;
    }

    //get tree height
    int height = tree_height(*root);
    
    //get tree width by finding rightmost child node for printing
    cart_node* cursor = *root;
    while (cursor->right != NULL) {
        cursor = cursor->right;
    }
    int max_width_IX = cursor->index;

    cout << "----Cartesian Tree Structure--Value(Index)---" << endl;

    //loop through rows and columns to print tree nodes
    for (int row=0; row < height; row++) {
        for (int column=0; column<=max_width_IX; column++) {
            //gets depth/y-coordinate for node with index that macthes current column
            int node_depth = print_node_depth(*root, column, 0);
            //if we match on row also get node data for tree printing
            if (node_depth == row) {
                int node_value = print_node_data(*root, column);
                if (node_value >= 10) {
                    cout << node_value << "(" << column << ") ";
                }
                else {
                    cout << " " << node_value << "(" << column << ") ";
                }
            }
            //otherwise print characters to try and maintain tree format
            else {
                cout << "      ";
            }
        }
        cout << endl << endl;
    }
}