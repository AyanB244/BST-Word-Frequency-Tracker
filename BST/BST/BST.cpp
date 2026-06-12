#include <iostream>
#include "BST.h"

//Default constructor; initializes an emplty tree with no root
BST::BST() {
	parent = NULL;
}

//INSERT- Interts a string into the BST
void BST::insert(string string_to_search) {
    if (this->parent == NULL) {
        node* new_node = new node;
        
        new_node->key = string_to_search;
        this->parent = new_node;
        
        cout << string_to_search << " " << 1 << endl;
        return;
    }

    node* found_node = find(string_to_search);
    if (found_node != NULL) {
        found_node->frequency = found_node->frequency + 1;
        
        cout << string_to_search << " " << found_node->frequency << endl;
        return;
    }

    else {
        node* current = this->parent;
        while (current != NULL) {

            if (string_to_search < current->key) {
                if (current->left_child == NULL) {
                    node* new_node = new node;

                    new_node->key = string_to_search;
                    new_node->parent = current;
                    current->left_child = new_node;

                    cout << string_to_search << " " << 1 << endl;
                    return;
                }
                current = current->left_child;
            }

            else {
                if (current->right_child == NULL) {
                    node* new_node = new node;

                    new_node->key = string_to_search;
                    new_node->parent = current;
                    current->right_child = new_node;

                    cout << string_to_search << " " << 1 << endl;
                    return;
                }
                current = current->right_child;
            }
        }
    }
}

// FIND- This is a private function used for other functions (I don't think this is recursion. Because this is a new function, being used in other function to reduce redundancy.)
BST::node* BST::find(string string_to_find) {
    if (this->parent != NULL) {
        node* current = this->parent;
        while (current != NULL) {
            if (string_to_find == current->key) {
                return current;
            }
            else if (string_to_find > current->key) {
                current = current->right_child;
            }
            else if (string_to_find < current->key) {
                current = current->left_child;
            }
            else return NULL;
        }
    }
    return NULL;
}

//REMOVE- deletes a node.
void BST::remove(string string_to_delete) {
    node* found_node = find(string_to_delete);

    if (found_node == NULL)
    {
        cout << string_to_delete << " " << -1 << endl;
        return;
    }

    if (found_node->frequency > 1)
    {
        found_node->frequency--;
        cout << string_to_delete << " " << found_node->frequency << endl;
        return;
    }

    if (found_node->left_child == NULL && found_node->right_child == NULL)
    {
        if (found_node->parent == NULL)
            parent = NULL;
        else if (found_node->parent->left_child == found_node)
            found_node->parent->left_child = NULL;
        else
            found_node->parent->right_child = NULL;

        delete found_node;
        cout << string_to_delete << " " << 0 << endl;
        return;
    }

    if (found_node->left_child == NULL || found_node->right_child == NULL)
    {
        node* child = (found_node->left_child != NULL) ?
            found_node->left_child : found_node->right_child;

        if (found_node->parent == NULL)
            parent = child;
        else if (found_node->parent->left_child == found_node)
            found_node->parent->left_child = child;
        else
            found_node->parent->right_child = child;

        child->parent = found_node->parent;
        delete found_node;
        cout << string_to_delete << " " << 0 << endl;
        return;
    }

    node* successor = found_node->right_child;
    while (successor->left_child != NULL)
        successor = successor->left_child;

    found_node->key = successor->key;  
    found_node->frequency = successor->frequency;   

    if (successor->parent->left_child == successor)
        successor->parent->left_child = successor->right_child;
    else
        successor->parent->right_child = successor->right_child;

    if (successor->right_child != NULL)
        successor->right_child->parent = successor->parent;

    delete successor;
    cout << string_to_delete << " " << 0 << endl;
}

//SEARCH- Looks for the string in the tree
string BST::search(string string_to_find) {
    node* found_node = find(string_to_find);

    if (found_node == NULL)
        return string_to_find + " 0";
    return string_to_find + " " + to_string(found_node->frequency);
}

//MIN- Lists the minimum value in the tree 
string BST::min() {
    if (parent == NULL) 
        return "";
    node* current = this->parent;

    while (current->left_child != NULL)
        current = current->left_child;
    return current->key;
}

//MAX- Lists the maximum value in the tree 
string BST::max() {
    if (parent == NULL) 
        return "";
    node* current = this->parent;

    while (current->right_child != NULL)
        current = current->right_child;
    return current->key;
}

//PREV- Gives the previous string.
string BST::prev(string string_to_find) {
    if (parent != NULL) {
        node* previous = NULL;
        node* current = this->parent;

        while (current != NULL) {
            if (string_to_find == current->key) {
                if (previous == NULL) 
                    return "";

                return previous->key;
            }
            else if (string_to_find > current->key) {
                previous = current;
                current = current->right_child;
            }
            else if (string_to_find < current->key) {
                previous = current;
                current = current->left_child;
            }
        }
        return NULL;
    }
    return "";
}

//NEXT- Gives the next string.
string BST:: next(string string_to_find) {
    node* storage_node = find(string_to_find);

    if (storage_node == NULL) 
        return "";

    if (storage_node->right_child == NULL)
        return "";

    node* current = storage_node->right_child;
        while (current->left_child != NULL)
        current = current->left_child;
    return current->key;
}

//LIST- Lists all the entries in the tree.
void BST::list(node* current, int& count) {
    if (current == NULL) return;
    list(current->left_child, count);
    if (count > 1) cout << ", ";
    cout << "(" << count << ") " << current->key << " " << current->frequency;
    count++;
    list(current->right_child, count);
}
void BST ::list() {
    if (parent == NULL)
    {
        cout << "Set is empty" << endl;
        return;
    }
    cout << "Set contains: ";
    int count = 1;
    list(parent, count);
    cout << endl;
}
//PARENT- Lists the parent of children node.
string BST::get_parent(string string_to_find) {
    node* found_node = find(string_to_find);

    if (found_node == NULL) 
        return "";

    if (found_node->parent == NULL) 
        return "";

    return found_node->parent->key;
}

//CHILD- Lists the child of a node
void BST::child(string string_to_find)
{
    node* found_node = find(string_to_find);

    if (found_node == NULL) 
        return;

    if (found_node->left_child != NULL)
        cout << found_node->left_child->key;
    else
        cout << NULL;
    cout << ", ";

    if (found_node->right_child != NULL)
        cout << found_node->right_child->key;
    else
        cout << NULL;
}

//CLEAR- Clears the entire list.
void BST::clear() {
    clear(parent);
    parent = NULL;
}
void BST::clear(node* current) {
    if (current == NULL) 
        return;

    clear(current->left_child);
    clear(current->right_child);

    delete current;
}

//HELP- Shows all the available option to user.
void BST::help() {
    cout << "insert <string> - inserts a string into the tree" << endl;
    cout << "delete <string> - deletes a string from the tree" << endl;
    cout << "search <string> - searches for a string in the tree" << endl;
    cout << "min - finds the minimum value" << endl;
    cout << "max - finds the maximum value" << endl;
    cout << "next <string> - finds the successor of a string" << endl;
    cout << "prev <string> - finds the predecessor of a string" << endl;
    cout << "list - lists all strings in ascending order" << endl;
    cout << "parent <string> - finds the parent of a string" << endl;
    cout << "child <string> - finds the children of a string" << endl;
    cout << "clear - deletes all nodes in the tree" << endl;
    cout << "help - lists all commands" << endl;
    cout << "quit - exits the program" << endl;
}
