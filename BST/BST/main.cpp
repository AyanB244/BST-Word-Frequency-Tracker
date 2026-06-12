#include <iostream>
#include "BST.h"

// This file accepts user commands in a loop and dispatches them to the BST class.
int main()
{
    BST tree;
    string command;
    string parameter;

    while (true) {
        cin >> command;

        for (int i = 0; i < command.length(); i++)
            command[i] = tolower(command[i]);

        if (command == "quit") {
            tree.clear();
            return 0;
        }

        else if (command == "help") {
            tree.help();
        }

        else if (command == "clear") {
            tree.clear();
        }

        else if (command == "min")
            cout << tree.min() << endl;

        else if (command == "max")
            cout << tree.max() << endl;

        else if (command == "list")
        {
            tree.list();
        }

        else if (command == "insert") {
            cin >> parameter;
            tree.insert(parameter);
        }

        else if (command == "search") {
            cin >> parameter;
            cout << tree.search(parameter) << endl;
        }

        else if (command == "delete")
        {
            cin >> parameter;
            tree.remove(parameter);
        }

        else if (command == "next") {
            cin >> parameter;
            cout << tree.next(parameter) << endl;
        }

        else if (command == "prev") {
            cin >> parameter;
            cout << tree.prev(parameter) << endl;
        }

        else if (command == "parent") {
            cin >> parameter;
            cout << tree.get_parent(parameter) << endl;
        }

        else if (command == "child") {
            cin >> parameter;
            tree.child(parameter);
        }
    }
}