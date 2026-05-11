#pragma once

#include <cstddef>
#include <iostream>

template<typename T>
class DoublyCircularList {
public:
    DoublyCircularList();
    DoublyCircularList(const DoublyCircularList& other);
    DoublyCircularList(DoublyCircularList&& other) noexcept;
    ~DoublyCircularList();

    DoublyCircularList& operator=(const DoublyCircularList& other);
    DoublyCircularList& operator=(DoublyCircularList&& other) noexcept;

    bool empty() const;
    std::size_t size() const;

    void insertAfter(const T& value);
    void insertAfter(T&& value);

    void insertBefore(const T& value);
    void insertBefore(T&& value);

    void removeCurrent();

    void next();
    void prev();

    T* getCurrent();
    const T* getCurrent() const;

    template<typename U>
    friend std::ostream& operator<<(std::ostream& os,
                                    const DoublyCircularList<U>& list);

private:
    struct Node {
        T data;
        Node* next;
        Node* prev;

        Node(const T& value);
        Node(T&& value);
    };

    Node* current;
    std::size_t sz;

    void clear();
    void copyFrom(const DoublyCircularList& other);
};

#include "DoublyCircularList.hpp"
