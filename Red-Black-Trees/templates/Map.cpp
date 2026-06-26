#ifndef __MAP_CPP__
#define __MAP_CPP__
#include "Map.hpp"

template <typename Key, typename Data>
Map<Key, Data>::Map()
    : root_(NULL), sentinel_(NULL)
{
    createSentinel();
}

template <typename Key, typename Data>
template <class InputIterator>
Map<Key, Data>::Map(InputIterator first, InputIterator last)
    : root_(NULL), sentinel_(NULL)
{
    createSentinel();
    insert(first, last);
}

template <typename Key, typename Data>
Map<Key, Data>::Map(const Map<Key, Data>& rhv)
    : root_(NULL), sentinel_(NULL)
{
    createSentinel();
    insert(rhv.begin(), rhv.end());
}

template <typename Key, typename Data>
Map<Key, Data>& Map<Key, Data>::operator=(const Map<Key, Data>& rhv) {
    if (this != &rhv) {
        clear(root_);
        root_ = NULL;
        updateSentinel();
        insert(rhv.begin(), rhv.end());
    }
    return *this;
}

template <typename Key, typename Data>
Map<Key, Data>::~Map()
{
    clear(root_);
    if (sentinel_ != NULL) {
        delete sentinel_;
        sentinel_ = NULL;
    }
    if(root_ != NULL){
        root_ = NULL;
    }
}

template <typename Key, typename Data>
void
Map<Key, Data>::createSentinel()
{
    sentinel_ = new Node;
    sentinel_->color = BLACK;
    sentinel_->left = NULL;
    sentinel_->right = NULL;
    sentinel_->parent = NULL;
}

template <typename Key, typename Data>
typename Map<Key, Data>::mapped_type&
Map<Key, Data>::operator[](const key_type& key)
{
    std::pair<iterator, bool> result = insert(std::make_pair(key, mapped_type()));
    return result.first->second;
}

template <typename Key, typename Data>
typename Map<Key, Data>::size_type
Map<Key, Data>::size() const
{
    return countNodes(root_);
}

template <typename Key, typename Data>
typename Map<Key, Data>::size_type
Map<Key, Data>::countNodes(Node* node) const
{
    if (NULL == node || node == sentinel_) return 0;
    return 1 + countNodes(node->left) + countNodes(node->right);
}

template <typename Key, typename Data>
bool
Map<Key, Data>::empty() const
{
    return NULL == root_ || root_ == sentinel_;
}

template <typename Key, typename Data>
void
Map<Key, Data>::rotateLeft(Node* node)
{
    Node* y = node->right;
    node->right = y->left;
    if (y->left != NULL) {
        y->left->parent = node;
    }
    y->parent = node->parent;
    if (NULL == node->parent) {
        root_ = y;
    } else if (node == node->parent->left) {
        node->parent->left = y;
    } else {
        node->parent->right = y;
    }
    y->left = node;
    node->parent = y;
}

template <typename Key, typename Data>
void
Map<Key, Data>::rotateRight(Node* node)
{
    Node* y = node->left;
    node->left = y->right;
    if (y->right != NULL) {
        y->right->parent = node;
    }
    y->parent = node->parent;
    if (NULL == node->parent) {
        root_ = y;
    } else if (node == node->parent->right) {
        node->parent->right = y;
    } else {
        node->parent->left = y;
    }
    y->right = node;
    node->parent = y;
}

template <typename Key, typename Data>
void
Map<Key, Data>::fixInsert(Node* node)
{    
    while (node != root_ && node->parent != NULL && node->parent->color == RED) {
        if (node->parent == node->parent->parent->left) {
            Node* uncle = node->parent->parent->right;
            if (uncle != NULL && RED == uncle->color) {
                node->parent->color = BLACK;
                uncle->color = BLACK;
                node->parent->parent->color = RED;
                node = node->parent->parent;
            } else {
                if (node == node->parent->right) {
                    node = node->parent;
                    rotateLeft(node);
                }
                node->parent->color = BLACK;
                node->parent->parent->color = RED;
                rotateRight(node->parent->parent);
            }
        } else {
            Node* uncle = node->parent->parent->left;
            if (uncle != NULL && RED == uncle->color) {
                node->parent->color = BLACK;
                uncle->color = BLACK;
                node->parent->parent->color = RED;
                node = node->parent->parent;
            }  else {
                if (node == node->parent->left) {
                    node = node->parent;
                    rotateRight(node);
                }
                node->parent->color = BLACK;
                node->parent->parent->color = RED;
                rotateLeft(node->parent->parent);
            }
        }
    }
    if (root_ != NULL) {
        root_->color = BLACK;
    }
}

