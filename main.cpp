#include <iostream>

#include "ListManager.h"

int main() {
    ListManager<int> manager;

    try {
        manager.addList();
        manager.addList();

        manager.getList(0).insertAfter(10);
        manager.getList(0).insertAfter(20);
        manager.getList(0).insertBefore(5);

        std::cout << "List 0: "
                  << manager.getList(0) << '\n';

        manager.getList(0).next();

        std::cout << "After next: "
                  << manager.getList(0) << '\n';

        manager.getList(0).removeCurrent();

        std::cout << "After removeCurrent: "
                  << manager.getList(0) << '\n';


        manager.getList(1).insertAfter(100);
        manager.getList(1).insertAfter(200);

        std::cout << "List 1: "
                  << manager.getList(1) << '\n';


        DoublyCircularList<int> copy =
            manager.getList(0);

        std::cout << "Copy: "
                  << copy << '\n';


        DoublyCircularList<int> moved =
            std::move(copy);

        std::cout << "Moved: "
                  << moved << '\n';
    }

    catch (const std::exception& e) {
        std::cerr << "Error: "
                  << e.what() << '\n';
    }


    try {
        DoublyCircularList<int> empty;

        empty.removeCurrent();
    }

    catch (const std::exception& e) {
        std::cerr << "Caught exception: "
                  << e.what() << '\n';
    }

    std::cout << "Program continues.\n";

    return 0;
}
