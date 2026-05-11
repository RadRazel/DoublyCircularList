#pragma once

#include <deque>
#include <stdexcept>

#include "DoublyCircularList.h"

template<typename T>
class ListManager {
public:
    void addList();

    void removeList(std::size_t index);

    DoublyCircularList<T>& getList(std::size_t index);

    const DoublyCircularList<T>&
    getList(std::size_t index) const;

    std::size_t count() const;

private:
    std::deque<DoublyCircularList<T>> lists;
};

#include "ListManager.hpp"