template <typename Key, typename Data>
void
Map<Key, Data>::fixErase(Node* node, Node* parent) {
    while (node != root_ && (NULL == node || BLACK == node->color)) {
        if (node == parent->left) {
            Node* sibling = parent->right;
            if (sibling && RED == sibling->color) {
                sibling->color = BLACK;
                parent->color = RED;
                rotateLeft(parent);
                sibling = parent->right;
            }
            if ((!sibling->left || BLACK == sibling->left->color ) &&
                (!sibling->right || BLACK == sibling->right->color)) {
                sibling->color = RED;
                node = parent;
                parent = node->parent;
            } else {
                if (!sibling->right || BLACK == sibling->right->color) {
                    if (sibling->left) sibling->left->color = BLACK;
                    sibling->color = RED;
                    rotateRight(sibling);
                    sibling = parent->right;
                }
                sibling->color = parent->color;
                parent->color = BLACK;
                if (sibling->right) sibling->right->color = BLACK;
                rotateLeft(parent);
                node = root_;
            }
        } else {
            Node* sibling = parent->left;
            if (sibling && RED == sibling->color) {
                sibling->color = BLACK;
                parent->color = RED;
                rotateRight(parent);
                sibling = parent->left;
            }
            if ((!sibling->left  ||  BLACK == sibling->left->color  ) &&
                (!sibling->right ||  BLACK == sibling->right->color )) {
                sibling->color = RED;
                node = parent;
                parent = node->parent;
            } else {
                if (!sibling->left || BLACK == sibling->left->color) {
                    if (sibling->right) sibling->right->color = BLACK;
                    sibling->color = RED;
                    rotateLeft(sibling);
                    sibling = parent->left;
                }
                sibling->color = parent->color;
                parent->color = BLACK;
                if (sibling->left) sibling->left->color = BLACK;
                rotateRight(parent);
                node = root_;
            }
        }
    }
    if (node != NULL) node->color = BLACK;
}

template <typename Key, typename Data>
std::pair<typename Map<Key, Data>::iterator, bool>
Map<Key, Data>::insert(const value_type& value)
{
    Node* parent = NULL;
    Node* current = root_;
    while (current != NULL && current != sentinel_) {
        parent = current;
        if (value.first < current->data.first) {
            current = current->left;
        } else if (value.first > current->data.first) {
            current = current->right;
        } else {
            return std::make_pair(iterator(current), false);
        }
    }

    Node* newNode = new Node(value, parent, NULL, NULL, RED);
    
    if (parent == NULL) {
        root_ = newNode;
    } else {
        if (current == sentinel_) {
            parent->right = newNode;
        } else if (newNode->data.first < parent->data.first) {
            parent->left = newNode;
        } else {
            parent->right = newNode;
        }
    }

    fixInsert(newNode);
    updateSentinel();
    return std::make_pair(iterator(newNode), true);
}

template <typename Key, typename Data>
typename Map<Key, Data>::iterator
Map<Key, Data>::insert(iterator pos, const value_type& value) {
    if (empty()) {
        return insert(value).first;
    }
    if (value.first > pos->first) {
        iterator next = pos;
        ++next;
        if ((next == end() || value.first < next->first) && NULL ==  pos.ptr_->right) {
            return insertAt(pos.ptr_, value, false);
        }
    } else if (value.first < pos->first) {
        if (pos == begin()) {
            return insertAt(pos.ptr_, value, true);
        }
        iterator prev = pos;
        --prev;
        if (value.first > prev->first && NULL == pos.ptr_->left) {
            return insertAt(pos.ptr_, value, true);
        }
    }
    return insert(value).first;
}

