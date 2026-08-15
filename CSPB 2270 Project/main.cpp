#include "CartesianTree.h"
#include <iostream>
#include <vector>

using namespace std;

vector<int> user_data() {
    int size;
    cout << "Size of data set? ";
    while (!(cin >> size) || (size<=0)) {
        cout << "Must be a positive integer: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }
    string list = "(";
    vector<int> values(size);
    cout << "Enter " << size << " integers" << endl;
    for (int i=0; i<size; i++) {
        cout << "Index value: [" << i << "]= ";
        while (!(cin >> values[i])) {
            cout << "Must be a positive integer: ";
            cin.clear();
            cin.ignore(10000, '\n');
        }
        if (i < size - 1) {
            list = list + to_string(values[i]) + ", ";
        }
        if (i == size - 1) {
            list = list + to_string(values[i]) + ")";
        }
    }
    cout << list << endl;
    return values;
}

int main() {
    cart_tree tree;
    vector<int> current_data;
    vector<int> default_data = {9, 3, 7, 1, 8, 12, 10, 20, 15, 2};

    cout << "===========================================" << endl;;
    cout << "   Cartesian Tree - Range Minimum Query   " << endl;
    cout << "===========================================" << endl;

    cout << "Choose a menu option by entering a number:" << endl;
    cout << "1. Enter your own numbers" << endl;
    cout << "2. Use a pre-defined dataset (9, 3, 7, 1, 8, 12, 10, 20, 15, 2)" << endl;
    cout << "3. Exit" << endl;

    int choice;
    while (!(cin >> choice) || ((choice != 1) && (choice != 2) && (choice != 3))) {
        cout << "Invalid choice. Please try again: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }

    if (choice == 3) {
        cout << "Exiting..." << endl;
        return 0;
    }
    if (choice == 1) {
        current_data = user_data();
    }
    else {
        current_data = default_data;
    }

    tree.create_cart_tree(current_data);


    bool menu_running = true;
    int max_IX = current_data.size() - 1;


    while (menu_running) {
        cout << "===========================================" << endl;
        cout << "          Cartesian Tree Options          " << endl;
        cout << "===========================================" << endl;

        cout << "Choose a menu option by entering a number:" << endl;
        cout << "1. Run a Range Minimum Query (RMQ)" << endl;
        cout << "2. Print Cartesian Tree (works better for smaller trees)" << endl;
        cout << "3. Exit" << endl;

        int menu_choice;
        while (!(cin >> menu_choice) || ((menu_choice != 1) && (menu_choice != 2) && (menu_choice != 3))) {
            cout << "Invalid choice. Please enter 1, 2, or 3: ";
            cin.clear();
            cin.ignore(10000, '\n');
        }

        if (menu_choice == 1) {
            int left;
            int right;

            cout << "Enter left index for search: ";
            while (!(cin >> left) || (left < 0) || (left > max_IX)) {
                cout << "Invalid entry. Must be between 0 and " << max_IX << ". Please try again: ";
                cin.clear();
                cin.ignore(10000, '\n');
            }

            cout << "Enter right index for search: ";
            while (!(cin >> right) || (right < left) || (right > max_IX)) {
                cout << "Invalid entry. Must be between 0 and " << max_IX << ". Please try again: ";
                cin.clear();
                cin.ignore(10000, '\n');
            }

            int min_value = tree.RMQ(left, right);
            cout << "The minimum value in range [" << left << "," << right << "] is " << min_value << endl;
        }

        else if (menu_choice == 2) {
            tree.print_tree();
        }

        else if (menu_choice == 3) {
            menu_running =  false;
        }
    }
    cout << "Exiting..." << endl;
    return 0;
}