# Range Minimum Query Tool with Cartesian Tree
## About the Program
### Project Goal
This project plans to implement range minimum query (RMQ) operations with cartesian tree data structure and implement the lowest common ancestor (LCA) technique to achieve O(1) constant time lookups.
### Cartesian Tree Data Structure
A cartesian tree is a binary tree created from a sequence of numbers. It combines the properties of a binary search tree (BST) and a min-heap. Cartesian trees are structured in such a way that an in-order traversal of the tree returns the original sequence of numbers. The root node of a cartesian tree contains the minimum value in the sequence of numbers and parents of nodes have smaller values than their children. The cartesian tree lends itself to solving range minimum queries by using a sparse table and Euler tour instead of having to search through every value in the requested range.
### Cartesian Tree Invariants
* Binary tree with one node for each number in a given sequence
* The in-order traversal of the tree results in the output of the original sequence of numbers, in its starting order
* The tree maintains the min-heap property
### Cartesian Tree Implementation
The cart_node structure stores pointers to left and right child nodes, data to hold the value stored in the node, and index to store the nodes original index in the original sequence. The create_cart_tree function builds the tree by looping through the user-generated data vector. It utilizes a vector as a stack to hold the current minimum value. Larger values are popped from the stack and added as left child nodes. The previous top of the stack becomes the new node's parent on the right side.
### Euler Tour and Sparse Table Implementation
After the Cartesian Tree is created, the program performs a Euler Tour of the tree. During this traversal, I keep track of the order that nodes are visited, their depth in the tree, and the first time each original index is visited with vectors. These vectors are then used to construct a Sparse Table. The Sparse Table pre-calculates minimum-depth positions over ranges of powers of two. This allows the program to find the Lowest Common Ancestor (LCA) needed for an RMQ without having to traverse the tree for every query.
### Range Minimum Query Implementation
The RMQ function takes two indices representing the range that should be searched. It uses the first Euler Tour visit of each index to find the corresponding section of the Euler Tour. The program then uses the pre-built Sparse Table to find the node with the smallest depth between those two positions. That node represents the Lowest Common Ancestor of the two indices in the Cartesian Tree, which corresponds to the minimum value in the requested range.
## Running the Program
1.	Navigate to the CSPB 2270 Project directory
2.	Run g++ main.cpp CartesianTree.cpp -o main in a terminal
3.	Run ./main
4.	Choose to enter your own sequence of numbers (1), use a pre-defined data set (2), or exit the program (3)
    1. If entering your own numbers:
        1. Enter how many numbers you want to use in your data set
        2. Enter a number for each index at each prompt
    2. After a data set is selected or entered, the cartesian tree is built, the Euler tour is run, and the sparse table is built in the background
5.  Choose to run an RMQ operation (1), print what the cartesian tree for the given data set looks like (2), or exit the program (3)
    1. If doing an RMQ:
       1. Enter a left index for your search
       2. Enter a right index for your search
    2. If printing the tree:
       1. The output displays each node as Value(Index)
## cart_tree Class
### Major Functions:
* create_cart_tree(const vector<int>& data)-Creates the Cartesian Tree from the input sequence data vector. It also clears any existing tree, performs the Euler Tour, and builds the Sparse Table needed for RMQ operations.
* run_euler_tour(cart_node* node, int depth)-Recursively traverses the Cartesian Tree while recording the node values, their depths, and the first time each original index is encountered. This information is used to convert the RMQ problem into an LCA problem.
* build_sparse_table()-Builds the lookup table used for RMQ queries. It pre-calculates minimum-depth positions for ranges based on powers of two so that the program does not need to search through the entire range for every query.
* RMQ(int left, int right)-Performs a Range Minimum Query using the Euler Tour and Sparse Table. It returns the minimum value within the inclusive range of indices provided by the user.
* print_tree()-Prints the Cartesian Tree structure to the console using each node's value and original index.
* delete_cart_tree(cart_node* node)-Recursively deletes all nodes in the tree. This is called when a new tree is created and again in the class destructor so that the dynamically allocated memory is properly cleaned up.