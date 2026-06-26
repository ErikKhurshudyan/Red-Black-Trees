#ifndef __SET_HPP__
#define __SET_HPP__

#include <cstddef>
#include <utility>
#include <iostream>
#include <queue>
#include <stack>
#include <algorithm>

enum Color
{
    BLACK,
    RED
};

template <typename Data>
class Set
{
public:
    typedef Data value_type;
    typedef Data key_type;
    typedef Data& reference;
    typedef const Data& const_reference;
    typedef Data* pointer;
    typedef const Data* const_pointer;
    typedef std::ptrdiff_t difference_type;
    typedef std::size_t size_type;  


    struct Node { /// done
        Node(const Data& data1 = Data(),
                Node* parent1 = NULL,
                Node* left1   = NULL,
                Node* right1  = NULL,
                bool  color    = BLACK) 
            : data(data1) , parent(parent1), left(left1), right(right1), color(color) {}
        Data data;
        Node* parent;
        Node* left;
        Node* right;
        bool color;
    };
    
    class const_iterator { /// done
        friend class Set<Data>;
    private:
        static Node* minNode(Node* p); /// done
        static Node* maxNode(Node* p); /// done
    public:
        const_iterator(); /// done
        const_iterator(const const_iterator& rhv); /// done
        ~const_iterator(); /// done

        const_reference operator*() const; /// done
        const_pointer operator->()  const; /// done
        
        const_iterator& operator=(const const_iterator& rhv); /// done
        const_iterator& operator++();   /// done
        const_iterator operator++(int); /// done

        const_iterator& operator--();   /// done
        const_iterator  operator--(int);/// done

        bool operator==(const const_iterator& rhv) const; /// done
        bool operator!=(const const_iterator& rhv) const; /// done
    private:
        explicit const_iterator(Node* ptr); /// done
        void createLeft(const_reference value); /// done
        void createRight(const_reference value); /// done
        const_iterator& moveLeft(); /// done
        const_iterator& moveRight(); /// done
        const_iterator& moveParent(); /// done

    private:
        Node* ptr_;
    };

    class iterator : public const_iterator { /// done
        friend class Set<Data>;
    public:
        iterator();  /// done
        iterator(const iterator& rhv); /// done
        ~iterator(); /// done
        
        iterator& operator=(const iterator& rhv); /// done

        reference operator*(); /// done
        pointer operator->(); /// done

        bool operator==(const iterator& rhv) const; /// done
        bool operator!=(const iterator& rhv) const; /// done

        iterator& operator++();  /// done
        iterator  operator++(int); /// done
        iterator& operator--(); /// done
        iterator  operator--(int); /// done

    private:
        explicit iterator(Node* p); /// done
        iterator firstLeftParent()  const; /// done
        iterator firstRightParent() const; /// done
        iterator& moveLeft(); /// done
        iterator& moveRight(); /// done
        iterator& moveParent(); /// done

    };

    class const_reverse_iterator {
        friend class Set<Data>;
    public:
        const_reverse_iterator();
        const_reverse_iterator(const const_reverse_iterator& rhv);
        ~const_reverse_iterator();

        const_reference operator*() const;
        const_pointer operator->()  const;
        
        const_reverse_iterator& operator=(const const_reverse_iterator& rhv);
        const_reverse_iterator& operator++();
        const_reverse_iterator operator++(int);
        const_reverse_iterator& operator--();
        const_reverse_iterator  operator--(int);


        bool operator==(const const_reverse_iterator& rhv) const;
        bool operator!=(const const_reverse_iterator& rhv) const;

    private:
        explicit const_reverse_iterator(const const_iterator& it);

    protected:
        const_iterator current_;
    };

    class reverse_iterator : public const_reverse_iterator {
        friend class Set<Data>;
    public:   
        reverse_iterator();
        reverse_iterator(const reverse_iterator& rhv);
        ~reverse_iterator();

        reference operator*();
        pointer operator->();

        reverse_iterator& operator=(const reverse_iterator& rhv);
        reverse_iterator& operator++();
        reverse_iterator operator++(int);
        reverse_iterator& operator--();
        reverse_iterator  operator--(int);

    private:
        explicit reverse_iterator(const iterator& it);
    };

public:
    Set(); /// done
    template <class InputIterator>
    Set(InputIterator first, InputIterator last);
    Set(const Set<Data>& rhv);
    Set& operator=(const Set<Data>& rhv);
    ~Set(); /// done

    std::pair<iterator, bool> insert(const value_type& value); /// done
    template <typename InputIterator>
    void insert(InputIterator first, InputIterator last); /// done
    iterator insert(iterator pos, const value_type& value); /// done

    bool operator==(const Set<Data>& rhv) const;
    bool operator!=(const Set<Data>& rhv) const;
    bool operator<(const Set<Data>& rhv)  const;
    bool operator>(const Set<Data>& rhv)  const;
    bool operator<=(const Set<Data>& rhv) const;
    bool operator>=(const Set<Data>& rhv) const;

    void erase(iterator position); /// done
    void erase(iterator first, iterator last);
    size_type erase(const key_type& key); /// done

    size_type size() const; /// done
    bool empty()     const; /// done
    iterator begin() const; /// done
    iterator end()   const; /// done
    reverse_iterator rbegin() const; /// done
    reverse_iterator rend()   const; /// done

    iterator rootIt() const; /// done
    iterator find(const key_type& key) const; /// done
    iterator lower_bound(const key_type& key) const;
    iterator upper_bound(const key_type& key) const;
    size_type count(const key_type& key) const;
    std::pair<iterator, iterator> equal_range(const key_type& key) const;

    void printInOrder(std::ostream& out) const; /// done
    void printPreOrder(std::ostream& out) const; /// done
    void printPostOrder(std::ostream& out) const; /// done
    void printLevelOrder(std::ostream& out) const; /// done
   
    void printInOrderIterative(std::ostream& out) const; /// done
    void printPostOrderIterative(std::ostream& out) const; 
    void printPreOrderIterative(std::ostream& out) const;

private:
    void printInOrder(Node* node, std::ostream& out) const; /// done
    void printPreOrder(Node* node, std::ostream& out) const; /// done
    void printPostOrder(Node* node, std::ostream& out) const; /// done
    iterator insertAt(Node* parent, const_reference value, bool left); /// done
    void createSentinel(); /// done
    void updateSentinel(); /// done

    void clear(Node* p); /// done
    size_type countNodes(Node* node) const; /// done
    Node* minNode(Node* node) const;
    Node* maxNode(Node* node) const;
    void rotateLeft(Node* a); /// done
    void rotateRight(Node* a);/// done
    void fixInsert(Node* p);    /// done
    void fixErase(Node* node, Node* parent);    /// done
    void transplant(Node* x, Node* y); /// done
private:
    Node* root_;
    Node* sentinel_;
};

#include "../templates/Set.cpp"

#endif /// __SET_HPP__
