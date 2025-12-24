#ifndef BINOMIALHEAP_H
#define BINOMIALHEAP_H

#include <memory>
#include <vector>
#include <limits>
#include <stdexcept>

// 二项树节点
struct BinomialNode {
    int key;                                    // 节点的键值
    int degree;                                 // 节点的度数
    std::shared_ptr<BinomialNode> parent;       // 父节点指针
    std::shared_ptr<BinomialNode> child;        // 最左孩子指针
    std::shared_ptr<BinomialNode> sibling;      // 兄弟节点指针
    
    BinomialNode(int k) : key(k), degree(0), parent(nullptr), child(nullptr), sibling(nullptr) {}
};

// 二项堆类
class BinomialHeap {
private:
    std::shared_ptr<BinomialNode> head;  // 堆的头指针（根链表）
    int nodeCount;                        // 节点总数
    
    // 辅助函数
    // 合并两棵同度数的二项树
    std::shared_ptr<BinomialNode> mergeTrees(std::shared_ptr<BinomialNode> b1, 
                                              std::shared_ptr<BinomialNode> b2);
    
    // 合并两个二项堆的根链表（不维护堆性质）
    std::shared_ptr<BinomialNode> mergeRootLists(std::shared_ptr<BinomialNode> h1, 
                                                  std::shared_ptr<BinomialNode> h2);
    
    // 查找包含指定节点的树的前驱
    std::shared_ptr<BinomialNode> findPrevNode(std::shared_ptr<BinomialNode> node);
    
    // 递归收集所有节点
    void collectNodes(std::shared_ptr<BinomialNode> node, 
                     std::vector<std::shared_ptr<BinomialNode>>& nodes);

public:
    BinomialHeap();
    ~BinomialHeap();
    
    // 基本操作
    // 创建包含单个元素x的堆
    void makeHeap(int x);
    
    // 查找最小键值
    int findMin() const;
    
    // 查找最小键值节点
    std::shared_ptr<BinomialNode> findMinNode() const;
    
    // 合并两个二项堆
    void unionHeap(BinomialHeap& other);
    
    // 插入新元素
    void insert(int key);
    
    // 提取最小元素
    int extractMin();
    
    // 减小指定节点的键值
    void decreaseKey(std::shared_ptr<BinomialNode> node, int newKey);
    
    // 删除指定节点
    void deleteNode(std::shared_ptr<BinomialNode> node);
    
    // 判断堆是否为空
    bool isEmpty() const;
    
    // 获取堆中元素个数
    int size() const;
    
    // 清空堆
    void clear();
    
    // 获取根链表头指针（用于可视化）
    std::shared_ptr<BinomialNode> getHead() const;
    
    // 查找包含指定键值的节点（用于演示）
    std::shared_ptr<BinomialNode> findNode(int key);
    
    // 获取所有节点（用于可视化）
    std::vector<std::shared_ptr<BinomialNode>> getAllNodes();
    
    // 获取堆的结构信息（用于显示）
    std::vector<std::vector<std::shared_ptr<BinomialNode>>> getTreeStructure();
};

#endif // BINOMIALHEAP_H