template <typename Key, typename Data>
typename Map<Key, Data>::iterator
Map<Key, Data>::insertAt(Node* parent, const_reference value, bool left) {
    Node* newNode = new Node(value, parent, NULL, NULL, RED);
    if (left) {
        parent->left = newNode;
    } else {
        parent->right = newNode;
    }
    fixInsert(newNode);
    return iterator(newNode);
}

template <typename Key, typename Data>
template <typename InputIterator>
void
Map<Key, Data>::insert(InputIterator first, InputIterator last)
{
    for (; first != last; ++first) {
        insert(*first);
    }
}

template <typename Key, typename Data>
void
Map<Key, Data>::transplant(Node* x, Node* y)
{
    if (NULL == x->parent) {
        root_ = y;
    } else if (x == x->parent->left) {
        x->parent->left = y;
    } else {
        x->parent->right = y;
    }
    if (y != NULL) {
        y->parent = x->parent;
    }
}

template <typename Key, typename Data>
void
Map<Key, Data>::erase(iterator position)
{
    Node* z = position.ptr_;
    if (NULL == z || z == sentinel_) return;
    Node* y = z;
    Node* x = NULL;
    Node* x_parent = NULL;
    bool yOriginalColor = y->color;
    if (NULL == z->left) {
        x = z->right;
        transplant(z, z->right);
        x_parent = z->parent;
    } else if (NULL == z->right) {
        x = z->left;
        transplant(z, z->left);
        x_parent = z->parent;
    } else {
        y = minNode(z->right);
        yOriginalColor = y->color;
        x = y->right;
        if (y->parent == z) {
            x_parent = y;
            if (x != NULL) x->parent = x_parent;
        } else {
            x_parent = y->parent;
            transplant(y, y->right);
            y->right = z->right;
            if (y->right != NULL) y->right->parent = y;
        }
        transplant(z, y);
        y->left = z->left;
        if (y->left != NULL) y->left->parent = y;
        y->color = z->color;
    }
    
    if (yOriginalColor == BLACK) {
        fixErase(x, x_parent);
    }
    updateSentinel();
    delete z;
}

template <typename Key, typename Data>
typename Map<Key, Data>::size_type
Map<Key, Data>::erase(const key_type& key)
{
    iterator it = find(key);
    if (it == end()) return 0;
    erase(it);
    return 1;
}

template <typename Key, typename Data>
void
Map<Key, Data>::erase(iterator first, iterator last)
{
    while (first != last) {
        erase(first++);
    }
}


template <typename Key, typename Data>
bool
Map<Key, Data>::operator==(const Map<Key, Data>& rhv) const
{
    if (size() != rhv.size()) {
        return false;
    }
    const_iterator it1 = begin();
    const_iterator it2 = rhv.begin();
    for (; it1 != end(); ++it1, ++it2) {
        if (*it1 != *it2) return false;
    }
    return true;
}

template <typename Key, typename Data>
bool
Map<Key, Data>::operator!=(const Map<Key, Data>& rhv) const
{
    return !(*this == rhv);
}

template <typename Key, typename Data>
bool
Map<Key, Data>::operator<(const Map<Key, Data>& rhv) const
{
    const_iterator it1 = begin();
    const_iterator it2 = rhv.begin();
    while (it1 != end() && it2 != rhv.end()) {
        if (it1->first < it2->first) return true;
        if (it2->first < it1->first) return false;
        ++it1;
        ++it2;
    }
    return (it1 == end() && it2 != rhv.end());
}

template <typename Key, typename Data>
bool
Map<Key, Data>::operator>(const Map<Key, Data>& rhv) const
{
    return rhv < *this;
}

template <typename Key, typename Data>
bool
Map<Key, Data>::operator<=(const Map<Key, Data>& rhv) const
{
    return !(rhv < *this);
}

