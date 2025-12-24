#include "BinomialHeap.h"
#include <algorithm>

BinomialHeap::BinomialHeap() : head(nullptr), nodeCount(0) {}

BinomialHeap::~BinomialHeap() {
    clear();
}

// 合并两棵同度数的二项树，保持最小堆性质
// 时间复杂度: O(1)
std::shared_ptr<BinomialNode> BinomialHeap::mergeTrees(
    std::shared_ptr<BinomialNode> b1, 
    std::shared_ptr<BinomialNode> b2) {
    
    if (b1->key > b2->key) {
        std::swap(b1, b2);
    }
    
    // 将b2作为b1的最左孩子
    b2->parent = b1;
    b2->sibling = b1->child;
    b1->child = b2;
    b1->degree++;
    
    return b1;
}

// 合并两个二项堆的根链表（按度数排序）
// 时间复杂度: O(log n)
std::shared_ptr<BinomialNode> BinomialHeap::mergeRootLists(
    std::shared_ptr<BinomialNode> h1, 
    std::shared_ptr<BinomialNode> h2) {
    
    if (!h1) return h2;
    if (!h2) return h1;
    
    std::shared_ptr<BinomialNode> newHead;
    std::shared_ptr<BinomialNode> tail;
    
    // 选择度数较小的作为头节点
    if (h1->degree <= h2->degree) {
        newHead = h1;
        h1 = h1->sibling;
    } else {
        newHead = h2;
        h2 = h2->sibling;
    }
    
    tail = newHead;
    
    // 归并两个链表
    while (h1 && h2) {
        if (h1->degree <= h2->degree) {
            tail->sibling = h1;
            h1 = h1->sibling;
        } else {
            tail->sibling = h2;
            h2 = h2->sibling;
        }
        tail = tail->sibling;
    }
    
    // 连接剩余部分
    if (h1) {
        tail->sibling = h1;
    } else {
        tail->sibling = h2;
    }
    
    return newHead;
}

// 创建包含单个元素的堆
// 时间复杂度: O(1)
void BinomialHeap::makeHeap(int x) {
    clear();
    head = std::make_shared<BinomialNode>(x);
    nodeCount = 1;
}

// 查找最小键值
// 时间复杂度: O(log n)
int BinomialHeap::findMin() const {
    if (!head) {
        throw std::runtime_error("Heap is empty");
    }
    
    auto minNode = findMinNode();
    return minNode->key;
}

// 查找最小键值节点
// 时间复杂度: O(log n)
std::shared_ptr<BinomialNode> BinomialHeap::findMinNode() const {
    if (!head) {
        return nullptr;
    }
    
    auto current = head;
    auto minNode = head;
    
    while (current) {
        if (current->key < minNode->key) {
            minNode = current;
        }
        current = current->sibling;
    }
    
    return minNode;
}

// 合并两个二项堆
// 时间复杂度: O(log n)
void BinomialHeap::unionHeap(BinomialHeap& other) {
    if (!other.head) return;
    
    // 合并根链表
    head = mergeRootLists(head, other.head);
    other.head = nullptr;
    
    if (!head) return;
    
    std::shared_ptr<BinomialNode> prev = nullptr;
    std::shared_ptr<BinomialNode> curr = head;
    std::shared_ptr<BinomialNode> next = curr->sibling;
    
    // 合并相同度数的树
    while (next) {
        // Case 1: 度数不同，或者有三棵相同度数的树
        if ((curr->degree != next->degree) || 
            (next->sibling && next->sibling->degree == curr->degree)) {
            prev = curr;
            curr = next;
        }
        // Case 2: curr的键值小于等于next的键值
        else if (curr->key <= next->key) {
            curr->sibling = next->sibling;
            curr = mergeTrees(curr, next);
        }
        // Case 3: curr的键值大于next的键值
        else {
            if (!prev) {
                head = next;
            } else {
                prev->sibling = next;
            }
            curr = mergeTrees(next, curr);
        }
        
        next = curr->sibling;
    }
    
    nodeCount += other.nodeCount;
    other.nodeCount = 0;
}

// 插入新元素
// 时间复杂度: O(log n)
void BinomialHeap::insert(int key) {
    BinomialHeap temp;
    temp.head = std::make_shared<BinomialNode>(key);
    temp.nodeCount = 1;
    unionHeap(temp);
}

