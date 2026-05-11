#pragma once

#include <stdexcept>
#include <utility>

template<typename T>
DoublyCircularList<T>::Node::Node(const T& value)
    : data(value), next(nullptr), prev(nullptr) {}

template<typename T>
DoublyCircularList<T>::Node::Node(T&& value)
    : data(std::move(value)), next(nullptr), prev(nullptr) {}

template<typename T>
DoublyCircularList<T>::DoublyCircularList()
    : current(nullptr), sz(0) {}

template<typename T>
DoublyCircularList<T>::DoublyCircularList(const DoublyCircularList& other)
    : current(nullptr), sz(0)
{
    copyFrom(other);
}

template<typename T>
DoublyCircularList<T>::DoublyCircularList(
    DoublyCircularList&& other) noexcept
    : current(other.current), sz(other.sz)
{
    other.current = nullptr;
    other.sz = 0;
}

template<typename T>
DoublyCircularList<T>::~DoublyCircularList() {
    clear();
}

template<typename T>
DoublyCircularList<T>&
DoublyCircularList<T>::operator=(const DoublyCircularList& other) {
    if (this != &other) {
        clear();
        copyFrom(other);
    }

    return *this;
}

template<typename T>
DoublyCircularList<T>&
DoublyCircularList<T>::operator=(DoublyCircularList&& other) noexcept {
    if (this != &other) {
        clear();

        current = other.current;
        sz = other.sz;

        other.current = nullptr;
        other.sz = 0;
    }

    return *this;
}


template<typename T>
void DoublyCircularList<T>::clear() {
    while (!empty()) {
        removeCurrent();
    }
}

template<typename T>
void DoublyCircularList<T>::copyFrom(
    const DoublyCircularList& other)
{
    if (other.empty()) {
        return;
    }

    Node* start = other.current;
    Node* ptr = start;

    do {
        insertBefore(ptr->data);
        ptr = ptr->next;
    }
    while (ptr != start);

    current = current->next;
}


template<typename T>
bool DoublyCircularList<T>::empty() const {
    return current == nullptr;
}

template<typename T>
std::size_t DoublyCircularList<T>::size() const {
    return sz;
}


template<typename T>
void DoublyCircularList<T>::insertAfter(const T& value) {
    Node* node = new Node(value);

    if (empty()) {
        node->next = node;
        node->prev = node;

        current = node;
    }
    else {
        node->next = current->next;
        node->prev = current;

        current->next->prev = node;
        current->next = node;
    }

    ++sz;
}

template<typename T>
void DoublyCircularList<T>::insertAfter(T&& value) {
    Node* node = new Node(std::move(value));

    if (empty()) {
        node->next = node;
        node->prev = node;

        current = node;
    }
    else {
        node->next = current->next;
        node->prev = current;

        current->next->prev = node;
        current->next = node;
    }

    ++sz;
}

template<typename T>
void DoublyCircularList<T>::insertBefore(const T& value) {
    insertAfter(value);
    prev();
}

template<typename T>
void DoublyCircularList<T>::insertBefore(T&& value) {
    insertAfter(std::move(value));
    prev();
}


template<typename T>
void DoublyCircularList<T>::removeCurrent() {
    if (empty()) {
        throw std::runtime_error("removeCurrent: list is empty");
    }

    Node* victim = current;

    if (sz == 1) {
        current = nullptr;
    }
    else {
        victim->prev->next = victim->next;
        victim->next->prev = victim->prev;

        current = victim->next;
    }

    delete victim;
    --sz;
}


template<typename T>
void DoublyCircularList<T>::next() {
    if (empty()) {
        throw std::runtime_error("next: list is empty");
    }

    current = current->next;
}

template<typename T>
void DoublyCircularList<T>::prev() {
    if (empty()) {
        throw std::runtime_error("prev: list is empty");
    }

    current = current->prev;
}


template<typename T>
T* DoublyCircularList<T>::getCurrent() {
    if (empty()) {
        return nullptr;
    }

    return &current->data;
}

template<typename T>
const T* DoublyCircularList<T>::getCurrent() const {
    if (empty()) {
        return nullptr;
    }

    return &current->data;
}


template<typename U>
std::ostream& operator<<(std::ostream& os,
                         const DoublyCircularList<U>& list)
{
    if (list.empty()) {
        os << "[empty]";
        return os;
    }

    typename DoublyCircularList<U>::Node* start = list.current;
    typename DoublyCircularList<U>::Node* ptr = start;

    os << "[ ";

    do {
        if (ptr == list.current) {
            os << "(" << ptr->data << ") ";
        }
        else {
            os << ptr->data << " ";
        }

        ptr = ptr->next;
    }
    while (ptr != start);

    os << "]";

    return os;
}