template <typename Key, typename Data>
bool
Map<Key, Data>::operator>=(const Map<Key, Data>& rhv) const
{
    return !(*this < rhv);
}

template <typename Key, typename Data>
typename Map<Key, Data>::iterator
Map<Key, Data>::find(const key_type& key)
{
    Node* current = root_;
    while (current != NULL && current != sentinel_) {
        if (key < current->data.first) {
            current = current->left;
        } else if (key > current->data.first) {
            current = current->right;
        } else {
            return iterator(current);
        }
    }
    return end();
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_iterator
Map<Key, Data>::find(const key_type& key) const
{
    Node* current = root_;
    while (current != NULL && current != sentinel_) {
        if (key < current->data.first) {
            current = current->left;
        } else if (key > current->data.first) {
            current = current->right;
        } else {
            return const_iterator(current);
        }
    }
    return end();
}

template <typename Key, typename Data>
typename Map<Key, Data>::iterator
Map<Key, Data>::lower_bound(const key_type& key)
{
    Node* result = sentinel_;
    Node* current = root_;
    while (current != NULL && current != sentinel_) {
        if (!(current->data.first < key)) {
            result = current;
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return iterator(result);
}

template <typename Key, typename Data>
typename Map<Key, Data>::iterator
Map<Key, Data>::upper_bound(const key_type& key)
{
    Node* result = sentinel_;
    Node* current = root_;
    while (current != NULL && current != sentinel_) {
        if (key < current->data.first) {
            result = current;
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return iterator(result);
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_iterator
Map<Key, Data>::lower_bound(const key_type& key) const
{
    Node* result = sentinel_;
    Node* current = root_;
    while (current != NULL && current != sentinel_) {
        if (!(current->data.first < key)) {
            result = current;
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return const_iterator(result);
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_iterator
Map<Key, Data>::upper_bound(const key_type& key) const
{
    Node* result = sentinel_;
    Node* current = root_;
    while (current != NULL && current != sentinel_) {
        if (key < current->data.first) {
            result = current;
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return const_iterator(result);
}

template <typename Key, typename Data>
typename Map<Key, Data>::size_type
Map<Key, Data>::count(const key_type& key) const
{
    return (find(key) != end()) ? 1 : 0;
}

template <typename Key, typename Data>
std::pair<typename Map<Key, Data>::iterator, typename Map<Key, Data>::iterator>
Map<Key, Data>::equal_range(const key_type& key)
{
    return std::make_pair(lower_bound(key), upper_bound(key));
}

template <typename Key, typename Data>
std::pair<typename Map<Key, Data>::const_iterator, typename Map<Key, Data>::const_iterator>
Map<Key, Data>::equal_range(const key_type& key) const
{
    return std::make_pair(lower_bound(key), upper_bound(key));
}

template <typename Key, typename Data>
typename Map<Key, Data>::iterator
Map<Key, Data>::begin()
{
    if (empty()) return end();
    return iterator(const_iterator::minNode(root_));
}

template <typename Key, typename Data>
typename Map<Key, Data>::iterator
Map<Key, Data>::end()
{
    return iterator(sentinel_);
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_iterator
Map<Key, Data>::begin() const
{
    if (empty()) return end();
    return const_iterator(const_iterator::minNode(root_));
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_iterator
Map<Key, Data>::end() const
{
    return const_iterator(sentinel_);
}

template <typename Key, typename Data>
typename Map<Key, Data>::reverse_iterator
Map<Key, Data>::rend()
{
    reverse_iterator rit;
    rit.const_reverse_iterator::operator=(const_reverse_iterator(begin().ptr_));
    return rit;
}

template <typename Key, typename Data>
typename Map<Key, Data>::reverse_iterator
Map<Key, Data>::rbegin()
{
    reverse_iterator rit;
    rit.const_reverse_iterator::operator=(const_reverse_iterator(end().ptr_));
    return rit;
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_reverse_iterator
Map<Key, Data>::rend() const
{
    return const_reverse_iterator(begin().ptr_);
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_reverse_iterator
Map<Key, Data>::rbegin() const
{
    return const_reverse_iterator(end().ptr_);
}

template <typename Key, typename Data>
typename Map<Key, Data>::iterator
Map<Key, Data>::rootIt()
{
    return iterator(root_);
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_iterator
Map<Key, Data>::rootIt() const
{
    return const_iterator(root_);
}

template <typename Key, typename Data>
void
Map<Key, Data>::updateSentinel()
{
    if (sentinel_->parent != NULL && sentinel_->parent->right == sentinel_) {
        sentinel_->parent->right = NULL;
    }
    Node* max = root_;
    while (max != NULL && max->right != NULL && max->right != sentinel_) {
        max = max->right;
    }
    sentinel_->parent = max;
    if (max != NULL) max->right = sentinel_;
}

/// deletion helper
template <typename Key, typename Data>
void
Map<Key, Data>::clear(Node* p)
{
    if (p != NULL && p != sentinel_) {
        clear(p->left);
        clear(p->right);
        delete p;
    }
}

template <typename Key, typename Data>
typename Map<Key, Data>::Node*
Map<Key, Data>::minNode(Node* node) const
{
    if (NULL == node || node == sentinel_) return node;
    while (node->left != NULL) {
        node = node->left;
    }
    return node;
}

template <typename Key, typename Data>
typename Map<Key, Data>::Node*
Map<Key, Data>::maxNode(Node* node) const
{
    if (NULL == node || node == sentinel_) return node;
    while (node->right != NULL && node->right != sentinel_) {
        node = node->right;
    }
    return node;
}

template <typename Key, typename Data>
void
Map<Key, Data>::printPreOrder(Node* node, std::ostream& out) const
{
    if (NULL == node || node == sentinel_) return;
    out << "[" << node->data.first << ":" << node->data.second << "] ";
    printPreOrder(node->left, out);
    printPreOrder(node->right, out);
}

template <typename Key, typename Data>
void
Map<Key, Data>::printInOrder(Node* node, std::ostream& out) const
{
    if (NULL == node || node == sentinel_) return;
    printInOrder(node->left, out);
    out << "[" << node->data.first << ":" << node->data.second << "] ";
    printInOrder(node->right, out);
}

template <typename Key, typename Data>
void
Map<Key, Data>::printPostOrder(Node* node, std::ostream& out) const
{
    if (NULL == node || node == sentinel_) return;
    printPostOrder(node->left, out);
    printPostOrder(node->right, out);
    out << "[" << node->data.first << ":" << node->data.second << "] ";
}

template <typename Key, typename Data>
void
Map<Key, Data>::printPreOrder(std::ostream& out) const
{
    printPreOrder(root_, out);
    out << std::endl;
}

template <typename Key, typename Data>
void
Map<Key, Data>::printInOrder(std::ostream& out) const
{
    printInOrder(root_, out);
    out << std::endl;
}

template <typename Key, typename Data>
void
Map<Key, Data>::printPostOrder(std::ostream& out) const
{
    printPostOrder(root_, out);
    out << std::endl;
}

template <typename Key, typename Data>
void
Map<Key, Data>::printLevelOrder(std::ostream& out) const
{
    if (empty()) return;
    std::queue<Node*> nodes;
    nodes.push(root_);
    while (!nodes.empty()) {
        Node* current = nodes.front();
        nodes.pop();
        if (current == sentinel_) continue;
        out << "[" << current->data.first << ":" << current->data.second << "] ";
        if (current->left != NULL) nodes.push(current->left);
        if (current->right != NULL) nodes.push(current->right);
    }
    out << std::endl;
}

template <typename Key, typename Data>
void
Map<Key, Data>::printInOrderIterative(std::ostream& out) const
{
    if (empty()) return;
    
    iterator it = begin();
    while (it != end()) {
        out << "[" << it->first << ":" << it->second << "] ";
        ++it;
    }
    out << std::endl;
}

template <typename Key, typename Data>
void
Map<Key, Data>::printPreOrderIterative(std::ostream& out) const
{
    if (empty()) return;
    std::stack<Node*> s;
    s.push(root_);
    while (!s.empty()) {
        Node* curr = s.top();
        s.pop();
        out << "[" << curr->data.first << ":" << curr->data.second << "] ";
        if (curr->right && curr->right != sentinel_) s.push(curr->right);
        if (curr->left) s.push(curr->left);
    }
    out << std::endl;
}

template <typename Key, typename Data>
void
Map<Key, Data>::printPostOrderIterative(std::ostream& out) const
{
    if (empty()) return;
    std::stack<Node*> s1, s2;
    s1.push(root_);
    while (!s1.empty()) {
        Node* curr = s1.top();
        s1.pop();
        s2.push(curr);
        if (curr->left) s1.push(curr->left);
        if (curr->right && curr->right != sentinel_) s1.push(curr->right);
    }
    while (!s2.empty()) {
        out << "[" << s2.top()->data.first << ":" << s2.top()->data.second << "] ";
        s2.pop();
    }
    out << std::endl;
}

/// const_iterator
template <typename Key, typename Data>
Map<Key, Data>::const_iterator::const_iterator()
    : ptr_(NULL)
{
}

template <typename Key, typename Data>
Map<Key, Data>::const_iterator::const_iterator(const const_iterator& rhv)
    : ptr_(rhv.ptr_)
{
}

template <typename Key, typename Data>
Map<Key, Data>::const_iterator::const_iterator(Node* ptr)
    : ptr_(ptr)
{
}

template <typename Key, typename Data>
Map<Key, Data>::const_iterator::~const_iterator()
{
    ptr_ = NULL;
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_reference
Map<Key, Data>::const_iterator::operator*() const
{
    return ptr_->data;
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_pointer
Map<Key, Data>::const_iterator::operator->() const
{
    return &(ptr_->data);
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_iterator&
Map<Key, Data>::const_iterator::operator=(const const_iterator& rhv)
{
    if (this != &rhv) {
        ptr_ = rhv.ptr_;
    }
    return *this;
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_iterator&
Map<Key, Data>::const_iterator::operator++()
{
    if (NULL == ptr_) return *this;

    if (ptr_->right != NULL) {
        ptr_ = minNode(ptr_->right);
        return *this;
    }

    Node* parent = ptr_->parent;
    while (parent != NULL && ptr_ == parent->right) {
        ptr_ = parent;
        parent = parent->parent;
    }

    ptr_ = parent;
    return *this;
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_iterator
Map<Key, Data>::const_iterator::operator++(int)
{
    const_iterator temp = *this;
    ++(*this);
    return temp;
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_iterator&
Map<Key, Data>::const_iterator::operator--()
{
    if (ptr_ == NULL) return *this;
    
    if (ptr_->left != NULL) {
        ptr_ = maxNode(ptr_->left);
        return *this;
    }

    Node* parent = ptr_->parent;
    while (parent != NULL && ptr_ == parent->left) {
        ptr_ = parent;
        parent = parent->parent;
    }
    ptr_ = parent;
    return *this;
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_iterator
Map<Key, Data>::const_iterator::operator--(int)
{
    const_iterator temp = *this;
    --(*this);
    return temp;
}

template <typename Key, typename Data>
bool
Map<Key, Data>::const_iterator::operator==(const const_iterator& rhv) const
{
    return ptr_ == rhv.ptr_;
}

template <typename Key, typename Data>
bool
Map<Key, Data>::const_iterator::operator!=(const const_iterator& rhv) const
{
    return ptr_ != rhv.ptr_;
}

template <typename Key, typename Data>
typename Map<Key, Data>::Node*
Map<Key, Data>::const_iterator::minNode(Node* p)
{
    while (p != NULL && p->left != NULL) {
        p = p->left;
    }
    return p;
}

template <typename Key, typename Data>
typename Map<Key, Data>::Node*
Map<Key, Data>::const_iterator::maxNode(Node* p)
{
    while (p != NULL && p->right != NULL) {
        p = p->right;
    }
    return p;
}

/// iterator
template <typename Key, typename Data>
Map<Key, Data>::iterator::iterator()
    : const_iterator()
{
}

template <typename Key, typename Data>
Map<Key, Data>::iterator::iterator(const iterator& rhv)
    : const_iterator(rhv.ptr_)
{
}

template <typename Key, typename Data>
Map<Key, Data>::iterator::iterator(Node* ptr)
    : const_iterator(ptr)
{
}

template <typename Key, typename Data>
Map<Key, Data>::iterator::~iterator() {}

template <typename Key, typename Data>
typename Map<Key, Data>::reference
Map<Key, Data>::iterator::operator*()
{
    return this->ptr_->data;
}

template <typename Key, typename Data>
typename Map<Key, Data>::pointer
Map<Key, Data>::iterator::operator->()
{
    return &(this->ptr_->data);
}

template <typename Key, typename Data>
typename Map<Key, Data>::iterator&
Map<Key, Data>::iterator::operator=(const iterator& rhv)
{
    if (this != &rhv) {
        this->ptr_ = rhv.ptr_;
    }
    return *this;
}

template <typename Key, typename Data>
typename Map<Key, Data>::iterator&
Map<Key, Data>::iterator::operator++()
{
    this->const_iterator::operator++();
    return *this;
}

template <typename Key, typename Data>
typename Map<Key, Data>::iterator
Map<Key, Data>::iterator::operator++(int)
{
    iterator temp = *this;
    ++(*this);
    return temp;
}

template <typename Key, typename Data>
typename Map<Key, Data>::iterator&
Map<Key, Data>::iterator::operator--()
{
    this->const_iterator::operator--();
    return *this;
}

template <typename Key, typename Data>
typename Map<Key, Data>::iterator
Map<Key, Data>::iterator::operator--(int)
{
    iterator temp = *this;
    --(*this);
    return temp;
}

template <typename Key, typename Data>
bool
Map<Key, Data>::iterator::operator==(const iterator& rhv) const
{
    return this->ptr_ == rhv.ptr_;
}

template <typename Key, typename Data>
bool
Map<Key, Data>::iterator::operator!=(const iterator& rhv) const
{
    return this->ptr_ != rhv.ptr_;
}

/// const_reverse_iterator
template <typename Key, typename Data>
Map<Key, Data>::const_reverse_iterator::const_reverse_iterator()
    : const_iterator(NULL)
{
}

template <typename Key, typename Data>
Map<Key, Data>::const_reverse_iterator::const_reverse_iterator(Node* ptr)
    : const_iterator(ptr)
{
}

template <typename Key, typename Data>
Map<Key, Data>::const_reverse_iterator::const_reverse_iterator(const const_reverse_iterator& rhv)
    : const_iterator(rhv.ptr_)
{
}

template <typename Key, typename Data>
Map<Key, Data>::const_reverse_iterator::~const_reverse_iterator()
{}

template <typename Key, typename Data>
typename Map<Key, Data>::const_reference
Map<Key, Data>::const_reverse_iterator::operator*() const {
    Node* temp = this->ptr_;
    if (temp->left != NULL) {
        temp = temp->left;
        while (temp->right != NULL) temp = temp->right;
    } else {
        Node* p = temp->parent;
        while (p != NULL && temp == p->left) {
            temp = p;
            p = p->parent;
        }
        temp = p;
    }
    return temp->data;
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_pointer
Map<Key, Data>::const_reverse_iterator::operator->() const {
    return &((*this).operator*());
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_reverse_iterator&
Map<Key, Data>::const_reverse_iterator::operator=(const const_reverse_iterator& rhv) {
    if (this != &rhv) {
        this->ptr_ = rhv.ptr_;
    }
    return *this;
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_reverse_iterator&
Map<Key, Data>::const_reverse_iterator::operator++() {
    if (this->ptr_->left != NULL) {
        this->ptr_ = this->ptr_->left;
        while (this->ptr_->right != NULL) this->ptr_ = this->ptr_->right;
    } else {
        Node* p = this->ptr_->parent;
        while (p != NULL && this->ptr_ == p->left) {
            this->ptr_ = p;
            p = p->parent;
        }
        this->ptr_ = p;
    }
    return *this;
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_reverse_iterator
Map<Key, Data>::const_reverse_iterator::operator++(int) {
    const_reverse_iterator temp = *this;
    ++(*this);
    return temp;
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_reverse_iterator&
Map<Key, Data>::const_reverse_iterator::operator--() {
    if (this->ptr_->right != NULL) {
        this->ptr_ = this->ptr_->right;
        while (this->ptr_->left != NULL) this->ptr_ = this->ptr_->left;
    } else {
        Node* p = this->ptr_->parent;
        while (p != NULL && this->ptr_ == p->right) {
            this->ptr_ = p;
            p = p->parent;
        }
        this->ptr_ = p;
    }
    return *this;
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_reverse_iterator
Map<Key, Data>::const_reverse_iterator::operator--(int) {
    const_reverse_iterator temp = *this;
    --(*this);
    return temp;
}

template <typename Key, typename Data>
bool
Map<Key, Data>::const_reverse_iterator::operator==(const const_reverse_iterator& rhv) const {
    return this->ptr_ == rhv.ptr_;
}

template <typename Key, typename Data>
bool
Map<Key, Data>::const_reverse_iterator::operator!=(const const_reverse_iterator& rhv) const {
    return this->ptr_ != rhv.ptr_;
}


/// reverse_iterator
template <typename Key, typename Data>
Map<Key, Data>::reverse_iterator::reverse_iterator()
    : const_reverse_iterator(NULL)
{
}

template <typename Key, typename Data>
Map<Key, Data>::reverse_iterator::reverse_iterator(Node* ptr)
    : const_reverse_iterator(ptr)
{
}

template <typename Key, typename Data>
Map<Key, Data>::reverse_iterator::reverse_iterator(const reverse_iterator& rhv)
    : const_reverse_iterator(rhv.ptr_)
{
}

template <typename Key, typename Data>
Map<Key, Data>::reverse_iterator::~reverse_iterator()
{
}

template <typename Key, typename Data>
typename Map<Key, Data>::reference
Map<Key, Data>::reverse_iterator::operator*() {
    Node* temp = this->ptr_;
    if (temp->left != NULL) {
        temp = temp->left;
        while (temp->right != NULL) temp = temp->right;
    } else {
        Node* p = temp->parent;
        while (p != NULL && temp == p->left) {
            temp = p;
            p = p->parent;
        }
        temp = p;
    }
    return temp->data;
}

template <typename Key, typename Data>
typename Map<Key, Data>::pointer
Map<Key, Data>::reverse_iterator::operator->() {
    return &((*this).operator*());
}

template <typename Key, typename Data>
typename Map<Key, Data>::reverse_iterator&
Map<Key, Data>::reverse_iterator::operator=(const reverse_iterator& rhv) {
    if (this != &rhv) {
        this->ptr_ = rhv.ptr_;
    }
    return *this;
}

template <typename Key, typename Data>
typename Map<Key, Data>::reverse_iterator&
Map<Key, Data>::reverse_iterator::operator++() {
    this->const_reverse_iterator::operator++();
    return *this;
}

template <typename Key, typename Data>
typename Map<Key, Data>::reverse_iterator
Map<Key, Data>::reverse_iterator::operator++(int) {
    reverse_iterator temp = *this;
    this->const_reverse_iterator::operator++();
    return temp;
}

template <typename Key, typename Data>
typename Map<Key, Data>::reverse_iterator&
Map<Key, Data>::reverse_iterator::operator--() {
    this->const_reverse_iterator::operator--();
    return *this;
}

template <typename Key, typename Data>
typename Map<Key, Data>::reverse_iterator
Map<Key, Data>::reverse_iterator::operator--(int) {
    reverse_iterator temp = *this;
    this->const_reverse_iterator::operator--();
    return temp;
}

#endif /// __MAP_CPP__
