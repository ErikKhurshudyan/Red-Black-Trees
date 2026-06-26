#ifndef __MAP_HPP__
#define __MAP_HPP__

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

template <typename Key, typename Data>
class Map
{
public:
    typedef Key                                     key_type;
    typedef Data                                    mapped_type;
    typedef std::pair<const Key, Data>              value_type;
    typedef value_type&                             reference;
    typedef const value_type&                       const_reference;
    typedef value_type* pointer;
    typedef const value_type* const_pointer;
    typedef std::ptrdiff_t                          difference_type;
    typedef std::size_t                             size_type;  

    struct Node {
        Node(const value_type& data1 = value_type(),
                Node* parent1 = NULL,
                Node* left1   = NULL,
                Node* right1  = NULL,
                bool  color    = BLACK) 
            : data(data1) , parent(parent1), left(left1), right(right1), color(color) {}
        value_type data;
        Node* parent;
        Node* left;
        Node* right;
        bool color;
    };
    
    class const_iterator { 
        friend class Map<Key, Data>;
    private:
        static Node* minNode(Node* p); 
        static Node* maxNode(Node* p); 
    public:
        const_iterator(); 
        const_iterator(const const_iterator& rhv); 
        ~const_iterator(); 

        const_reference operator*() const; 
        const_pointer operator->()  const; 
        
        const_iterator& operator=(const const_iterator& rhv); 
        const_iterator& operator++();  
        const_iterator operator++(int);

        const_iterator& operator--();   
        const_iterator  operator--(int);

        bool operator==(const const_iterator& rhv) const; 
        bool operator!=(const const_iterator& rhv) const; 
    private:
        explicit const_iterator(Node* ptr); 
    protected:
        Node* ptr_;
    };

    class iterator : public const_iterator { 
        friend class Map<Key, Data>;
    public:
        iterator(); 
        iterator(const iterator& rhv);
        ~iterator();
        
        iterator& operator=(const iterator& rhv); 

        reference operator*(); 
        pointer operator->(); 

        bool operator==(const iterator& rhv) const; 
        bool operator!=(const iterator& rhv) const; 

        iterator& operator++();    
        iterator  operator++(int); 
        iterator& operator--();    
        iterator  operator--(int); 

    private:
        explicit iterator(Node* p); 
    };

    class const_reverse_iterator : public const_iterator {
        friend class Map<Key, Data>;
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
        explicit const_reverse_iterator(Node* ptr);
    };

    class reverse_iterator : public const_reverse_iterator {
        friend class Map<Key, Data>;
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
        explicit reverse_iterator(Node* ptr);
    };

public:
    Map(); 
    template <class InputIterator>
    Map(InputIterator first, InputIterator last); 
    Map(const Map<Key, Data>& rhv); 
    Map& operator=(const Map<Key, Data>& rhv); 
    ~Map(); 

    mapped_type& operator[](const key_type& key); 

    std::pair<iterator, bool> insert(const value_type& value); 
    template <typename InputIterator>
    void insert(InputIterator first, InputIterator last); 
    iterator insert(iterator pos, const value_type& value); 

    bool operator==(const Map<Key, Data>& rhv) const; 
    bool operator!=(const Map<Key, Data>& rhv) const; 
    bool operator<(const Map<Key, Data>& rhv)  const; 
    bool operator>(const Map<Key, Data>& rhv)  const; 
    bool operator<=(const Map<Key, Data>& rhv) const; 
    bool operator>=(const Map<Key, Data>& rhv) const;

    void erase(iterator position); 
    void erase(iterator first, iterator last); 
    size_type erase(const key_type& key); 

    size_type size() const; 
    bool empty()     const; 
    const_iterator begin() const; 
    const_iterator end()   const; 
    iterator begin(); 
    iterator end();   
    const_reverse_iterator rbegin() const; 
    const_reverse_iterator rend()   const; 
    reverse_iterator rbegin(); 
    reverse_iterator rend();   

    iterator rootIt(); 
    const_iterator rootIt() const; 

    iterator find(const key_type& key); 
    const_iterator find(const key_type& key) const; 

    iterator lower_bound(const key_type& key); 
    iterator upper_bound(const key_type& key); 
    const_iterator lower_bound(const key_type& key) const; 
    const_iterator upper_bound(const key_type& key) const; 
    size_type count(const key_type& key) const; 
    std::pair<iterator, iterator> equal_range(const key_type& key); 
    std::pair<const_iterator, const_iterator> equal_range(const key_type& key) const; 

    void printInOrder(std::ostream& out) const;     
    void printPreOrder(std::ostream& out) const;    
    void printPostOrder(std::ostream& out) const;   
    void printLevelOrder(std::ostream& out) const;  
   
    void printInOrderIterative(std::ostream& out) const;   
    void printPostOrderIterative(std::ostream& out) const; 
    void printPreOrderIterative(std::ostream& out) const;  

private:
    void printInOrder(Node* node, std::ostream& out) const;
    void printPreOrder(Node* node, std::ostream& out) const;
    void printPostOrder(Node* node, std::ostream& out) const;
    iterator insertAt(Node* parent, const_reference value, bool left); 
    void createSentinel(); 
    void updateSentinel(); 

    void clear(Node* p); 
    size_type countNodes(Node* node) const; 
    Node* minNode(Node* node) const; 
    Node* maxNode(Node* node) const; 
    void rotateLeft(Node* a);  
    void rotateRight(Node* a); 
    void fixInsert(Node* p); 
    void fixErase(Node* node, Node* parent); 
    void transplant(Node* x, Node* y); 

private:
    Node* root_;
    Node* sentinel_;
};

#include "../templates/Map.cpp"

#endif // __MAP_HPP__
