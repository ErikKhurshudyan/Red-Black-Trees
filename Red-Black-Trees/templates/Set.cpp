#ifndef __SET_CPP__
#define __SET_CPP__
#include "Set.hpp"

/// constructor
template <typename Data>
Set<Data>::Set()
    : root_(NULL), sentinel_(NULL)
{
    createSentinel();
}

template <typename Data>
template <class InputIterator>
Set<Data>::Set(InputIterator first, InputIterator last)
    : root_(NULL), sentinel_(NULL)
{
    createSentinel();
    insert(first, last);
}

template <typename Data>
Set<Data>::Set(const Set<Data>& rhv)
    : root_(NULL), sentinel_(NULL)
{
    createSentinel();
    insert(rhv.begin(), rhv.end());
}

template <typename Data>
Set<Data>& Set<Data>::operator=(const Set<Data>& rhv) {
    if (this != &rhv) {
        clear(root_);
        root_ = NULL;
        updateSentinel();
        insert(rhv.begin(), rhv.end());
    }
    return *this;
}

template <typename Data>
Set<Data>::~Set()
{
    clear(root_);
    delete sentinel_;
    root_ = NULL;
    sentinel_ = NULL;
}

/// creation
template <typename Data>
void
Set<Data>::createSentinel()
{
    sentinel_ = new Node;
    sentinel_->color = BLACK;
    sentinel_->left = NULL;
    sentinel_->right = NULL;
    sentinel_->parent = NULL;
}

/// sizes
template <typename Data>
typename Set<Data>::size_type
Set<Data>::size() const
{
    return countNodes(root_);
}

template <typename Data>
typename Set<Data>::size_type
Set<Data>::countNodes(Node* node) const
{
    if (NULL == node || node == sentinel_) return 0;
    return 1 + countNodes(node->left) + countNodes(node->right);
}

template <typename Data>
bool
Set<Data>::empty() const
{
    return NULL == root_ || root_ == sentinel_;
}

/// balance
template <typename Data>
void
Set<Data>::rotateLeft(Node* node)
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

template <typename Data>
void
Set<Data>::rotateRight(Node* node)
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

template <typename Data>
void
Set<Data>::fixInsert(Node* node)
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

