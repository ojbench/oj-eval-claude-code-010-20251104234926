#ifndef SJTU_LIST_HPP
#define SJTU_LIST_HPP

#include "exceptions.hpp"
#include "algorithm.hpp"

#include <climits>
#include <cstddef>

namespace sjtu {
/**
 * a data container like std::list
 * allocate random memory addresses for data and they are doubly-linked in a list.
 */
template<typename T>
class list {
protected:
    class node {
    public:
        /**
         * add data members and constructors & destructor
         */
        T *data;
        node *prev;
        node *next;

        node() : data(nullptr), prev(nullptr), next(nullptr) {}

        node(const T &value) : prev(nullptr), next(nullptr) {
            data = new T(value);
        }

        ~node() {
            if (data != nullptr) {
                delete data;
                data = nullptr;
            }
        }
    };

protected:
    /**
     * add data members for linked list as protected members
     */
    node *head;
    node *tail;
    size_t list_size;

    /**
     * insert node cur before node pos
     * return the inserted node cur
     */
    node *insert(node *pos, node *cur) {
        if (pos == nullptr) {
            // Insert at end
            cur->prev = tail;
            cur->next = nullptr;
            if (tail != nullptr) {
                tail->next = cur;
            }
            tail = cur;
            if (head == nullptr) {
                head = cur;
            }
        } else {
            cur->prev = pos->prev;
            cur->next = pos;
            if (pos->prev != nullptr) {
                pos->prev->next = cur;
            } else {
                head = cur;
            }
            pos->prev = cur;
        }
        list_size++;
        return cur;
    }

    /**
     * remove node pos from list (no need to delete the node)
     * return the removed node pos
     */
    node *erase(node *pos) {
        if (pos == nullptr) return nullptr;

        if (pos->prev != nullptr) {
            pos->prev->next = pos->next;
        } else {
            head = pos->next;
        }

        if (pos->next != nullptr) {
            pos->next->prev = pos->prev;
        } else {
            tail = pos->prev;
        }

        list_size--;
        return pos;
    }

public:
    class const_iterator;
    class iterator {
    private:
        /**
         * TODO add data members
         *   just add whatever you want.
         */
        node *current;
        const list *container;

    public:
        iterator(node *n = nullptr, const list *c = nullptr) : current(n), container(c) {}

        /**
         * iter++
         */
        iterator operator++(int) {
            if (current == nullptr) throw invalid_iterator();
            iterator temp = *this;
            current = current->next;
            return temp;
        }

        /**
         * ++iter
         */
        iterator & operator++() {
            if (current == nullptr) throw invalid_iterator();
            current = current->next;
            return *this;
        }

        /**
         * iter--
         */
        iterator operator--(int) {
            iterator temp = *this;
            if (current == nullptr) {
                if (container == nullptr || container->tail == nullptr) throw invalid_iterator();
                current = container->tail;
            } else {
                if (current->prev == nullptr) throw invalid_iterator();
                current = current->prev;
            }
            return temp;
        }

        /**
         * --iter
         */
        iterator & operator--() {
            if (current == nullptr) {
                if (container == nullptr || container->tail == nullptr) throw invalid_iterator();
                current = container->tail;
            } else {
                if (current->prev == nullptr) throw invalid_iterator();
                current = current->prev;
            }
            return *this;
        }

        /**
         * TODO *it
         * remember to throw if iterator is invalid
         */
        T & operator *() const {
            if (current == nullptr || current->data == nullptr) throw invalid_iterator();
            return *(current->data);
        }

        /**
         * TODO it->field
         * remember to throw if iterator is invalid
         */
        T * operator ->() const {
            if (current == nullptr || current->data == nullptr) throw invalid_iterator();
            return current->data;
        }

        /**
         * a operator to check whether two iterators are same (pointing to the same memory).
         */
        bool operator==(const iterator &rhs) const {
            return current == rhs.current;
        }
        bool operator==(const const_iterator &rhs) const {
            return current == rhs.current;
        }

        /**
         * some other operator for iterator.
         */
        bool operator!=(const iterator &rhs) const {
            return current != rhs.current;
        }
        bool operator!=(const const_iterator &rhs) const {
            return current != rhs.current;
        }

        node* get_node() const { return current; }
        const list* get_container() const { return container; }
    };