// 提取最小元素
// 时间复杂度: O(log n)
int BinomialHeap::extractMin() {
    if (!head) {
        throw std::runtime_error("Heap is empty");
    }
    
    // 找到最小键值的根节点及其前驱
    std::shared_ptr<BinomialNode> minNode = head;
    std::shared_ptr<BinomialNode> minPrev = nullptr;
    std::shared_ptr<BinomialNode> prev = nullptr;
    std::shared_ptr<BinomialNode> curr = head;
    
    while (curr->sibling) {
        if (curr->sibling->key < minNode->key) {
            minNode = curr->sibling;
            minPrev = curr;
        }
        curr = curr->sibling;
    }
    
    // 从根链表中移除最小节点
    if (minPrev) {
        minPrev->sibling = minNode->sibling;
    } else {
        head = minNode->sibling;
    }
    
    // 反转最小节点的子节点链表
    std::shared_ptr<BinomialNode> newHead = nullptr;
    std::shared_ptr<BinomialNode> child = minNode->child;
    
    while (child) {
        std::shared_ptr<BinomialNode> nextChild = child->sibling;
        child->sibling = newHead;
        child->parent = nullptr;
        newHead = child;
        child = nextChild;
    }
    
    // 合并
    BinomialHeap temp;
    temp.head = newHead;
    unionHeap(temp);
    
    nodeCount--;
    
    return minNode->key;
}

// 减小指定节点的键值
// 时间复杂度: O(log n)
void BinomialHeap::decreaseKey(std::shared_ptr<BinomialNode> node, int newKey) {
    if (!node) {
        throw std::runtime_error("Node is null");
    }
    
    if (newKey > node->key) {
        throw std::runtime_error("New key is greater than current key");
    }
    
    node->key = newKey;
    
    // 向上调整以维护最小堆性质
    auto current = node;
    auto parent = current->parent;
    
    while (parent && current->key < parent->key) {
        // 交换键值
        std::swap(current->key, parent->key);
        current = parent;
        parent = current->parent;
    }
}

// 删除指定节点
// 时间复杂度: O(log n)
void BinomialHeap::deleteNode(std::shared_ptr<BinomialNode> node) {
    if (!node) {
        throw std::runtime_error("Node is null");
    }
    
    // 将节点的键值减到负无穷
    decreaseKey(node, std::numeric_limits<int>::min());
    
    // 提取最小元素（即该节点）
    extractMin();
}

// 判断堆是否为空
bool BinomialHeap::isEmpty() const {
    return head == nullptr;
}

// 获取堆中元素个数
int BinomialHeap::size() const {
    return nodeCount;
}

// 清空堆
void BinomialHeap::clear() {
    head = nullptr;
    nodeCount = 0;
}

// 获取根链表头指针
std::shared_ptr<BinomialNode> BinomialHeap::getHead() const {
    return head;
}

// 查找包含指定键值的节点
std::shared_ptr<BinomialNode> BinomialHeap::findNode(int key) {
    std::vector<std::shared_ptr<BinomialNode>> nodes;
    collectNodes(head, nodes);
    
    for (auto& node : nodes) {
        if (node->key == key) {
            return node;
        }
    }
    
    return nullptr;
}

// 递归收集所有节点
void BinomialHeap::collectNodes(std::shared_ptr<BinomialNode> node, 
                                std::vector<std::shared_ptr<BinomialNode>>& nodes) {
    if (!node) return;
    
    nodes.push_back(node);
    collectNodes(node->child, nodes);
    collectNodes(node->sibling, nodes);
}

// 获取所有节点
std::vector<std::shared_ptr<BinomialNode>> BinomialHeap::getAllNodes() {
    std::vector<std::shared_ptr<BinomialNode>> nodes;
    collectNodes(head, nodes);
    return nodes;
}

// 获取堆的树结构
std::vector<std::vector<std::shared_ptr<BinomialNode>>> BinomialHeap::getTreeStructure() {
    std::vector<std::vector<std::shared_ptr<BinomialNode>>> structure;
    
    auto current = head;
    while (current) {
        std::vector<std::shared_ptr<BinomialNode>> tree;
        collectNodes(current, tree);
        structure.push_back(tree);
        current = current->sibling;
    }
    
    return structure;
}