template <typename Data>
void
Set<Data>::fixErase(Node* node, Node* parent) {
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

/// insert
template <typename Data>
std::pair<typename Set<Data>::iterator, bool>
Set<Data>::insert(const value_type& value)
{
    Node* parent = NULL;
    Node* current = root_;
    while (current != NULL && current != sentinel_) {
        parent = current;
        if (value < current->data) {
            current = current->left;
        } else if (value > current->data) {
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
        } else if (newNode->data < parent->data) {
            parent->left = newNode;
        } else {
            parent->right = newNode;
        }
    }

    fixInsert(newNode);
    updateSentinel();
    return std::make_pair(iterator(newNode), true);
}

template <typename Data>
typename Set<Data>::iterator
Set<Data>::insert(iterator pos, const value_type& value) {
    if (empty()) {
        return insert(value).first;
    }
    if (value > *pos) {
        iterator next = pos;
        ++next;
        if ((next == end() || value < *next) && NULL ==  pos.ptr_->right) {
            return insertAt(pos.ptr_, value, false);
        }
    } else if (value < *pos) {
        if (pos == begin()) {
            return insertAt(pos.ptr_, value, true);
        }
        iterator prev = pos;
        --prev;
        if (value > *prev && NULL == pos.ptr_->left) {
            return insertAt(pos.ptr_, value, true);
        }
    }
    return insert(value).first;
}

template <typename Data>
typename Set<Data>::iterator
Set<Data>::insertAt(Node* parent, const_reference value, bool left) {
    Node* newNode = new Node(value, parent, NULL, NULL, RED);
    if (left) {
        parent->left = newNode;
    } else {
        parent->right = newNode;
    }
    fixInsert(newNode);
    return iterator(newNode);
}

template <typename Data>
template <typename InputIterator>
void
Set<Data>::insert(InputIterator first, InputIterator last)
{
    for (; first != last; ++first) {
        insert(*first);
    }
}

/// erase 
template <typename Data>
void
Set<Data>::transplant(Node* x, Node* y)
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

template <typename Data>
void
Set<Data>::erase(iterator position)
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

template <typename Data>
typename Set<Data>::size_type
Set<Data>::erase(const key_type& key)
{
    iterator it = find(key);
    if (it == end()) return 0;
    erase(it);
    return 1;
}

template <typename Data>
void
Set<Data>::erase(iterator first, iterator last)
{
    while (first != last) {
        erase(first++);
    }
}

/// comparison
template <typename Data>
bool
Set<Data>::operator==(const Set<Data>& rhv) const
{
    if (size() != rhv.size()) {
        return false;
    }
    iterator it1 = begin();
    iterator it2 = rhv.begin();
    for (; it1 != end(); ++it1, ++it2) {
        if (*it1 != *it2) return false;
    }
    return true;
}

template <typename Data>
bool
Set<Data>::operator!=(const Set<Data>& rhv) const
{
    return !(*this == rhv);
}

template <typename Data>
bool
Set<Data>::operator<(const Set<Data>& rhv) const
{
    iterator it1 = begin();
    iterator it2 = rhv.begin();
    while (it1 != end() && it2 != rhv.end()) {
        if (*it1 < *it2) return true;
        if (*it2 < *it1) return false;
        ++it1;
        ++it2;
    }
    return (it1 == end() && it2 != rhv.end());
}

template <typename Data>
bool
Set<Data>::operator>(const Set<Data>& rhv) const
{
    return rhv < *this;
}

template <typename Data>
bool
Set<Data>::operator<=(const Set<Data>& rhv) const
{
    return !(rhv < *this);
}

template <typename Data>
bool
Set<Data>::operator>=(const Set<Data>& rhv) const
{
    return !(*this < rhv);
}

/// find
template <typename Data>
typename Set<Data>::iterator
Set<Data>::find(const key_type& key) const
{
    Node* current = root_;
    while (current != NULL && current != sentinel_) {
        if (key < current->data) {
            current = current->left;
        } else if (key > current->data) {
            current = current->right;
        } else {
            return iterator(current);
        }
    }
    return end();
}

template <typename Data>
typename Set<Data>::iterator
Set<Data>::lower_bound(const key_type& key) const
{
    Node* res = sentinel_;
    Node* current = root_;
    while (current != NULL && current != sentinel_) {
        if (!(current->data < key)) {
            res = current;
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return iterator(res);
}

template <typename Data>
typename Set<Data>::iterator
Set<Data>::upper_bound(const key_type& key) const
{
    Node* res = sentinel_;
    Node* current = root_;
    while (current != NULL && current != sentinel_) {
        if (key < current->data) {
            res = current;
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return iterator(res);
}

template <typename Data>
typename Set<Data>::size_type
Set<Data>::count(const key_type& key) const
{
    return (find(key) != end()) ? 1 : 0;
}

template <typename Data>
std::pair<typename Set<Data>::iterator, typename Set<Data>::iterator>
Set<Data>::equal_range(const key_type& key) const
{
    return std::make_pair(lower_bound(key), upper_bound(key));
}

/// tips
template <typename Data>
typename Set<Data>::iterator
Set<Data>::begin() const
{
    if (empty()) return end();
    return iterator(const_iterator::minNode(root_));
}

template <typename Data>
typename Set<Data>::iterator
Set<Data>::end() const
{
    return iterator(sentinel_);
}

template <typename Data>
typename Set<Data>::reverse_iterator
Set<Data>::rend() const
{
    return reverse_iterator(begin());
}

template <typename Data>
typename Set<Data>::reverse_iterator
Set<Data>::rbegin() const
{
    return reverse_iterator(end());
}

template <typename Data>
typename Set<Data>::iterator
Set<Data>::rootIt() const
{
    return iterator(root_);
}

template <typename Data>
void
Set<Data>::updateSentinel()
{
    if (sentinel_->parent && sentinel_->parent->right == sentinel_) {
        sentinel_->parent->right = NULL;
    }
    Node* max = root_;
    while (max && max->right && max->right != sentinel_) {
        max = max->right;
    }
    sentinel_->parent = max;
    if (max) max->right = sentinel_;
}

/// clear memory tool
template <typename Data>
void
Set<Data>::clear(Node* p)
{
    if (p != NULL && p != sentinel_) {
        clear(p->left);
        clear(p->right);
        delete p;
    }
}

template <typename Data>
typename Set<Data>::Node*
Set<Data>::minNode(Node* node) const
{
    if (NULL == node || node == sentinel_) return node;
    while (node->left != NULL) {
        node = node->left;
    }
    return node;
}

template <typename Data>
typename Set<Data>::Node*
Set<Data>::maxNode(Node* node) const
{
    if (NULL == node || node == sentinel_) return node;
    while (node->right != NULL && node->right != sentinel_) {
        node = node->right;
    }
    return node;
}

/// prints
template <typename Data>
void
Set<Data>::printPreOrder(Node* node, std::ostream& out) const
{
    if (NULL == node || node == sentinel_) return;
    out << node->data << " ";
    printPreOrder(node->left, out);
    printPreOrder(node->right, out);
}

template <typename Data>
void
Set<Data>::printInOrder(Node* node, std::ostream& out) const
{
    if (NULL == node || node == sentinel_) return;
    printInOrder(node->left, out);
    out << node->data << " ";
    printInOrder(node->right, out);
}

template <typename Data>
void
Set<Data>::printPostOrder(Node* node, std::ostream& out) const
{
    if (NULL == node || node == sentinel_) return;
    printPostOrder(node->left, out);
    printPostOrder(node->right, out);
    out << node->data << " ";
}

template <typename Data>
void
Set<Data>::printPreOrder(std::ostream& out) const
{
    printPreOrder(root_, out);
    out << std::endl;
}

template <typename Data>
void
Set<Data>::printInOrder(std::ostream& out) const
{
    printInOrder(root_, out);
    out << std::endl;
}

template <typename Data>
void
Set<Data>::printPostOrder(std::ostream& out) const
{
    printPostOrder(root_, out);
    out << std::endl;
}

template <typename Data>
void
Set<Data>::printLevelOrder(std::ostream& out) const
{
    if (empty()) return;
    std::queue<Node*> nodes;
    nodes.push(root_);
    while (!nodes.empty()) {
        Node* current = nodes.front();
        nodes.pop();
        if (current == sentinel_) continue;
        out << current->data << " ";
        if (current->left != NULL) nodes.push(current->left);
        if (current->right != NULL) nodes.push(current->right);
    }
    out << std::endl;
}

template <typename Data>
void
Set<Data>::printInOrderIterative(std::ostream& out) const
{
    if (empty()) return;
    
    iterator it = begin();
    while (it != end()) {
        out << *it << " ";
        ++it;
    }
    out << std::endl;
}

template <typename Data>
void
Set<Data>::printPreOrderIterative(std::ostream& out) const
{
    if (empty()) return;
    std::stack<Node*> s;
    s.push(root_);
    while (!s.empty()) {
        Node* curr = s.top();
        s.pop();
        out << curr->data << " ";
        if (curr->right && curr->right != sentinel_) s.push(curr->right);
        if (curr->left) s.push(curr->left);
    }
    out << std::endl;
}

template <typename Data>
void
Set<Data>::printPostOrderIterative(std::ostream& out) const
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
        out << s2.top()->data << " ";
        s2.pop();
    }
    out << std::endl;
}

/// const_iterator
template <typename Data>
Set<Data>::const_iterator::const_iterator()
    : ptr_(NULL)
{
}

template <typename Data>
Set<Data>::const_iterator::const_iterator(const const_iterator& rhv)
    : ptr_(rhv.ptr_)
{
}

template <typename Data>
Set<Data>::const_iterator::const_iterator(Node* ptr)
    : ptr_(ptr)
{
}

template <typename Data>
Set<Data>::const_iterator::~const_iterator()
{
    ptr_ = NULL;
}

template <typename Data>
typename Set<Data>::const_reference
Set<Data>::const_iterator::operator*() const
{
    return ptr_->data;
}

template <typename Data>
typename Set<Data>::const_pointer
Set<Data>::const_iterator::operator->() const
{
    return &(ptr_->data);
}

template <typename Data>
typename Set<Data>::const_iterator&
Set<Data>::const_iterator::operator=(const const_iterator& rhv)
{
    if (this != &rhv) {
        ptr_ = rhv.ptr_;
    }
    return *this;
}

template <typename Data>
typename Set<Data>::const_iterator&
Set<Data>::const_iterator::operator++()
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
template <typename Data>
typename Set<Data>::const_iterator
Set<Data>::const_iterator::operator++(int)
{
    const_iterator temp = *this;
    ++(*this);
    return temp;
}

template <typename Data>
typename Set<Data>::const_iterator&
Set<Data>::const_iterator::operator--()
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

template <typename Data>
typename Set<Data>::const_iterator
Set<Data>::const_iterator::operator--(int)
{
    const_iterator temp = *this;
    --(*this);
    return temp;
}

template <typename Data>
bool
Set<Data>::const_iterator::operator==(const const_iterator& rhv) const
{
    return ptr_ == rhv.ptr_;
}

template <typename Data>
bool
Set<Data>::const_iterator::operator!=(const const_iterator& rhv) const
{
    return ptr_ != rhv.ptr_;
}

template <typename Data>
void
Set<Data>::const_iterator::createLeft(const_reference value)
{
    ptr_->left = new Node(value, ptr_);
}

template <typename Data>
void
Set<Data>::const_iterator::createRight(const_reference value)
{
    ptr_->right = new Node(value, ptr_);
}

template <typename Data>
typename Set<Data>::const_iterator&
Set<Data>::const_iterator::moveLeft()
{
    if (ptr_ != NULL && ptr_->left != NULL) ptr_ = ptr_->left;
    return *this;
}

template <typename Data>
typename Set<Data>::const_iterator&
Set<Data>::const_iterator::moveRight()
{
    if (ptr_ != NULL && ptr_->right != NULL) ptr_ = ptr_->right;
    return *this;
}

template <typename Data>
typename Set<Data>::const_iterator&
Set<Data>::const_iterator::moveParent()
{
    if (ptr_ != NULL && ptr_->parent != NULL) ptr_ = ptr_->parent;
    return *this;
}

template <typename Data>
typename Set<Data>::Node*
Set<Data>::const_iterator::minNode(Node* p)
{
    while (p != NULL && p->left != NULL) {
        p = p->left;
    }
    return p;
}

template <typename Data>
typename Set<Data>::Node*
Set<Data>::const_iterator::maxNode(Node* p)
{
    while (p != NULL && p->right != NULL) {
        p = p->right;
    }
    return p;
}

/// iterator
template <typename Data>
Set<Data>::iterator::iterator() : const_iterator() {}

template <typename Data>
Set<Data>::iterator::iterator(const iterator& rhv) : const_iterator(rhv.ptr_) {}

template <typename Data>
Set<Data>::iterator::iterator(Node* ptr) : const_iterator(ptr) {}

template <typename Data>
Set<Data>::iterator::~iterator() {}

template <typename Data>
typename Set<Data>::reference
Set<Data>::iterator::operator*()
{
    return this->ptr_->data;
}

template <typename Data>
typename Set<Data>::pointer
Set<Data>::iterator::operator->()
{
    return &(this->ptr_->data);
}

template <typename Data>
typename Set<Data>::iterator&
Set<Data>::iterator::operator=(const iterator& rhv)
{
    if (this != &rhv) {
        this->ptr_ = rhv.ptr_;
    }
    return *this;
}

template <typename Data>
typename Set<Data>::iterator&
Set<Data>::iterator::operator++()
{
    this->const_iterator::operator++();
    return *this;
}

template <typename Data>
typename Set<Data>::iterator
Set<Data>::iterator::operator++(int)
{
    iterator temp = *this;
    ++(*this);
    return temp;
}

template <typename Data>
typename Set<Data>::iterator&
Set<Data>::iterator::operator--()
{
    this->const_iterator::operator--();
    return *this;
}

template <typename Data>
typename Set<Data>::iterator
Set<Data>::iterator::operator--(int)
{
    iterator temp = *this;
    --(*this);
    return temp;
}

template <typename Data>
bool
Set<Data>::iterator::operator==(const iterator& rhv) const
{
    return this->ptr_ == rhv.ptr_;
}

template <typename Data>
bool
Set<Data>::iterator::operator!=(const iterator& rhv) const
{
    return this->ptr_ != rhv.ptr_;
}

template <typename Data>
typename Set<Data>::iterator&
Set<Data>::iterator::moveLeft()
{
    this->const_iterator::moveLeft();
    return *this;
}

template <typename Data>
typename Set<Data>::iterator&
Set<Data>::iterator::moveRight()
{
    this->const_iterator::moveRight();
    return *this;
}

template <typename Data>
typename Set<Data>::iterator&
Set<Data>::iterator::moveParent()
{
    this->const_iterator::moveParent();
    return *this;
}

template <typename Data>
typename Set<Data>::iterator
Set<Data>::iterator::firstLeftParent() const
{
    Node* current = this->ptr_;
    while (current && current->parent && current->parent->left == current) {
        current = current->left;
    }
    return iterator(current ? current->parent : NULL);
}

template <typename Data>
typename Set<Data>::iterator
Set<Data>::iterator::firstRightParent() const
{
    Node* current = this->ptr_;
    while (current && current->parent && current->parent->right == current) {
        current = current->right;
    }
    return iterator(current ? current->parent : NULL);
}

/// const_reverse_iterator
template <typename Data>
Set<Data>::const_reverse_iterator::const_reverse_iterator() : current_(NULL) {}

template <typename Data>
Set<Data>::const_reverse_iterator::const_reverse_iterator(const const_reverse_iterator& rhv)
    : current_(rhv.current_) {}

template <typename Data>
Set<Data>::const_reverse_iterator::~const_reverse_iterator() {}

template <typename Data>
typename Set<Data>::const_reference
Set<Data>::const_reverse_iterator::operator*() const {
    const_iterator temp = current_;
    return *(--temp);
}

template <typename Data>
typename Set<Data>::const_pointer
Set<Data>::const_reverse_iterator::operator->() const {
    const_iterator temp = current_;
    return &(*(--temp));
}

template <typename Data>
typename Set<Data>::const_reverse_iterator&
Set<Data>::const_reverse_iterator::operator=(const const_reverse_iterator& rhv) {
    current_ = rhv.current_;
    return *this;
}

template <typename Data>
typename Set<Data>::const_reverse_iterator&
Set<Data>::const_reverse_iterator::operator++() {
    --current_;
    return *this;
}

template <typename Data>
typename Set<Data>::const_reverse_iterator
Set<Data>::const_reverse_iterator::operator++(int) {
    const_reverse_iterator temp = *this;
    --current_;
    return temp;
}

template <typename Data>
typename Set<Data>::const_reverse_iterator&
Set<Data>::const_reverse_iterator::operator--() {
    ++current_;
    return *this;
}

template <typename Data>
typename Set<Data>::const_reverse_iterator
Set<Data>::const_reverse_iterator::operator--(int) {
    const_reverse_iterator temp = *this;
    ++current_;
    return temp;
}

template <typename Data>
bool
Set<Data>::const_reverse_iterator::operator==(const const_reverse_iterator& rhv) const {
    return current_ == rhv.current_;
}

template <typename Data>
bool
Set<Data>::const_reverse_iterator::operator!=(const const_reverse_iterator& rhv) const {
    return current_ != rhv.current_;
}

template <typename Data>
Set<Data>::const_reverse_iterator::const_reverse_iterator(const const_iterator& it)
    : current_(it) {}

/// reverse_iterator
template <typename Data>
Set<Data>::reverse_iterator::reverse_iterator() : const_reverse_iterator() {}

template <typename Data>
Set<Data>::reverse_iterator::reverse_iterator(const reverse_iterator& rhv)
    : const_reverse_iterator(rhv) {}

template <typename Data>
Set<Data>::reverse_iterator::~reverse_iterator() {}

template <typename Data>
typename Set<Data>::reference
Set<Data>::reverse_iterator::operator*() {
    iterator temp = static_cast<iterator&>(this->current_);
    return *(--temp);
}

template <typename Data>
typename Set<Data>::pointer
Set<Data>::reverse_iterator::operator->() {
    iterator temp = static_cast<iterator&>(this->current_);
    return &(*(--temp));
}

template <typename Data>
typename Set<Data>::reverse_iterator&
Set<Data>::reverse_iterator::operator=(const reverse_iterator& rhv) {
    this->current_ = rhv.current_;
    return *this;
}

template <typename Data>
typename Set<Data>::reverse_iterator&
Set<Data>::reverse_iterator::operator++() {
    this->const_reverse_iterator::operator++();
    return *this;
}

template <typename Data>
typename Set<Data>::reverse_iterator
Set<Data>::reverse_iterator::operator++(int) {
    reverse_iterator temp = *this;
    ++(*this);
    return temp;
}

template <typename Data>
typename Set<Data>::reverse_iterator&
Set<Data>::reverse_iterator::operator--() {
    this->const_reverse_iterator::operator--();
    return *this;
}

template <typename Data>
typename Set<Data>::reverse_iterator
Set<Data>::reverse_iterator::operator--(int) {
    reverse_iterator temp = *this;
    --(*this);
    return temp;
}

template <typename Data>
Set<Data>::reverse_iterator::reverse_iterator(const iterator& it)
    : const_reverse_iterator(it) {}

#endif /// __SET_CPP__