    /**
     * TODO
     * has same function as iterator, just for a const object.
     * should be able to construct from an iterator.
     */
    class const_iterator {
    private:
        const node *current;
        const list *container;
        friend class iterator;

    public:
        const_iterator(const node *n = nullptr, const list *c = nullptr) : current(n), container(c) {}
        const_iterator(const iterator &other) : current(other.get_node()), container(other.get_container()) {}

        const_iterator operator++(int) {
            if (current == nullptr) throw invalid_iterator();
            const_iterator temp = *this;
            current = current->next;
            return temp;
        }

        const_iterator & operator++() {
            if (current == nullptr) throw invalid_iterator();
            current = current->next;
            return *this;
        }

        const_iterator operator--(int) {
            const_iterator temp = *this;
            if (current == nullptr) {
                if (container == nullptr || container->tail == nullptr) throw invalid_iterator();
                current = container->tail;
            } else {
                if (current->prev == nullptr) throw invalid_iterator();
                current = current->prev;
            }
            return temp;
        }

        const_iterator & operator--() {
            if (current == nullptr) {
                if (container == nullptr || container->tail == nullptr) throw invalid_iterator();
                current = container->tail;
            } else {
                if (current->prev == nullptr) throw invalid_iterator();
                current = current->prev;
            }
            return *this;
        }

        const T & operator *() const {
            if (current == nullptr || current->data == nullptr) throw invalid_iterator();
            return *(current->data);
        }

        const T * operator ->() const {
            if (current == nullptr || current->data == nullptr) throw invalid_iterator();
            return current->data;
        }

        bool operator==(const iterator &rhs) const {
            return current == rhs.get_node();
        }
        bool operator==(const const_iterator &rhs) const {
            return current == rhs.current;
        }

        bool operator!=(const iterator &rhs) const {
            return current != rhs.get_node();
        }
        bool operator!=(const const_iterator &rhs) const {
            return current != rhs.current;
        }
    };

    /**
     * TODO Constructs
     * Atleast two: default constructor, copy constructor
     */
    list() : head(nullptr), tail(nullptr), list_size(0) {}

    list(const list &other) : head(nullptr), tail(nullptr), list_size(0) {
        for (const_iterator it = other.cbegin(); it != other.cend(); ++it) {
            push_back(*it);
        }
    }

    /**
     * TODO Destructor
     */
    virtual ~list() {
        clear();
    }

    /**
     * TODO Assignment operator
     */
    list &operator=(const list &other) {
        if (this == &other) return *this;

        clear();
        for (const_iterator it = other.cbegin(); it != other.cend(); ++it) {
            push_back(*it);
        }
        return *this;
    }

    /**
     * access the first / last element
     * throw container_is_empty when the container is empty.
     */
    const T & front() const {
        if (empty()) throw container_is_empty();
        return *(head->data);
    }

    const T & back() const {
        if (empty()) throw container_is_empty();
        return *(tail->data);
    }

    /**
     * returns an iterator to the beginning.
     */
    iterator begin() {
        return iterator(head, this);
    }

    const_iterator cbegin() const {
        return const_iterator(head, this);
    }

    /**
     * returns an iterator to the end.
     */
    iterator end() {
        return iterator(nullptr, this);
    }

    const_iterator cend() const {
        return const_iterator(nullptr, this);
    }

    /**
     * checks whether the container is empty.
     */
    virtual bool empty() const {
        return list_size == 0;
    }

    /**
     * returns the number of elements
     */
    virtual size_t size() const {
        return list_size;
    }

    /**
     * clears the contents
     */
    virtual void clear() {
        while (!empty()) {
            pop_front();
        }
    }

    /**
     * insert value before pos (pos may be the end() iterator)
     * return an iterator pointing to the inserted value
     * throw if the iterator is invalid
     */
    virtual iterator insert(iterator pos, const T &value) {
        if (pos.get_container() != this) throw invalid_iterator();

        node *new_node = new node(value);
        node *pos_node = pos.get_node();

        insert(pos_node, new_node);
        return iterator(new_node, this);
    }

