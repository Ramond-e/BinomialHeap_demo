#ifndef HEAPVISUALIZER_H
#define HEAPVISUALIZER_H

#include <QWidget>
#include <QPainter>
#include <QPoint>
#include <map>
#include "BinomialHeap.h"

class HeapVisualizer : public QWidget {
    Q_OBJECT

private:
    BinomialHeap* heap;
    std::map<BinomialNode*, QPoint> nodePositions;  // 节点位置映射
    
    static const int NODE_RADIUS = 25;
    static const int HORIZONTAL_SPACING = 80;
    static const int VERTICAL_SPACING = 80;
    static const int TREE_SPACING = 150;
    static const int START_X = 50;
    static const int START_Y = 50;
    
    // 计算节点位置
    void calculatePositions();
    
    // 递归计算单棵树的节点位置
    int calculateTreePositions(std::shared_ptr<BinomialNode> node, 
                               int x, int y, int level);
    
    // 获取子树宽度
    int getSubtreeWidth(std::shared_ptr<BinomialNode> node);
    
    // 绘制节点
    void drawNode(QPainter& painter, std::shared_ptr<BinomialNode> node);
    
    // 绘制连接线
    void drawEdge(QPainter& painter, const QPoint& from, const QPoint& to);
    
    // 递归绘制树
    void drawTree(QPainter& painter, std::shared_ptr<BinomialNode> node);

protected:
    void paintEvent(QPaintEvent* event) override;

public:
    explicit HeapVisualizer(QWidget* parent = nullptr);
    void setHeap(BinomialHeap* h);
    void refresh();
};

#endif // HEAPVISUALIZER_H

