#pragma once

template<typename T>
void ListManager<T>::addList() {
    lists.emplace_back();
}

template<typename T>
void ListManager<T>::removeList(std::size_t index) {
    if (index >= lists.size()) {
        throw std::out_of_range("removeList: invalid index");
    }

    lists.erase(lists.begin() + index);
}

template<typename T>
DoublyCircularList<T>&
ListManager<T>::getList(std::size_t index) {
    if (index >= lists.size()) {
        throw std::out_of_range("getList: invalid index");
    }

    return lists[index];
}

template<typename T>
const DoublyCircularList<T>&
ListManager<T>::getList(std::size_t index) const {
    if (index >= lists.size()) {
        throw std::out_of_range("getList: invalid index");
    }

    return lists[index];
}

template<typename T>
std::size_t ListManager<T>::count() const {
    return lists.size();
}