    /**
     * remove the element at pos (the end() iterator is invalid)
     * returns an iterator pointing to the following element, if pos pointing to the last element, end() will be returned.
     * throw if the container is empty, the iterator is invalid
     */
    virtual iterator erase(iterator pos) {
        if (empty()) throw container_is_empty();
        if (pos == end() || pos.get_container() != this) throw invalid_iterator();

        node *pos_node = pos.get_node();
        if (pos_node == nullptr) throw invalid_iterator();

        node *next_node = pos_node->next;
        erase(pos_node);

        delete pos_node;

        return iterator(next_node, this);
    }

    /**
     * adds an element to the end
     */
    void push_back(const T &value) {
        node *new_node = new node(value);
        insert(nullptr, new_node);
    }

    /**
     * removes the last element
     * throw when the container is empty.
     */
    void pop_back() {
        if (empty()) throw container_is_empty();

        node *to_delete = tail;
        erase(tail);
        delete to_delete;
    }

    /**
     * inserts an element to the beginning.
     */
    void push_front(const T &value) {
        node *new_node = new node(value);
        insert(head, new_node);
    }

    /**
     * removes the first element.
     * throw when the container is empty.
     */
    void pop_front() {
        if (empty()) throw container_is_empty();

        node *to_delete = head;
        erase(head);
        delete to_delete;
    }

    /**
     * sort the values in ascending order with operator< of T
     */
    void sort() {
        if (size() <= 1) return;

        // Convert to array for sorting using placement new
        char *buffer = new char[sizeof(T) * size()];
        T *arr = reinterpret_cast<T*>(buffer);
        size_t i = 0;
        for (iterator it = begin(); it != end(); ++it) {
            new (&arr[i++]) T(*it);
        }

        // Use the provided sort function
        std::function<bool(const T&, const T&)> cmp = [](const T &a, const T &b) { return a < b; };
        sjtu::sort(arr, arr + size(), cmp);

        // Copy back to list and destroy array elements
        i = 0;
        for (iterator it = begin(); it != end(); ++it) {
            *it = arr[i];
            arr[i].~T();
            i++;
        }

        delete[] buffer;
    }

    /**
     * merge two sorted lists into one (both in ascending order)
     * compare with operator< of T
     * container other becomes empty after the operation
     * for equivalent elements in the two lists, the elements from *this shall always precede the elements from other
     * the order of equivalent elements of *this and other does not change.
     * no elements are copied or moved
     */
    void merge(list &other) {
        if (this == &other) return;

        node *this_current = head;
        node *other_current = other.head;

        // Create a new temporary list
        list temp;

        while (this_current != nullptr && other_current != nullptr) {
            if (*(this_current->data) < *(other_current->data)) {
                // Move node from this list
                node *next_this = this_current->next;
                erase(this_current);
                temp.insert(nullptr, this_current);
                this_current = next_this;
            } else {
                // Move node from other list
                node *next_other = other_current->next;
                other.erase(other_current);
                temp.insert(nullptr, other_current);
                other_current = next_other;
            }
        }

        // Add remaining nodes from this list
        while (this_current != nullptr) {
            node *next_this = this_current->next;
            erase(this_current);
            temp.insert(nullptr, this_current);
            this_current = next_this;
        }

        // Add remaining nodes from other list
        while (other_current != nullptr) {
            node *next_other = other_current->next;
            other.erase(other_current);
            temp.insert(nullptr, other_current);
            other_current = next_other;
        }

        // Swap with temp
        std::swap(head, temp.head);
        std::swap(tail, temp.tail);
        std::swap(list_size, temp.list_size);
    }

    /**
     * reverse the order of the elements
     * no elements are copied or moved
     */
    void reverse() {
        if (size() <= 1) return;

        node *current = head;
        while (current != nullptr) {
            std::swap(current->prev, current->next);
            current = current->prev; // Because we swapped, prev is now next
        }

        std::swap(head, tail);
    }

    /**
     * remove all consecutive duplicate elements from the container
     * only the first element in each group of equal elements is left
     * use operator== of T to compare the elements.
     */
    void unique() {
        if (size() <= 1) return;

        iterator it = begin();
        T prev_value = *it;
        ++it;

        while (it != end()) {
            if (*it == prev_value) {
                it = erase(it);
            } else {
                prev_value = *it;
                ++it;
            }
        }
    }
};

}

#endif //SJTU_LIST_HPP