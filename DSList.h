#ifndef DSList_H
#define DSList_H

/**
 * @brief Singly-linked list that uses position
 *
 * Implement all described functions and provide a test program using CATCH2
 *
 * @tparam Object
 */
template <typename Object>
class DSList
{
private:
    /**
     * @brief The nested Node data structure
     *
     * struct is in C++ a class with all public members
     */
    struct Node
    {
        Object data;
        Node *next;

        Node(const Object &d = Object{}, Node *n = nullptr)
            : data{d}, next{n} {};
    };

    Node *head;

public:
    DSList() : head{nullptr} {}

    // Rule-of-3
    DSList(const DSList &rhs) : head{nullptr} { *this = rhs; }

    DSList &operator=(const DSList &rhs)
    {
        if (this != &rhs)
        {
            clear();
            Node *current = rhs.head;
            while (current != nullptr)
            {
                push_back(current->data);
                current = current->next;
            }
        }
        return *this;
    }

    ~DSList()
    {
        clear();
    }

    // size
    int size() const
    {
        int count = 0;
        Node *current = head;
        while (current != nullptr)
        {
            ++count;
            current = current->next;
        }
        return count;
    }

    // is the list empty?
    bool empty() const
    {
        return head == nullptr;
    }

    // clear the whole list
    void clear()
    {
        while (!empty())
        {
            pop_front();
        }
    }

    // find an element with a specific value (and return the position.
    // First element in list is pos 0). Not found returns -1.
    int find(const Object &x) const
    {
        int pos = 0;
        Node *current = head;
        while (current != nullptr && current->data != x)
        {
            current = current->next;
            ++pos;
        }
        if (current == nullptr)
        {
            pos = -1;
        }
        return pos;
    }

    // insert at the beginning of the list (push_front).
    void push_front(const Object &x)
    {
        head = new Node{x, head};
    }

    // insert at the end of the list (push_back).
    void push_back(const Object &x)
    {
        if (empty())
        {
            push_front(x);
        }
        else
        {
            Node *current = head;
            while (current->next != nullptr)
            {
                current = current->next;
            }
            current->next = new Node{x, nullptr};
        }
    }

    // remove the first element (pop_front)
    void pop_front()
    {
        if (!empty())
        {
            Node *oldHead = head;
            head = head->next;
            delete oldHead;
        }
    }

    // remove the last element (pop_back)
    void pop_back()
    {
        if (empty())
        {
            return;
        }
        else if (head->next == nullptr)
        {
            pop_front();
        }
        else
        {
            Node *prev = nullptr;
            Node *current = head;
            while (current->next != nullptr)
            {
                prev = current;
                current = current->next;
            }
            prev->next = nullptr;
            delete current;
        }
    }

    Object &front() const
    {
        if (empty())
            throw std::out_of_range("List is empty.");
        return head->data;
    }

    void delete_first(const Object &x)
    {
        int pos = find(x); // find the position of the element
        if (pos != -1)
        {
            if (pos == 0) // if the element is the first node
            {
                Node *temp = head; // save the pointer to the first node
                head = head->next; // move the head pointer to the second node
                delete temp;       // delete the first node
            }
            else // if the element is not the first node
            {
                Node *prev = head;
                for (int i = 0; i < pos - 1; ++i)
                {
                    prev = prev->next;
                }
                Node *current = prev->next; // pointer to the node to be deleted
                prev->next = current->next; // bypass the node to be deleted
                delete current;             // delete the node
            }
        }
    }
};

#endif
